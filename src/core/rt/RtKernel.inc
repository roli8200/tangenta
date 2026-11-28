// Raytracer-Kern von TANGENTA, eine Quelle für drei Übersetzer:
//  - C++ (CPU, RtCpu.cpp): Funktionen als Elemente einer Struktur mit den Puffern als Zeigern
//  - GLSL 450 (Compute-Shader, tools/build-rt-kernels.py -> resources/rt/raytrace.qsb)
//  - CUDA (NVRTC -> resources/rt/raytrace.ptx)
// Darum: keine Rekursion, keine Zeiger, keine Swizzles, Literale mit f, nur .x/.y/.z/.w;
// FN vor jeder Funktion, RT_OUT(T)/RT_INOUT(T) für Ausgabeparameter. Puffer F, U, G, T, BD und die
// Parameter P (RtParams) kommen vom Umschlag. Koordinaten in mm: x rechts, y unten (Seite),
// z zur Kamera hin; die Seite liegt bei z = H_GROUNDZ.
//
// Geometrie: Körper aus 2D-Profilen über ein abgetastetes Distanzfeld (Extrusion mit
// Abschrägung, Aufblasen, Rotation), Grundkörper analytisch, Dreiecksnetze über eine BVH.
// Profil- und Grundkörper werden per Sphere Tracing gefunden, Netze per Strahl-Dreieck-Test.

RT_FN float fgetf(int i) { return F[i]; }
RT_FN vec3 fvec(int i) { return vec3(F[i], F[i + 1], F[i + 2]); }
RT_FN int ug(int i) { return int(U[i]); }

RT_FN uint pcgHash(uint v)
{
    uint state = v * 747796405u + 2891336453u;
    uint word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
    return (word >> 22u) ^ word;
}

RT_FN float rnd(RT_INOUT(uint) s)
{
    s = pcgHash(s);
    return float(s >> 8u) * (1.0f / 16777216.0f);
}

RT_FN int bodyF(int b) { return ug(HU_FBODIES) + b * B_SIZE; }
RT_FN int bodyU(int b) { return ug(HU_UBODIES) + b * BU_SIZE; }

RT_FN vec3 toBody(int fb, vec3 p)
{
    return vec3(dot(fvec(fb + B_INV), p), dot(fvec(fb + B_INV + 3), p), dot(fvec(fb + B_INV + 6), p)) + fvec(fb + B_T);
}

RT_FN vec3 dirToBody(int fb, vec3 d)
{
    return vec3(dot(fvec(fb + B_INV), d), dot(fvec(fb + B_INV + 3), d), dot(fvec(fb + B_INV + 6), d));
}

RT_FN vec3 dirToWorld(int fb, vec3 d)
{
    return fvec(fb + B_INV) * d.x + fvec(fb + B_INV + 3) * d.y + fvec(fb + B_INV + 6) * d.z;
}

// --- 2D-Distanzfeld ------------------------------------------------------------------
// Bilinear abgetastet; ausserhalb des Gitters eine sichere untere Schranke
RT_FN float grid2(int fb, int ub, float x, float y)
{
    float x0 = F[fb + B_GRID];
    float y0 = F[fb + B_GRID + 1];
    float h = F[fb + B_GRID + 2];
    float margin = F[fb + B_GRID + 3];
    int w = ug(ub + BU_GRIDW);
    int hh = ug(ub + BU_GRIDH);
    int off = ug(ub + BU_GRIDOFF);
    float gx = (x - x0) / h;
    float gy = (y - y0) / h;
    float cx = clamp(gx, 0.0f, float(w - 1));
    float cy = clamp(gy, 0.0f, float(hh - 1));
    float ex = (gx - cx) * h;
    float ey = (gy - cy) * h;
    int ix = min(int(cx), w - 2);
    int iy = min(int(cy), hh - 2);
    float fx = cx - float(ix);
    float fy = cy - float(iy);
    int i0 = off + iy * w + ix;
    float v = mix(mix(G[i0], G[i0 + 1], fx), mix(G[i0 + w], G[i0 + w + 1], fx), fy);
    float e = sqrt(ex * ex + ey * ey);
    if (e > 0.0f)
        v = max(v - e, e + margin);
    return v;
}

// Abstand in der Profilebene (u = 2D-Abstand zum Umriss, w = Körper z) zum Querschnitt:
// Vorder- und Rückfläche nach innen unbegrenzt, dazwischen die Stücke (Abschrägungen als Strecke
// oder Viertelellipse, Seite). Stück: Strecke (ax, aw, bx, bw) von vorn nach hinten; Ellipse mit
// Mitte (cu, cw) und vorzeichenbehafteten Radien (ru, rw): Punkte (cu + ru X, cw + rw Y), X, Y >= 0.
RT_FN float profileDist(int fb, int ub, float u, float w)
{
    int n = ug(ub + BU_NPROF);
    float wf = F[fb + B_WF];
    float wb = F[fb + B_WB];
    float u0 = F[fb + B_PU0];
    float uN = F[fb + B_PUN];
    float pmin = F[fb + B_PMIN];
    float slab = min(wf - w, w - wb);
    if (u <= pmin) {
        if (slab <= 0.0f)
            return -slab;
        if (slab <= pmin - u)
            return -slab;
    }
    float d2 = RT_BIG;
    if (u <= u0)
        d2 = (w - wf) * (w - wf);
    else
        d2 = (u - u0) * (u - u0) + (w - wf) * (w - wf);
    if (u <= uN)
        d2 = min(d2, (w - wb) * (w - wb));
    else
        d2 = min(d2, (u - uN) * (u - uN) + (w - wb) * (w - wb));
    float bu = 0.0f;
    bool found = false;
    for (int i = 0; i < n; ++i) {
        int k = fb + B_PROF + i * PIECE_SIZE;
        float a = F[k + 1];
        float b = F[k + 2];
        float c = F[k + 3];
        float d = F[k + 4];
        if (F[k] < 0.5f) {
            float dx = c - a;
            float dy = d - b;
            float l2 = dx * dx + dy * dy;
            float t = l2 > 0.0f ? clamp(((u - a) * dx + (w - b) * dy) / l2, 0.0f, 1.0f) : 0.0f;
            float qx = a + dx * t - u;
            float qy = b + dy * t - w;
            d2 = min(d2, qx * qx + qy * qy);
            if (!found && w <= b && w >= d) {
                float s = b - d > 1e-9f ? (b - w) / (b - d) : 0.0f;
                bu = mix(a, c, s);
                found = true;
            }
        } else {
            float qx = (u - a) / c;
            float qy = (w - b) / d;
            float ru = abs(c);
            float rw = abs(d);
            if (qx >= 0.0f && qy >= 0.0f) {
                float l = sqrt(qx * qx + qy * qy);
                if (l > 1e-6f) {
                    float gx = qx / (ru * l);
                    float gy = qy / (rw * l);
                    float dd = abs(l - 1.0f) / max(sqrt(gx * gx + gy * gy), 1e-6f);
                    d2 = min(d2, dd * dd);
                }
            } else {
                float e1 = (u - a - c) * (u - a - c) + (w - b) * (w - b);
                float e2 = (u - a) * (u - a) + (w - b - d) * (w - b - d);
                d2 = min(d2, min(e1, e2));
            }
            float yy = (w - b) / d;
            if (!found && yy >= 0.0f && yy <= 1.0f) {
                bu = a + c * sqrt(max(0.0f, 1.0f - yy * yy));
                found = true;
            }
        }
    }
    float dist = sqrt(d2);
    bool inside = w <= wf && w >= wb && found && u <= bu;
    return inside ? -dist : dist;
}

RT_FN float primDist(int fb, int ub, vec3 q)
{
    int kind = ug(ub + BU_PRIM);
    int pp = fb + B_PRIM;
    if (kind == 0)
        return length(q) - F[pp];
    if (kind == 1) {
        float r = F[pp + 3];
        vec3 d = abs(q) - vec3(F[pp] - r, F[pp + 1] - r, F[pp + 2] - r);
        return length(max(d, 0.0f)) + min(max(d.x, max(d.y, d.z)), 0.0f) - r;
    }
    if (kind == 2) {
        float r = F[pp + 2];
        vec2 d = vec2(length(vec2(q.x, q.z)) - (F[pp] - r), abs(q.y) - (F[pp + 1] - r));
        return min(max(d.x, d.y), 0.0f) + length(max(d, 0.0f)) - r;
    }
    if (kind == 3) {
        // Kegelstumpf: Radius r1 oben (y < 0), r2 unten
        float h = F[pp + 1];
        float r1 = F[pp + 2];
        float r2 = F[pp];
        vec2 qq = vec2(length(vec2(q.x, q.z)), q.y);
        vec2 k1 = vec2(r2, h);
        vec2 k2 = vec2(r2 - r1, 2.0f * h);
        vec2 ca = vec2(qq.x - min(qq.x, qq.y < 0.0f ? r1 : r2), abs(qq.y) - h);
        float kk = clamp(dot(k1 - qq, k2) / dot(k2, k2), 0.0f, 1.0f);
        vec2 cb = qq - k1 + k2 * kk;
        float s = (cb.x < 0.0f && ca.y < 0.0f) ? -1.0f : 1.0f;
        return s * sqrt(min(dot(ca, ca), dot(cb, cb)));
    }
    if (kind == 4) {
        vec2 t = vec2(length(vec2(q.x, q.y)) - F[pp], q.z);
        return length(t) - F[pp + 1];
    }
    // Kapsel entlang y
    float hy = F[pp + 1];
    vec3 c = vec3(q.x, q.y - clamp(q.y, -hy, hy), q.z);
    return length(c) - F[pp];
}

// Abstand zu einem Teil für sich (nicht für Netze)
RT_FN float rawDist(int b, vec3 p)
{
    int fb = bodyF(b);
    int ub = bodyU(b);
    int kind = ug(ub + BU_KIND);
    vec3 q = toBody(fb, p);
    float d = RT_BIG;
    if (kind == 0) {
        d = profileDist(fb, ub, grid2(fb, ub, q.x, q.y), q.z);
    } else if (kind == 1) {
        float ax = F[fb + B_PRIM];
        float r = length(vec2(q.x - ax, q.z));
        d = min(grid2(fb, ub, ax + r, q.y), grid2(fb, ub, ax - r, q.y));
    } else if (kind == 2) {
        d = primDist(fb, ub, q);
    }
    // Scheibe eines geschnittenen Körpers: auf y0..y1 zuschneiden
    float s0 = F[fb + B_SLAB];
    float s1 = F[fb + B_SLAB + 1];
    if (s1 > s0)
        d = max(d, max(s0 - q.y, q.y - s1));
    return d;
}

// Weiche Vereinigung, k = Breite des Übergangs (0 = hart)
RT_FN float smoothMin(float a, float b, float k)
{
    if (k <= 0.0f)
        return min(a, b);
    float h = clamp(0.5f + 0.5f * (b - a) / k, 0.0f, 1.0f);
    return b + (a - b) * h - k * h * (1.0f - h);
}

// d mit Verknüpfung op in acc aufnehmen: 0/1 vereinigen, 2 ausschneiden, 3 Schnittmenge
RT_FN float combineDist(float acc, float d, int op, float k)
{
    if (op == 2)
        return -smoothMin(-acc, d, k);
    if (op == 3)
        return -smoothMin(-acc, -d, k);
    return smoothMin(acc, d, k);
}

// Verknüpfte Teile ab Kopf h (h .. h+n-1 in Reihenfolge, Klammern über einen kleinen Stapel; eigenständig
// n = 1). Liefert den Abstand und in matRec den sichtbaren Teil mit der nächsten Fläche: sein Material gilt
// dort, auch auf Schnittflächen. Nur eine Stelle ruft rawDist auf, das hält den GPU-Code klein.
RT_FN float solidDist(int h, vec3 p, RT_OUT(int) matRec)
{
    int headCode = ug(bodyU(h) + BU_CSG);
    int n = headCode >> 10;
    // Abkürzen über die Boxen nur bei harten Verknüpfungen: dort bleibt die Oberfläche gleich; bei weichen
    // verschöbe die untere Schranke den Übergang (Grate, Nähte an den Boxkanten)
    bool cull = n > 1 && ((headCode >> 9) & 1) == 0;
    float acc[8];
    int ops[8];
    float ks[8];
    int cnt[8];
    int sp = 0;
    acc[0] = RT_BIG;
    ops[0] = 1;
    ks[0] = 0.0f;
    cnt[0] = 0;
    matRec = h;
    float bestAbs = RT_BIG;
    for (int i = 0; i < n; ++i) {
        int b = h + i;
        int fb = bodyF(b);
        int code = ug(bodyU(b) + BU_CSG);
        int op = code & 3;
        int opens = (code >> 2) & 7;
        int closes = (code >> 5) & 7;
        float k = F[fb + B_CSGK];
        // weit weg: Abstand zur Box als untere Schranke
        vec3 dd = max(max(fvec(fb + B_MIN) - p, p - fvec(fb + B_MAX)), 0.0f);
        float db = length(dd);
        float d = cull && db > 1.0f ? db : rawDist(b, p);
        if (((code >> 8) & 1) != 0 && abs(d) < bestAbs) {
            bestAbs = abs(d);
            matRec = b;
        }
        for (int o = 0; o < opens; ++o) {
            if (sp < 7) {
                sp += 1;
                acc[sp] = RT_BIG;
                ops[sp] = o == 0 ? op : 1;
                ks[sp] = o == 0 ? k : 0.0f;
                cnt[sp] = 0;
            }
        }
        acc[sp] = cnt[sp] == 0 ? d : combineDist(acc[sp], d, op, k);
        cnt[sp] += 1;
        for (int c = 0; c < closes; ++c) {
            if (sp > 0) {
                float v = acc[sp];
                int vop = ops[sp];
                float vk = ks[sp];
                sp -= 1;
                acc[sp] = cnt[sp] == 0 ? v : combineDist(acc[sp], v, vop, vk);
                cnt[sp] += 1;
            }
        }
    }
    for (int c = 0; c < 8; ++c) {
        if (sp > 0) {
            float v = acc[sp];
            int vop = ops[sp];
            float vk = ks[sp];
            sp -= 1;
            acc[sp] = cnt[sp] == 0 ? v : combineDist(acc[sp], v, vop, vk);
            cnt[sp] += 1;
        }
    }
    return acc[0];
}

// Abstand zu einem Teil samt seiner Verknüpfung (nicht für Netze)
RT_FN float partDist(int b, vec3 p)
{
    int m;
    return solidDist(ug(bodyU(b) + BU_CSGHEAD), p, m);
}

// Abstand zur Szene. mode 0 = alle, 1 = nur, was Schatten wirft; group >= 0: nur dieser Körper
RT_FN float sceneDist(vec3 p, int mode, int group, RT_OUT(int) hit)
{
    int n = ug(HU_NBODIES);
    float best = RT_BIG;
    hit = -1;
    for (int b = 0; b < n; ++b) {
        int fb = bodyF(b);
        int ub = bodyU(b);
        if (ug(ub + BU_KIND) == 3)
            continue;
        // verknüpfte Teile nur über ihren Kopf
        if (ug(ub + BU_CSGHEAD) != b)
            continue;
        if (mode == 1 && (ug(ub + BU_FLAGS) & 1) == 0)
            continue;
        if (group >= 0 && ug(ub + BU_GROUP) != group)
            continue;
        int nc = ug(ub + BU_CSG) >> 10;
        vec3 dd = nc > 1 ? max(max(fvec(fb + B_CMIN) - p, p - fvec(fb + B_CMAX)), 0.0f)
                         : max(max(fvec(fb + B_MIN) - p, p - fvec(fb + B_MAX)), 0.0f);
        float db = length(dd);
        if (db >= best)
            continue;
        int mb = b;
        float d = db;
        if (db <= 1.0f)
            d = solidDist(b, p, mb);
        if (d < best) {
            best = d;
            hit = mb;
        }
    }
    return best;
}

RT_FN vec3 safeInv(vec3 d)
{
    return vec3(1.0f / (abs(d.x) > 1e-12f ? d.x : 1e-12f), 1.0f / (abs(d.y) > 1e-12f ? d.y : 1e-12f),
                1.0f / (abs(d.z) > 1e-12f ? d.z : 1e-12f));
}

RT_FN vec2 boxHit(vec3 o, vec3 inv, vec3 mn, vec3 mx)
{
    vec3 t0 = (mn - o) * inv;
    vec3 t1 = (mx - o) * inv;
    vec3 a = min(t0, t1);
    vec3 b = max(t0, t1);
    return vec2(max(a.x, max(a.y, a.z)), min(b.x, min(b.y, b.z)));
}

// Sphere Tracing; liefert t oder -1, hit = getroffener Teil
RT_FN float march(vec3 o, vec3 d, float tmax, RT_OUT(int) hit)
{
    hit = -1;
    vec2 tb = boxHit(o, safeInv(d), fvec(H_SMIN), fvec(H_SMAX));
    float t = max(0.0f, tb.x);
    float te = min(tmax, tb.y);
    if (t > te)
        return -1.0f;
    float eps = F[H_EPS];
    int steps = ug(HU_MARCH);
    for (int i = 0; i < steps; ++i) {
        int hb;
        float dist = sceneDist(o + d * t, 0, -1, hb);
        if (dist < eps) {
            hit = hb;
            return t;
        }
        t += max(dist * 0.9f, eps * 0.5f);
        if (t > te)
            break;
    }
    return -1.0f;
}

// Von innen bis zum Austritt aus Teil b; über tmax hinaus nicht weiter suchen (Rückgabe > tmax)
RT_FN float marchInsideMax(int b, vec3 o, vec3 d, float tmax)
{
    float eps = F[H_EPS];
    float t = eps * 2.0f;
    int steps = ug(HU_MARCH);
    for (int i = 0; i < steps; ++i) {
        float dist = -partDist(b, o + d * t);
        if (dist < eps)
            return t;
        t += max(dist * 0.9f, eps * 0.5f);
        if (t > tmax)
            return t;
    }
    return t;
}

RT_FN float marchInside(int b, vec3 o, vec3 d) { return marchInsideMax(b, o, d, RT_BIG); }

// --- Netze ----------------------------------------------------------------------------
// Strahl in Körperkoordinaten gegen die BVH; t in Weltmass (Drehung erhält Längen)
RT_FN float meshHit(int b, vec3 ow, vec3 dw, float tmax, RT_OUT(int) tri, RT_OUT(float) bu, RT_OUT(float) bv)
{
    int fb = bodyF(b);
    int ub = bodyU(b);
    vec3 o = toBody(fb, ow);
    vec3 d = dirToBody(fb, dw);
    vec3 inv = safeInv(d);
    int fn = ug(ub + BU_FNODES);
    int un = ug(ub + BU_UNODES);
    int ft = ug(ub + BU_FTRIS);
    float best = tmax;
    tri = -1;
    bu = 0.0f;
    bv = 0.0f;
    int stack[48];
    int sp = 0;
    stack[sp++] = 0;
    while (sp > 0) {
        int node = stack[--sp];
        int nf = fn + node * 6;
        vec2 tb = boxHit(o, inv, vec3(G[nf], G[nf + 1], G[nf + 2]), vec3(G[nf + 3], G[nf + 4], G[nf + 5]));
        if (tb.x > tb.y || tb.y < 0.0f || tb.x > best)
            continue;
        int first = int(T[un + node * 2]);
        int count = int(T[un + node * 2 + 1]);
        if (count == 0) {
            if (sp < 46) {
                stack[sp++] = first;
                stack[sp++] = first + 1;
            }
            continue;
        }
        for (int i = 0; i < count; ++i) {
            int k = ft + (first + i) * TRI_SIZE;
            vec3 v0 = vec3(G[k], G[k + 1], G[k + 2]);
            vec3 e1 = vec3(G[k + 3], G[k + 4], G[k + 5]) - v0;
            vec3 e2 = vec3(G[k + 6], G[k + 7], G[k + 8]) - v0;
            vec3 pv = cross(d, e2);
            float det = dot(e1, pv);
            if (abs(det) < 1e-12f)
                continue;
            float id = 1.0f / det;
            vec3 tv = o - v0;
            float uu = dot(tv, pv) * id;
            if (uu < 0.0f || uu > 1.0f)
                continue;
            vec3 qv = cross(tv, e1);
            float vv = dot(d, qv) * id;
            if (vv < 0.0f || uu + vv > 1.0f)
                continue;
            float t = dot(e2, qv) * id;
            if (t > 1e-4f && t < best) {
                best = t;
                tri = first + i;
                bu = uu;
                bv = vv;
            }
        }
    }
    return tri >= 0 ? best : -1.0f;
}

// Gemittelte Normale (Körperkoordinaten) eines Dreiecks
RT_FN vec3 meshNormal(int ub, int tri, float bu, float bv)
{
    int k = ug(ub + BU_FTRIS) + tri * TRI_SIZE;
    vec3 n0 = vec3(G[k + 9], G[k + 10], G[k + 11]);
    vec3 n1 = vec3(G[k + 12], G[k + 13], G[k + 14]);
    vec3 n2 = vec3(G[k + 15], G[k + 16], G[k + 17]);
    return normalize(n0 * (1.0f - bu - bv) + n1 * bu + n2 * bv);
}

RT_FN vec2 meshUv(int ub, int tri, float bu, float bv)
{
    int k = ug(ub + BU_FTRIS) + tri * TRI_SIZE + 18;
    float w0 = 1.0f - bu - bv;
    return vec2(G[k] * w0 + G[k + 2] * bu + G[k + 4] * bv, G[k + 1] * w0 + G[k + 3] * bu + G[k + 5] * bv);
}

// Nächster Treffer in allen Netzen
RT_FN float meshesHit(vec3 o, vec3 d, float tmax, int mode, int group, RT_OUT(int) body, RT_OUT(int) tri, RT_OUT(float) bu, RT_OUT(float) bv)
{
    int n = ug(HU_NBODIES);
    float best = tmax;
    body = -1;
    tri = -1;
    bu = 0.0f;
    bv = 0.0f;
    for (int b = 0; b < n; ++b) {
        int ub = bodyU(b);
        if (ug(ub + BU_KIND) != 3)
            continue;
        if (mode == 1 && (ug(ub + BU_FLAGS) & 1) == 0)
            continue;
        if (group >= 0 && ug(ub + BU_GROUP) != group)
            continue;
        int fb = bodyF(b);
        vec2 tb = boxHit(o, safeInv(d), fvec(fb + B_MIN), fvec(fb + B_MAX));
        if (tb.x > tb.y || tb.y < 0.0f || tb.x > best)
            continue;
        int tr;
        float u;
        float v;
        float t = meshHit(b, o, d, best, tr, u, v);
        if (t > 0.0f && t < best) {
            best = t;
            body = b;
            tri = tr;
            bu = u;
            bv = v;
        }
    }
    return body >= 0 ? best : -1.0f;
}

// Normale eines Profil- oder Grundkörpers (Welt)
RT_FN vec3 partNormal(int b, vec3 p)
{
    // Tetraeder-Differenzen; eine Schleife, damit der Abstand nur einmal im GPU-Code steht
    float e = F[bodyF(b) + B_NEPS];
    vec3 n = vec3(0.0f);
    for (int i = 0; i < 4; ++i) {
        vec3 s = i == 0 ? vec3(1.0f, -1.0f, -1.0f) : (i == 1 ? vec3(-1.0f, -1.0f, 1.0f) : (i == 2 ? vec3(-1.0f, 1.0f, -1.0f) : vec3(1.0f, 1.0f, 1.0f)));
        n += s * partDist(b, p + s * e);
    }
    return normalize(n);
}

// --- Farben und Texturen -----------------------------------------------------------------
// Bildpunkt RGBA8; srgb = Farbe (in linear umrechnen), sonst Daten (Normalen, Rauheit, Metall)
RT_FN vec3 unpackTexel(uint c, bool srgb)
{
    vec3 s = vec3(float(c & 255u), float((c >> 8u) & 255u), float((c >> 16u) & 255u)) * (1.0f / 255.0f);
    if (!srgb)
        return s;
    return vec3(s.x <= 0.04045f ? s.x / 12.92f : pow((s.x + 0.055f) / 1.055f, 2.4f), s.y <= 0.04045f ? s.y / 12.92f : pow((s.y + 0.055f) / 1.055f, 2.4f),
                s.z <= 0.04045f ? s.z / 12.92f : pow((s.z + 0.055f) / 1.055f, 2.4f));
}

RT_FN vec3 unpackLinear(uint c) { return unpackTexel(c, true); }

RT_FN vec3 texelT(int off, int w, int h, float u, float v, bool wrap, bool srgb)
{
    float x = u * float(w) - 0.5f;
    float y = v * float(h) - 0.5f;
    if (wrap) {
        x = mod(x, float(w));
        y = mod(y, float(h));
    } else {
        x = clamp(x, 0.0f, float(w - 1));
        y = clamp(y, 0.0f, float(h - 1));
    }
    int x0 = int(floor(x));
    int y0 = int(floor(y));
    float fx = x - float(x0);
    float fy = y - float(y0);
    int x1 = wrap ? (x0 + 1) % w : min(x0 + 1, w - 1);
    int y1 = wrap ? (y0 + 1) % h : min(y0 + 1, h - 1);
    x0 = clamp(x0, 0, w - 1);
    y0 = clamp(y0, 0, h - 1);
    vec3 a = unpackTexel(T[off + y0 * w + x0], srgb);
    vec3 b = unpackTexel(T[off + y0 * w + x1], srgb);
    vec3 c = unpackTexel(T[off + y1 * w + x0], srgb);
    vec3 d = unpackTexel(T[off + y1 * w + x1], srgb);
    return mix(mix(a, b, fx), mix(c, d, fx), fy);
}

RT_FN float hash3(vec3 p)
{
    uint h = pcgHash(uint(int(p.x) + 100000) * 73856093u ^ uint(int(p.y) + 100000) * 19349663u ^ uint(int(p.z) + 100000) * 83492791u);
    return float(h & 16777215u) * (1.0f / 16777216.0f);
}

RT_FN vec3 hash33(vec3 c)
{
    return vec3(hash3(c), hash3(c + vec3(17.0f, 59.0f, 113.0f)), hash3(c + vec3(41.0f, 7.0f, 271.0f)));
}

RT_FN vec3 floor3(vec3 p) { return vec3(floor(p.x), floor(p.y), floor(p.z)); }

RT_FN float valueNoise(vec3 p)
{
    vec3 i = floor3(p);
    vec3 f = p - i;
    vec3 u = f * f * (vec3(3.0f) - f * 2.0f);
    float n000 = hash3(i);
    float n100 = hash3(i + vec3(1.0f, 0.0f, 0.0f));
    float n010 = hash3(i + vec3(0.0f, 1.0f, 0.0f));
    float n110 = hash3(i + vec3(1.0f, 1.0f, 0.0f));
    float n001 = hash3(i + vec3(0.0f, 0.0f, 1.0f));
    float n101 = hash3(i + vec3(1.0f, 0.0f, 1.0f));
    float n011 = hash3(i + vec3(0.0f, 1.0f, 1.0f));
    float n111 = hash3(i + vec3(1.0f, 1.0f, 1.0f));
    return mix(mix(mix(n000, n100, u.x), mix(n010, n110, u.x), u.y), mix(mix(n001, n101, u.x), mix(n011, n111, u.x), u.y), u.z);
}

RT_FN float fbm(vec3 p)
{
    float s = 0.0f;
    float a = 0.5f;
    for (int i = 0; i < 4; ++i) {
        s += a * valueNoise(p);
        p = p * 2.03f + vec3(17.1f, 3.7f, 9.2f);
        a *= 0.5f;
    }
    return s / 0.9375f;
}

// Zellrauschen: (Abstand nächster Punkt, zweitnächster, Kennung der Zelle 0..1)
RT_FN vec3 voronoi(vec3 p)
{
    vec3 i = floor3(p);
    vec3 f = p - i;
    float f1 = 8.0f;
    float f2 = 8.0f;
    float id = 0.0f;
    for (int z = -1; z <= 1; ++z)
        for (int y = -1; y <= 1; ++y)
            for (int x = -1; x <= 1; ++x) {
                vec3 g = vec3(float(x), float(y), float(z));
                vec3 r = g + hash33(i + g) - f;
                float d = dot(r, r);
                if (d < f1) {
                    f2 = f1;
                    f1 = d;
                    id = hash3(i + g + vec3(3.0f, 5.0f, 7.0f));
                } else if (d < f2) {
                    f2 = d;
                }
            }
    return vec3(sqrt(f1), sqrt(f2), id);
}

// Fuge an einem Rand: 1 in der Fuge (Breite w), 0 im Feld
RT_FN float seam(float f, float w)
{
    float d = min(f, 1.0f - f);
    return 1.0f - smoothstep(w * 0.5f, w, d);
}

// Gerechnete Muster. p = Körperpunkt / Massstab (eine Einheit = eine Wiederholung), u/v =
// Koordinaten in der Ebene, die zur Fläche passt. Ergebnis: x = Anteil der zweiten Farbe,
// y = Anteil der dritten Farbe, z = Höhe 0..1 (Relief), w = Faktor auf die Rauheit.
RT_FN vec4 pattern(int kind, vec3 p, float u, float v)
{
    if (kind == 2)
        return vec4(mod(floor(p.x) + floor(p.y) + floor(p.z), 2.0f), 0.0f, 0.5f, 1.0f);
    if (kind == 3) {
        float s = step(0.5f, fract(p.x));
        return vec4(s, 0.0f, s, 1.0f);
    }
    if (kind == 4) {
        float r = length(vec2(p.x, p.z)) * 3.0f + fbm(p * vec3(1.0f, 0.15f, 1.0f)) * 1.5f;
        float m = smoothstep(0.25f, 0.85f, fract(r));
        return vec4(m, 0.0f, 1.0f - m * 0.5f, 1.0f);
    }
    if (kind == 5) {
        float m = pow(0.5f + 0.5f * sin(p.x * 3.0f + p.y + fbm(p * 1.5f) * 7.0f), 0.6f);
        return vec4(m, 0.0f, 0.5f, 1.0f);
    }
    if (kind == 6) {
        float m = fbm(p * 2.0f);
        return vec4(m, 0.0f, m, 1.0f);
    }
    if (kind == 7) {
        // Bürstenstriche entlang x: feine Unterschiede in Helligkeit und Rauheit, kein Relief. Den
        // gestreckten Glanz liefert die gerichtete Rauheit des Materials (anisotrop).
        float coarse = valueNoise(vec3(p.x * 0.4f, p.y * 40.0f, p.z * 40.0f));
        float fine = valueNoise(vec3(p.x * 1.5f, p.y * 300.0f, p.z * 300.0f));
        // Helligkeit folgt den feinen Strichen (bleibt beim Entrauschen erhalten), Rauheit ebenso
        return vec4(coarse * 0.45f + fine * 0.55f, 0.0f, 0.5f, 0.8f + 0.45f * fine);
    }
    if (kind == 8) { // Granit: Grundton, Körner in Farbe 2 und 3
        float base = fbm(p * 3.0f);
        float g1 = smoothstep(0.55f, 0.75f, valueNoise(p * 70.0f) * 0.7f + valueNoise(p * 160.0f) * 0.3f);
        float g2 = smoothstep(0.62f, 0.8f, valueNoise(p * 90.0f + vec3(7.0f)) * 0.6f + valueNoise(p * 200.0f) * 0.4f);
        return vec4(clamp(base * 0.35f + g1, 0.0f, 1.0f), g2, base * 0.3f + g1 * 0.2f, 0.9f);
    }
    if (kind == 9) { // Beton: wolkig, Poren
        float n = fbm(p * 2.0f);
        vec3 vr = voronoi(p * 14.0f);
        float pore = 1.0f - smoothstep(0.03f, 0.09f, vr.x);
        return vec4(n * 0.8f, pore * 0.7f, 0.6f + n * 0.3f - pore * 0.6f, 1.25f);
    }
    if (kind == 10) { // Ziegel im Läuferverband, Fugen in Farbe 3
        float row = floor(v * 2.0f);
        float bu = u + 0.5f * mod(row, 2.0f);
        float mortar = max(seam(fract(bu), 0.035f), seam(fract(v * 2.0f), 0.07f));
        float id = hash3(vec3(floor(bu), row, 1.0f));
        float n = fbm(vec3(u * 6.0f, v * 6.0f, id * 10.0f));
        return vec4(clamp(id * 0.6f + n * 0.4f, 0.0f, 1.0f), mortar, 1.0f - mortar, mix(1.0f, 1.4f, mortar));
    }
    if (kind == 11) { // Fliesen quadratisch
        float grout = max(seam(fract(u), 0.03f), seam(fract(v), 0.03f));
        float id = hash3(vec3(floor(u), floor(v), 2.0f));
        return vec4(id * 0.15f, grout, 1.0f - grout, mix(0.6f, 1.5f, grout));
    }
    if (kind == 12) { // Sechseckfliesen: Abstand zur nächsten Sechseckmitte
        float sx = u * 1.1547f;
        vec2 a = vec2(floor(sx), floor(v + 0.5f * mod(floor(sx), 2.0f)) - 0.5f * mod(floor(sx), 2.0f));
        float best = 9.0f;
        float second = 9.0f;
        vec2 cell = a;
        for (int i = -1; i <= 1; ++i)
            for (int j = -1; j <= 1; ++j) {
                float cx = a.x + float(i);
                float cy = floor(v + 0.5f * mod(cx, 2.0f)) - 0.5f * mod(cx, 2.0f) + float(j);
                float dx = (sx - cx - 0.5f) * 0.866f;
                float dy = v - cy - 0.5f;
                float d = dx * dx + dy * dy;
                if (d < best) {
                    second = best;
                    best = d;
                    cell = vec2(cx, cy);
                } else if (d < second) {
                    second = d;
                }
            }
        float edge = 1.0f - smoothstep(0.02f, 0.05f, sqrt(second) - sqrt(best));
        return vec4(hash3(vec3(cell.x, cell.y, 3.0f)) * 0.2f, edge, 1.0f - edge, mix(0.7f, 1.4f, edge));
    }
    if (kind == 13) { // Terrazzo: Steinchen in Farbe 2 und 3
        vec3 vr = voronoi(p * 9.0f);
        float chip = smoothstep(0.08f, 0.14f, vr.y - vr.x) * step(0.45f, vr.z);
        float c3 = chip * step(0.8f, vr.z);
        return vec4(chip - c3, c3, 0.5f + chip * 0.2f, 0.7f);
    }
    if (kind == 14) { // Kork
        vec3 vr = voronoi(p * 22.0f);
        float pit = 1.0f - smoothstep(0.02f, 0.08f, vr.y - vr.x);
        return vec4(vr.z * 0.7f + vr.x * 0.3f, pit * 0.6f, 1.0f - pit * 0.7f - vr.x * 0.2f, 1.3f);
    }
    if (kind == 15) { // Leder: Narben
        vec3 vr = voronoi(p * 7.0f + vec3(fbm(p * 3.0f) * 0.4f));
        float crease = 1.0f - smoothstep(0.02f, 0.12f, vr.y - vr.x);
        return vec4(fbm(p * 4.0f) * 0.35f, crease * 0.6f, 1.0f - crease, mix(1.0f, 1.3f, crease));
    }
    if (kind == 16) { // Gewebe (Leinwandbindung)
        float n = 24.0f;
        float par = mod(floor(u * n) + floor(v * n), 2.0f);
        float hgt = par > 0.5f ? sin(RT_PI * fract(v * n)) : sin(RT_PI * fract(u * n));
        float fib = valueNoise(vec3(u * n * 8.0f, v * n * 0.5f, par * 5.0f)) * 0.3f;
        return vec4(par * 0.25f + fib, 1.0f - smoothstep(0.0f, 0.25f, hgt), hgt, 1.4f);
    }
    if (kind == 17) { // Carbon (Köper 2/2)
        float n = 12.0f;
        float dir = step(2.0f, mod(floor(u * n) + floor(v * n), 4.0f));
        float hgt = dir > 0.5f ? sin(RT_PI * fract(v * n)) : sin(RT_PI * fract(u * n));
        return vec4(dir * 0.35f, 0.0f, hgt, 0.45f);
    }
    if (kind == 18) { // Hammerschlag
        vec3 vr = voronoi(p * 5.0f);
        return vec4(vr.z * 0.15f, 0.0f, clamp(vr.x * vr.x * 1.5f, 0.0f, 1.0f), 1.0f);
    }
    if (kind == 19) { // Rost auf Metall
        float n = fbm(p * 2.5f);
        float rust = smoothstep(0.42f, 0.58f, n + fbm(p * 9.0f) * 0.2f);
        float pit = smoothstep(0.75f, 0.85f, valueNoise(p * 40.0f)) * rust;
        return vec4(rust, pit * 0.7f, rust * 0.6f + fbm(p * 12.0f) * 0.4f * rust, mix(0.5f, 1.8f, rust));
    }
    if (kind == 20) { // Metallic-Lack: Flitter
        vec3 vr = voronoi(p * 90.0f);
        return vec4(vr.z * 0.25f, 0.0f, vr.z, 0.8f);
    }
    if (kind == 21) { // Dielen
        float row = floor(v * 5.0f);
        float bu = u * 0.5f + hash3(vec3(row, 4.0f, 4.0f)) * 3.0f;
        float plank = floor(bu);
        float gap = max(seam(fract(v * 5.0f), 0.05f), seam(fract(bu), 0.01f));
        vec3 wp = vec3(fract(bu) * 6.0f, fract(v * 5.0f) * 0.6f + hash3(vec3(plank, row, 5.0f)) * 8.0f, row * 3.7f);
        float ring = smoothstep(0.2f, 0.8f, fract(wp.y * 3.0f + fbm(wp * vec3(0.3f, 1.0f, 1.0f)) * 1.8f));
        return vec4(clamp(ring * 0.7f + hash3(vec3(plank, row, 6.0f)) * 0.3f, 0.0f, 1.0f), gap, 1.0f - gap - ring * 0.1f, 1.0f);
    }
    if (kind == 22) { // Riffelblech
        float n = 6.0f;
        float a = fract(u * n + v * n);
        float b = fract(u * n - v * n);
        float c = mod(floor(u * n * 2.0f) + floor(v * n * 2.0f), 2.0f);
        float rib = c > 0.5f ? (1.0f - smoothstep(0.0f, 0.12f, abs(a - 0.5f) - 0.3f)) : (1.0f - smoothstep(0.0f, 0.12f, abs(b - 0.5f) - 0.3f));
        return vec4(0.0f, 0.0f, rib, 1.0f);
    }
    if (kind == 23) { // Putz
        float blob = smoothstep(0.45f, 0.7f, fbm(p * 6.0f));
        return vec4(blob * 0.25f, 0.0f, blob, 1.2f);
    }
    if (kind == 24) { // Tarnmuster
        float a = step(0.5f, fbm(p * 1.3f));
        float b = step(0.56f, fbm(p * 1.3f + vec3(11.0f, 3.0f, 7.0f)));
        return vec4(a, b, 0.5f, 1.0f);
    }
    if (kind == 25) { // Punkte
        float du = fract(u) - 0.5f;
        float dv = fract(v) - 0.5f;
        float dt = 1.0f - smoothstep(0.27f, 0.3f, sqrt(du * du + dv * dv));
        return vec4(dt, 0.0f, dt, 1.0f);
    }
    if (kind == 26) { // Wellen (Wasser)
        float w = sin(length(vec2(u, v)) * 12.0f + fbm(p * 2.0f) * 4.0f) * 0.5f + 0.5f;
        return vec4(w * 0.3f, 0.0f, w, 0.3f);
    }
    if (kind == 27) { // Wolken
        float m = smoothstep(0.35f, 0.75f, fbm(p * 1.2f));
        return vec4(m, 0.0f, m * 0.3f, 1.0f);
    }
    if (kind == 28) { // Lava: Risse in Farbe 3
        vec3 vr = voronoi(p * 3.0f + vec3(fbm(p * 2.0f) * 0.6f));
        float crack = 1.0f - smoothstep(0.02f, 0.1f, vr.y - vr.x);
        return vec4(fbm(p * 5.0f) * 0.6f, crack, 1.0f - crack, mix(1.0f, 0.4f, crack));
    }
    if (kind == 29) { // Schuppen
        float row = floor(v * 4.0f);
        float su = u * 4.0f + 0.5f * mod(row, 2.0f);
        float du = fract(su) - 0.5f;
        float dv = fract(v * 4.0f);
        float r = sqrt(du * du + dv * dv);
        float edge = smoothstep(0.42f, 0.5f, r);
        return vec4(r * 0.6f, edge * 0.8f, 1.0f - r, 0.8f);
    }
    if (kind == 30) { // Fischgrätparkett
        float n = 4.0f;
        float s = floor(u * n);
        float odd = mod(s, 2.0f);
        float along = v * n * 0.5f + (odd > 0.5f ? u : -u) * n * 0.5f;
        float id = hash3(vec3(s, floor(along), 9.0f));
        float gap = max(seam(fract(u * n), 0.03f), seam(fract(along), 0.03f));
        float grain = fbm(vec3(u * 40.0f, along * 3.0f, id * 20.0f));
        return vec4(clamp(id * 0.5f + grain * 0.5f, 0.0f, 1.0f), gap, 1.0f - gap, 1.0f);
    }
    if (kind == 31) { // Korbgeflecht
        float n = 3.0f;
        float dir = mod(floor(u * n) + floor(v * n), 2.0f);
        float strip = dir > 0.5f ? fract(v * n * 3.0f) : fract(u * n * 3.0f);
        float hgt = sin(RT_PI * strip);
        return vec4(dir * 0.3f, 1.0f - smoothstep(0.0f, 0.3f, hgt), hgt, 1.2f);
    }
    if (kind == 32) { // Lochblech: Löcher in Farbe 3
        float du = fract(u * 4.0f) - 0.5f;
        float dv = fract(v * 4.0f) - 0.5f;
        float hole = 1.0f - smoothstep(0.26f, 0.3f, sqrt(du * du + dv * dv));
        return vec4(0.0f, hole, 1.0f - hole, 1.0f);
    }
    if (kind == 33) { // Malachit
        float m = 0.5f + 0.5f * sin(length(vec2(u + fbm(p * 1.5f), v + fbm(p * 1.5f + vec3(4.0f)))) * 33.0f);
        return vec4(m, 0.0f, m * 0.2f, 0.5f);
    }
    return vec4(0.0f, 0.0f, 0.5f, 1.0f);
}

RT_FN float luminance(vec3 c) { return dot(c, vec3(0.2126f, 0.7152f, 0.0722f)); }

// Ebene zur Fläche (stärkste Richtung der Normalen) für flächige Muster
RT_FN vec2 planeCoords(vec3 p, vec3 nb)
{
    vec3 a = abs(nb);
    if (a.x >= a.y && a.x >= a.z)
        return vec2(p.z, p.y);
    if (a.y >= a.z)
        return vec2(p.x, p.z);
    return vec2(p.x, p.y);
}

struct Surf {
    vec3 albedo;
    vec3 nb;
    float rough;
    float metal;
    float aniso; // gerichteter Glanz 0..1
    vec3 tg;     // Richtung der Rillen (Körper)
};

// Texturkoordinate eines Bildes (nicht Würfel); wrap = wiederholen
RT_FN vec2 imageUv(int fb, int mapping, vec3 q, vec2 uv, bool hasUv, RT_OUT(bool) wrap)
{
    float rx = F[fb + B_TEXRECT];
    float ry = F[fb + B_TEXRECT + 1];
    float rw = max(F[fb + B_TEXRECT + 2], 1e-3f);
    float rh = max(F[fb + B_TEXRECT + 3], 1e-3f);
    wrap = false;
    if (mapping == 4 && hasUv) {
        wrap = true;
        return vec2(uv.x, 1.0f - uv.y);
    }
    if (mapping == 2)
        return vec2(atan(q.x, q.z) / (2.0f * RT_PI) + 0.5f, (q.y - ry) / rh);
    if (mapping == 3) {
        float l = max(length(q), 1e-6f);
        return vec2(atan(q.x, q.z) / (2.0f * RT_PI) + 0.5f, acos(clamp(-q.y / l, -1.0f, 1.0f)) / RT_PI);
    }
    return vec2((q.x - rx) / rw, (q.y - ry) / rh);
}

// Tangente (Bild rechts) und Bitangente (Bild oben) für Normalenkarten
RT_FN void tangentFrame(int ub, int mapping, vec3 q, vec3 nb, int tri, RT_OUT(vec3) tg, RT_OUT(vec3) bt)
{
    vec3 t0 = vec3(1.0f, 0.0f, 0.0f);
    vec3 b0 = vec3(0.0f, -1.0f, 0.0f);
    if (mapping == 2 || mapping == 3) {
        t0 = vec3(q.z, 0.0f, -q.x);
        if (dot(t0, t0) < 1e-12f)
            t0 = vec3(1.0f, 0.0f, 0.0f);
    } else if (mapping == 4 && tri >= 0) {
        int k = ug(ub + BU_FTRIS) + tri * TRI_SIZE;
        vec3 p0 = vec3(G[k], G[k + 1], G[k + 2]);
        vec3 e1 = vec3(G[k + 3], G[k + 4], G[k + 5]) - p0;
        vec3 e2 = vec3(G[k + 6], G[k + 7], G[k + 8]) - p0;
        float du1 = G[k + 20] - G[k + 18];
        float dv1 = G[k + 21] - G[k + 19];
        float du2 = G[k + 22] - G[k + 18];
        float dv2 = G[k + 23] - G[k + 19];
        float det = du1 * dv2 - du2 * dv1;
        if (abs(det) > 1e-12f) {
            float r = 1.0f / det;
            t0 = (e1 * dv2 - e2 * dv1) * r;
            b0 = (e2 * du1 - e1 * du2) * r;
        }
    }
    tg = t0 - nb * dot(nb, t0);
    tg = dot(tg, tg) > 1e-12f ? normalize(tg) : normalize(cross(nb, vec3(0.0f, 0.0f, 1.0f)) + vec3(1e-4f, 0.0f, 0.0f));
    vec3 b1 = b0 - nb * dot(nb, b0) - tg * dot(tg, b0);
    bt = dot(b1, b1) > 1e-12f ? normalize(b1) : cross(nb, tg);
}

RT_FN vec3 applyNormal(vec3 nb, vec3 tg, vec3 bt, vec3 tn, float strength)
{
    vec3 n = tn * 2.0f - vec3(1.0f);
    return normalize(tg * (n.x * strength) + bt * (n.y * strength) + nb * max(n.z, 0.05f));
}

// Würfelprojektion: Gewichte der drei Ebenen
RT_FN vec3 boxWeights(vec3 nb)
{
    vec3 w = abs(nb);
    w = w * w;
    w = w * w;
    return w / max(w.x + w.y + w.z, 1e-6f);
}

RT_FN vec3 boxSample(int off, int w, int h, vec3 q, vec3 wgt, float sc, bool srgb)
{
    vec3 cx = texelT(off, w, h, q.z / sc, q.y / sc, true, srgb);
    vec3 cy = texelT(off, w, h, q.x / sc, q.z / sc, true, srgb);
    vec3 cz = texelT(off, w, h, q.x / sc, q.y / sc, true, srgb);
    return cx * wgt.x + cy * wgt.y + cz * wgt.z;
}

// Farbe, Normale (Körper), Rauheit und Metall an Körperpunkt q
RT_FN Surf surfaceAt(int fb, int ub, vec3 q, vec3 nb, vec2 uv, bool hasUv, int tri)
{
    Surf s;
    int kind = ug(ub + BU_TEXKIND);
    int flags = ug(ub + BU_FLAGS);
    int bkind = ug(ub + BU_KIND);
    int mapping = ug(ub + BU_TEXMAP);
    vec3 base = fvec(fb + B_COLOR);
    bool side = bkind == 0 && abs(nb.z) < 0.5f;
    bool ownSide = (flags & 4) != 0 && side;
    if (ownSide)
        base = fvec(fb + B_SIDE);
    s.albedo = base;
    s.nb = nb;
    s.rough = F[fb + B_ROUGH];
    s.metal = F[fb + B_METAL];
    s.aniso = F[fb + B_ANISO];
    // Rillen entlang x; auf Flächen quer dazu (Seiten) in die Tiefe
    float lx = sqrt(max(0.0f, 1.0f - nb.x * nb.x));
    s.tg = vec3(1.0f, 0.0f, 0.0f) + vec3(0.0f, 0.0f, 1.0f) * (1.0f - smoothstep(0.25f, 0.6f, lx));
    if (kind == 7)
        s.aniso = max(s.aniso, 0.75f);
    float sc = max(F[fb + B_TEXSCALE], 1e-3f);
    float bump = F[fb + B_BUMP];
    float eps = F[H_EPS];
    if (kind >= 2) {
        vec3 pp = q / sc;
        vec2 pc = planeCoords(pp, nb);
        vec4 m = pattern(kind, pp, pc.x, pc.y);
        if (!ownSide)
            s.albedo = mix(mix(base, fvec(fb + B_TEXCOLOR2), clamp(m.x, 0.0f, 1.0f)), fvec(fb + B_TEXCOLOR3), clamp(m.y, 0.0f, 1.0f));
        s.rough = clamp(s.rough * m.w, 0.0f, 1.0f);
        if (bump > 0.0f) {
            float e = max(0.004f, eps * 2.0f / sc);
            vec2 px = planeCoords(pp + vec3(e, 0.0f, 0.0f), nb);
            vec2 py = planeCoords(pp + vec3(0.0f, e, 0.0f), nb);
            vec2 pz = planeCoords(pp + vec3(0.0f, 0.0f, e), nb);
            vec3 gr = vec3(pattern(kind, pp + vec3(e, 0.0f, 0.0f), px.x, px.y).z - m.z, pattern(kind, pp + vec3(0.0f, e, 0.0f), py.x, py.y).z - m.z,
                           pattern(kind, pp + vec3(0.0f, 0.0f, e), pz.x, pz.y).z - m.z)
                      / e;
            gr = gr - nb * dot(gr, nb);
            s.nb = normalize(nb - gr * (bump * 0.08f));
        }
        return s;
    }
    if (kind != 1 || ownSide)
        return s;
    int off = ug(ub + BU_TEXOFF);
    int w = ug(ub + BU_TEXW);
    int h = ug(ub + BU_TEXH);
    int nw = ug(ub + BU_NW);
    int rw = ug(ub + BU_RW);
    int mw = ug(ub + BU_MW);
    float nstr = F[fb + B_NSTR];
    float roughBase = F[fb + B_ROUGH];
    if (mapping == 1) {
        vec3 wgt = boxWeights(nb);
        s.albedo = boxSample(off, w, h, q, wgt, sc, true);
        if (rw > 0)
            s.rough = clamp(boxSample(ug(ub + BU_ROFF), rw, ug(ub + BU_RH), q, wgt, sc, false).x * roughBase * 2.0f, 0.0f, 1.0f);
        if (mw > 0)
            s.metal = boxSample(ug(ub + BU_MOFF), mw, ug(ub + BU_MH), q, wgt, sc, false).x;
        if (nw > 0) {
            int no = ug(ub + BU_NOFF);
            int nh = ug(ub + BU_NH);
            vec3 sgn = vec3(nb.x >= 0.0f ? 1.0f : -1.0f, nb.y >= 0.0f ? 1.0f : -1.0f, nb.z >= 0.0f ? 1.0f : -1.0f);
            vec3 tx = texelT(no, nw, nh, q.z / sc, q.y / sc, true, false) * 2.0f - vec3(1.0f);
            vec3 ty = texelT(no, nw, nh, q.x / sc, q.z / sc, true, false) * 2.0f - vec3(1.0f);
            vec3 tz = texelT(no, nw, nh, q.x / sc, q.y / sc, true, false) * 2.0f - vec3(1.0f);
            vec3 nx = vec3(sgn.x * max(tx.z, 0.05f), -tx.y * nstr, tx.x * nstr * sgn.x);
            vec3 ny = vec3(ty.x * nstr, sgn.y * max(ty.z, 0.05f), -ty.y * nstr);
            vec3 nz = vec3(tz.x * nstr * sgn.z, -tz.y * nstr, sgn.z * max(tz.z, 0.05f));
            s.nb = normalize(nx * wgt.x + ny * wgt.y + nz * wgt.z);
            if (dot(s.nb, nb) < 0.05f)
                s.nb = nb;
        }
        return s;
    }
    bool wrap;
    vec2 t = imageUv(fb, mapping, q, uv, hasUv, wrap);
    s.albedo = texelT(off, w, h, t.x, t.y, wrap, true);
    if (rw > 0)
        s.rough = clamp(texelT(ug(ub + BU_ROFF), rw, ug(ub + BU_RH), t.x, t.y, wrap, false).x * roughBase * 2.0f, 0.0f, 1.0f);
    if (mw > 0)
        s.metal = texelT(ug(ub + BU_MOFF), mw, ug(ub + BU_MH), t.x, t.y, wrap, false).x;
    if (nw > 0) {
        vec3 tg;
        vec3 bt;
        tangentFrame(ub, mapping, q, nb, tri, tg, bt);
        s.nb = applyNormal(nb, tg, bt, texelT(ug(ub + BU_NOFF), nw, ug(ub + BU_NH), t.x, t.y, wrap, false), nstr);
    } else if (bump > 0.0f) {
        // Relief aus der Helligkeit des Bildes
        float e = max(sc * 0.004f, eps * 2.0f);
        float h0 = luminance(s.albedo);
        bool wx;
        vec2 tx = imageUv(fb, mapping, q + vec3(e, 0.0f, 0.0f), uv, hasUv, wx);
        vec2 ty = imageUv(fb, mapping, q + vec3(0.0f, e, 0.0f), uv, hasUv, wx);
        vec2 tz = imageUv(fb, mapping, q + vec3(0.0f, 0.0f, e), uv, hasUv, wx);
        vec3 gr = vec3(luminance(texelT(off, w, h, tx.x, tx.y, wrap, true)) - h0, luminance(texelT(off, w, h, ty.x, ty.y, wrap, true)) - h0,
                       luminance(texelT(off, w, h, tz.x, tz.y, wrap, true)) - h0)
                  / e;
        gr = gr - nb * dot(gr, nb);
        s.nb = normalize(nb - gr * (bump * sc * 0.05f));
    }
    return s;
}

// --- Umgebung, Seite, Schatten --------------------------------------------------------
// Die Umgebung ist immer ein Panorama (HDRI oder vom Wirt gerechnetes Fotostudio). Lichter sind
// leuchtende Scheiben am Himmel: Bestrahlungsstärke L_COLOR, Winkelradius L_CONE.
RT_FN vec3 rgbe(uint t)
{
    uint e = (t >> 24u) & 255u;
    if (e == 0u)
        return vec3(0.0f);
    return vec3(float(t & 255u), float((t >> 8u) & 255u), float((t >> 16u) & 255u)) * exp2(float(e) - 136.0f);
}

// Panorama-Koordinaten einer Richtung: oben = Seite oben (-y), Bildmitte = zur Kamera (+z), wie
// bei einer Produktaufnahme; Drehung um die Senkrechte
RT_FN vec2 envUv(vec3 d)
{
    float u = atan(d.x, d.z) / (2.0f * RT_PI) + 0.5f + F[H_ENVROT] / (2.0f * RT_PI);
    float v = acos(clamp(-d.y, -1.0f, 1.0f)) / RT_PI;
    return vec2(u, v);
}

// Umkehrung von envUv
RT_FN vec3 envDir(float u, float v)
{
    float phi = (u - 0.5f) * 2.0f * RT_PI - F[H_ENVROT];
    float th = v * RT_PI;
    float st = sin(th);
    return vec3(st * sin(phi), -cos(th), st * cos(phi));
}

// HDRI (Länge/Breite, RGBE) in Richtung d
RT_FN vec3 hdriAt(vec3 d)
{
    int w = ug(HU_ENVW);
    int h = ug(HU_ENVH);
    int off = ug(HU_ENVOFF);
    vec2 uv = envUv(d);
    float x = mod(uv.x * float(w) - 0.5f, float(w));
    float y = clamp(uv.y * float(h) - 0.5f, 0.0f, float(h - 1));
    int x0 = int(floor(x));
    int y0 = int(floor(y));
    int x1 = (x0 + 1) % w;
    int y1 = min(y0 + 1, h - 1);
    float fx = x - float(x0);
    float fy = y - float(y0);
    vec3 a = rgbe(T[off + y0 * w + x0]);
    vec3 b = rgbe(T[off + y0 * w + x1]);
    vec3 c = rgbe(T[off + y1 * w + x0]);
    vec3 dd = rgbe(T[off + y1 * w + x1]);
    return mix(mix(a, b, fx), mix(c, dd, fx), fy) * F[H_ENVINT];
}

// Diffuse Einstrahlung der Umgebung für die Normale n (Mittelwert der Leuchtdichte, kosinusgewichtet)
RT_FN vec3 irradiance(vec3 n)
{
    int off = ug(HU_IRROFF);
    vec2 uv = envUv(n);
    float x = mod(uv.x * float(IRR_W) - 0.5f, float(IRR_W));
    float y = clamp(uv.y * float(IRR_H) - 0.5f, 0.0f, float(IRR_H - 1));
    int x0 = int(floor(x));
    int y0 = int(floor(y));
    int x1 = (x0 + 1) % IRR_W;
    int y1 = min(y0 + 1, IRR_H - 1);
    float fx = x - float(x0);
    float fy = y - float(y0);
    int a = off + (y0 * IRR_W + x0) * 3;
    int b = off + (y0 * IRR_W + x1) * 3;
    int c = off + (y1 * IRR_W + x0) * 3;
    int d = off + (y1 * IRR_W + x1) * 3;
    vec3 top = mix(vec3(G[a], G[a + 1], G[a + 2]), vec3(G[b], G[b + 1], G[b + 2]), fx);
    vec3 bottom = mix(vec3(G[c], G[c + 1], G[c + 2]), vec3(G[d], G[d + 1], G[d + 2]), fx);
    return mix(top, bottom, fy) * F[H_ENVINT];
}

RT_FN vec3 envRadiance(vec3 d)
{
    if (ug(HU_ENVW) > 0)
        return hdriAt(d);
    float t = clamp(d.z, 0.0f, 1.0f);
    return mix(fvec(H_HORIZON), fvec(H_SKY), sqrt(t)) * F[H_AMBIENT];
}

// Erster Eintrag i einer Verteilung (n + 1 Stützwerte ab off) mit G[off + i + 1] > r
RT_FN int cdfFind(int off, int n, float r)
{
    int lo = 0;
    int hi = n - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (G[off + mid + 1] > r)
            hi = mid;
        else
            lo = mid + 1;
    }
    return lo;
}

RT_FN float envCellPdf(int x, int y, float v)
{
    int sw = ug(HU_ENVSW);
    int sh = ug(HU_ENVSH);
    int off = ug(HU_ENVCDF);
    int row = off + sh + 1 + y * (sw + 1);
    float p = (G[off + y + 1] - G[off + y]) * (G[row + x + 1] - G[row + x]) * float(sw * sh);
    float st = sin(v * RT_PI);
    return st > 1e-5f ? p / (2.0f * RT_PI * RT_PI * st) : 0.0f;
}

// Umgebungsrichtung nach Helligkeit wählen; pdf je Raumwinkel
RT_FN vec3 sampleEnv(RT_INOUT(uint) seed, RT_OUT(float) pdf)
{
    int sw = ug(HU_ENVSW);
    int sh = ug(HU_ENVSH);
    int off = ug(HU_ENVCDF);
    int y = cdfFind(off, sh, rnd(seed));
    int x = cdfFind(off + sh + 1 + y * (sw + 1), sw, rnd(seed));
    float u = (float(x) + rnd(seed)) / float(sw);
    float v = (float(y) + rnd(seed)) / float(sh);
    pdf = envCellPdf(x, y, v);
    return envDir(u, v);
}

RT_FN float envPdf(vec3 d)
{
    int sw = ug(HU_ENVSW);
    int sh = ug(HU_ENVSH);
    vec2 uv = envUv(d);
    float u = fract(uv.x);
    float v = clamp(uv.y, 0.0f, 0.99999f);
    return envCellPdf(min(int(u * float(sw)), sw - 1), min(int(v * float(sh)), sh - 1), v);
}

// Farbe der Seite an ihrem Schnittpunkt mit dem Strahl
RT_FN vec3 pageColor(vec3 o, vec3 d)
{
    float t = (F[H_GROUNDZ] - o.z) / d.z;
    vec3 g = o + d * t;
    int w = ug(HU_BDW);
    int h = ug(HU_BDH);
    if (w > 0 && h > 0) {
        float u = (g.x - F[H_BDRECT]) / F[H_BDRECT + 2];
        float v = (g.y - F[H_BDRECT + 1]) / F[H_BDRECT + 3];
        if (u >= 0.0f && u <= 1.0f && v >= 0.0f && v <= 1.0f) {
            int x = clamp(int(u * float(w)), 0, w - 1);
            int y = clamp(int(v * float(h)), 0, h - 1);
            return unpackLinear(BD[y * w + x]);
        }
    }
    return fvec(H_PAGE);
}

// Wie stark wirft ein Teil Schatten (Glas schwächer)
RT_FN float shadowStrength(int b)
{
    if (b < 0)
        return 1.0f;
    return 1.0f - 0.85f * F[bodyF(b) + B_TRANS];
}

// Lichtdurchlass 0..1 von p in Richtung L; k = Weichheit über das Distanzfeld (gross = hart, für
// Abtastung der Lichtscheibe; klein = weicher Rand mit einem einzigen Strahl)
RT_FN float shadowRay(vec3 p, vec3 L, float k, int group, float tmax)
{
    float res = 1.0f;
    float eps = F[H_EPS];
    vec2 tb = boxHit(p, safeInv(L), fvec(H_SMIN), fvec(H_SMAX));
    float t = max(eps * 4.0f, tb.x);
    float te = min(tb.y, tmax);
    int steps = ug(HU_SHSTEPS);
    for (int i = 0; i < steps; ++i) {
        if (t > te)
            break;
        int hb;
        float h = sceneDist(p + L * t, 1, group, hb);
        float st = shadowStrength(hb);
        if (h < eps) {
            res = min(res, 1.0f - st);
            break;
        }
        res = min(res, 1.0f - st * (1.0f - clamp(k * h / t, 0.0f, 1.0f)));
        if (res < 0.01f)
            break;
        t += clamp(h, eps, 20.0f);
    }
    int mb;
    int tr;
    float u;
    float v;
    if (meshesHit(p, L, tmax, 1, group, mb, tr, u, v) > 0.0f)
        res = min(res, 1.0f - shadowStrength(mb));
    return res;
}

RT_FN void basis(vec3 n, RT_OUT(vec3) t1, RT_OUT(vec3) t2)
{
    vec3 a = abs(n.x) < 0.9f ? vec3(1.0f, 0.0f, 0.0f) : vec3(0.0f, 1.0f, 0.0f);
    t1 = normalize(cross(n, a));
    t2 = cross(n, t1);
}

// Gleichverteilt in einem Kegel um L (Lichtscheibe)
RT_FN vec3 coneSample(vec3 L, float cosMax, RT_INOUT(uint) seed)
{
    vec3 t1;
    vec3 t2;
    basis(L, t1, t2);
    float ct = 1.0f - rnd(seed) * (1.0f - cosMax);
    float st = sqrt(max(0.0f, 1.0f - ct * ct));
    float phi = rnd(seed) * 2.0f * RT_PI;
    return t1 * (cos(phi) * st) + t2 * (sin(phi) * st) + L * ct;
}

RT_FN vec3 cosineSample(vec3 n, RT_INOUT(uint) seed)
{
    vec3 t1;
    vec3 t2;
    basis(n, t1, t2);
    float r = sqrt(rnd(seed));
    float phi = rnd(seed) * 2.0f * RT_PI;
    return t1 * (cos(phi) * r) + t2 * (sin(phi) * r) + n * sqrt(max(0.0f, 1.0f - r * r));
}

// Scheinwerfer: Anteil in Richtung w (vom Licht weg)
RT_FN float spotFactor(int l, vec3 w)
{
    vec3 s = fvec(l + L_SPOT);
    if (dot(s, s) < 0.5f)
        return 1.0f;
    return smoothstep(F[l + L_SPOTOUT], F[l + L_SPOTIN], dot(s, w));
}

// Punkt auf Licht l, gesehen von p: Richtung, Abstand, pdf je Raumwinkel (0 = nichts) und Leuchtdichte
RT_FN vec3 sampleLight(int l, vec3 p, RT_INOUT(uint) seed, bool jitter, RT_OUT(float) dist, RT_OUT(float) pdf, RT_OUT(vec3) le)
{
    int type = int(F[l + L_TYPE] + 0.5f);
    dist = RT_BIG;
    pdf = 0.0f;
    le = vec3(0.0f);
    if (type == 0) {
        vec3 L0 = jitter ? coneSample(fvec(l + L_DIR), F[l + L_COSMAX], seed) : fvec(l + L_DIR);
        pdf = F[l + L_INVOMEGA];
        le = fvec(l + L_COLOR) * pdf;
        return L0;
    }
    vec3 c = fvec(l + L_POS);
    if (type == 1) {
        vec3 dc = c - p;
        float d2 = dot(dc, dc);
        float r = F[l + L_RADIUS];
        if (d2 <= r * r * 1.0001f)
            return vec3(0.0f, 0.0f, 1.0f);
        float dd = sqrt(d2);
        float cosMax = sqrt(max(0.0f, 1.0f - r * r / d2));
        vec3 L1 = jitter ? coneSample(dc / dd, cosMax, seed) : dc / dd;
        float b = dot(L1, dc);
        dist = b - sqrt(max(0.0f, b * b - d2 + r * r));
        pdf = 1.0f / (2.0f * RT_PI * max(1.0f - cosMax, 1e-7f));
        le = fvec(l + L_COLOR) * spotFactor(l, -L1);
        return L1;
    }
    float u = jitter ? rnd(seed) * 2.0f - 1.0f : 0.0f;
    float v = jitter ? rnd(seed) * 2.0f - 1.0f : 0.0f;
    vec3 a = fvec(l + L_AXIS);
    vec3 x;
    vec3 nl;
    float area;
    if (type == 2) {
        // Röhre: als p zugewandter Streifen in Röhrenbreite (gleicher Umriss)
        vec3 ax = normalize(a);
        vec3 x0 = c + a * u;
        vec3 off = p - x0;
        off = off - ax * dot(off, ax);
        float lo = length(off);
        if (lo < 1e-6f)
            return vec3(0.0f, 0.0f, 1.0f);
        nl = off / lo;
        float r = F[l + L_RADIUS];
        x = x0 + cross(ax, nl) * (r * v);
        area = 4.0f * r * length(a);
    } else {
        vec3 b2 = fvec(l + L_AXIS2);
        x = c + a * u + b2 * v;
        nl = normalize(cross(a, b2));
        area = 4.0f * length(a) * length(b2);
    }
    vec3 dl = x - p;
    float d2 = dot(dl, dl);
    float dd = sqrt(max(d2, 1e-12f));
    vec3 L2 = dl / dd;
    float cl = dot(nl, -L2);
    if (cl <= 1e-4f)
        return L2;
    dist = dd;
    pdf = d2 / (cl * area);
    le = fvec(l + L_COLOR);
    return L2;
}

// Lichter, die der Strahl o + t d vor tmax trifft (Sonnen nur, wenn er nichts trifft): Leuchtdichte, gewichtet
// gegen die direkte Abtastung (lastPdf 0 = keine Gewichtung)
RT_FN vec3 lightsHit(vec3 o, vec3 d, float tmax, float lastPdf)
{
    vec3 res = vec3(0.0f);
    int nl = ug(HU_NLIGHTS);
    int fl = ug(HU_FLIGHTS);
    for (int i = 0; i < nl; ++i) {
        int l = fl + i * L_SIZE;
        int type = int(F[l + L_TYPE] + 0.5f);
        float pl = 0.0f;
        vec3 le = vec3(0.0f);
        if (type == 0) {
            if (tmax < RT_BIG * 0.5f || dot(d, fvec(l + L_DIR)) < F[l + L_COSMAX])
                continue;
            pl = F[l + L_INVOMEGA];
            le = fvec(l + L_COLOR) * pl;
        } else if (type == 1) {
            vec3 oc = o - fvec(l + L_POS);
            float r = F[l + L_RADIUS];
            float c2 = dot(oc, oc);
            float b = dot(oc, d);
            float disc = b * b - c2 + r * r;
            if (c2 <= r * r || disc < 0.0f)
                continue;
            float t = -b - sqrt(disc);
            if (t <= 0.0f || t >= tmax)
                continue;
            pl = 1.0f / (2.0f * RT_PI * max(1.0f - sqrt(max(0.0f, 1.0f - r * r / c2)), 1e-7f));
            le = fvec(l + L_COLOR) * spotFactor(l, -d);
        } else if (type == 2) {
            vec3 a = fvec(l + L_AXIS);
            float hl = length(a);
            vec3 ax = a / hl;
            float r = F[l + L_RADIUS];
            vec3 oc = o - fvec(l + L_POS);
            vec3 dp = d - ax * dot(d, ax);
            vec3 op = oc - ax * dot(oc, ax);
            float qa = dot(dp, dp);
            float qb = dot(op, dp);
            float qc = dot(op, op) - r * r;
            float disc = qb * qb - qa * qc;
            if (qa < 1e-12f || qc <= 0.0f || disc < 0.0f)
                continue;
            float t = (-qb - sqrt(disc)) / qa;
            if (t <= 0.0f || t >= tmax || abs(dot(oc + d * t, ax)) > hl)
                continue;
            float cl = abs(dot(normalize(op), d));
            if (cl <= 1e-4f)
                continue;
            pl = t * t / (cl * 4.0f * r * hl);
            le = fvec(l + L_COLOR);
        } else {
            vec3 a = fvec(l + L_AXIS);
            vec3 b2 = fvec(l + L_AXIS2);
            vec3 nn = normalize(cross(a, b2));
            float den = dot(d, nn);
            if (den >= -1e-6f)
                continue;
            float t = dot(fvec(l + L_POS) - o, nn) / den;
            if (t <= 0.0f || t >= tmax)
                continue;
            vec3 x = o + d * t - fvec(l + L_POS);
            if (abs(dot(x, a)) > dot(a, a) || abs(dot(x, b2)) > dot(b2, b2))
                continue;
            pl = t * t / (-den * 4.0f * length(a) * length(b2));
            le = fvec(l + L_COLOR);
        }
        float w = lastPdf > 0.0f ? lastPdf * lastPdf / (lastPdf * lastPdf + pl * pl) : 1.0f;
        res += le * w;
    }
    return res;
}

// Verdeckung der Seite an Punkt g (Schattenfänger), 0..1: Anteil des Lichts (Lichter und Umgebung),
// den die Körper abhalten
RT_FN float groundOcclusion(vec3 g, RT_INOUT(uint) seed, bool jitter)
{
    int nl = ug(HU_NLIGHTS);
    int fl = ug(HU_FLIGHTS);
    float total = 0.0f;
    float lit = 0.0f;
    for (int i = 0; i < nl; ++i) {
        int l = fl + i * L_SIZE;
        float dist;
        float pdf;
        vec3 le;
        vec3 L = sampleLight(l, g, seed, jitter, dist, pdf, le);
        if (pdf <= 0.0f)
            continue;
        float w = luminance(le) / pdf * max(L.z, 0.0f);
        if (w <= 0.0f)
            continue;
        total += w;
        if (F[l + L_SHADOW] < 0.5f) {
            lit += w;
            continue;
        }
        lit += w * shadowRay(g, L, jitter ? 1e4f : F[l + L_SOFT], -1, dist);
    }
    if (ug(HU_ENVW) > 0) {
        float we = luminance(irradiance(vec3(0.0f, 0.0f, 1.0f))) * RT_PI;
        total += we;
        if (jitter) {
            // nur die Sichtbarkeit abtasten, mit der genauen Helligkeit gewichtet: Unverdeckt ergibt das genau 0.
            // (Mit π·L(wi) je Abtastung und der Begrenzung auf 0..1 unten blieb bei ungleichmässigem Himmel, etwa
            // Abendlicht, auch auf freier Fläche ein Rest Schatten: das ganze Bildrechteck wurde sichtbar dunkler.)
            vec3 wi = cosineSample(vec3(0.0f, 0.0f, 1.0f), seed);
            lit += we * shadowRay(g, wi, 1e4f, -1, RT_BIG);
        } else {
            lit += we;
        }
    }
    return total > 0.0f ? clamp(1.0f - lit / total, 0.0f, 1.0f) : 0.0f;
}

// Seite, wie sie in Spiegelungen erscheint: ihre Farbe, im Schatten der Körper dunkler
RT_FN vec3 pageRadiance(vec3 o, vec3 d, RT_INOUT(uint) seed, bool jitter)
{
    vec3 c = pageColor(o, d);
    if (ug(HU_GROUND) != 0) {
        float t = (F[H_GROUNDZ] - o.z) / d.z;
        c = c * (1.0f - groundOcclusion(o + d * t, seed, jitter) * F[H_SHADOWOP]);
    }
    return c;
}

RT_FN vec3 capLum(vec3 c, float cap)
{
    float l = luminance(c);
    return l > cap ? c * (cap / l) : c;
}

// --- Feuer und Rauch (Volumen) -------------------------------------------------------------
// Gitter achsparallel in der Welt; je Zelle Leuchten (Leuchtdichte je mm) und Auslöschung je mm

RT_FN vec4 volVoxel(int off, int nx, int ny, int x, int y, int z)
{
    int i = off + ((z * ny + y) * nx + x) * 4;
    return vec4(G[i], G[i + 1], G[i + 2], G[i + 3]);
}

RT_FN vec4 lerp4(vec4 a, vec4 b, float t)
{
    return vec4(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t);
}

// Wert an Weltpunkt p (trilinear)
RT_FN vec4 volAt(int fv, int uv, vec3 p)
{
    float cell = F[fv + V_CELL];
    int nx = int(F[fv + V_DIM] + 0.5f);
    int ny = int(F[fv + V_DIM + 1] + 0.5f);
    int nz = int(F[fv + V_DIM + 2] + 0.5f);
    vec3 g = (p - fvec(fv + V_MIN)) / cell - vec3(0.5f);
    float fx = floor(g.x);
    float fy = floor(g.y);
    float fz = floor(g.z);
    float tx = g.x - fx;
    float ty = g.y - fy;
    float tz = g.z - fz;
    int x0 = clamp(int(fx), 0, nx - 1);
    int y0 = clamp(int(fy), 0, ny - 1);
    int z0 = clamp(int(fz), 0, nz - 1);
    int x1 = clamp(int(fx) + 1, 0, nx - 1);
    int y1 = clamp(int(fy) + 1, 0, ny - 1);
    int z1 = clamp(int(fz) + 1, 0, nz - 1);
    int off = ug(uv + VU_VOX);
    vec4 a = lerp4(volVoxel(off, nx, ny, x0, y0, z0), volVoxel(off, nx, ny, x1, y0, z0), tx);
    vec4 b = lerp4(volVoxel(off, nx, ny, x0, y1, z0), volVoxel(off, nx, ny, x1, y1, z0), tx);
    vec4 c = lerp4(volVoxel(off, nx, ny, x0, y0, z1), volVoxel(off, nx, ny, x1, y0, z1), tx);
    vec4 d = lerp4(volVoxel(off, nx, ny, x0, y1, z1), volVoxel(off, nx, ny, x1, y1, z1), tx);
    return lerp4(lerp4(a, b, ty), lerp4(c, d, ty), tz);
}

// Strahl o + t d bis tmax durch alle Volumen: Leuchten samt Rauch (von der Umgebung aufgehellt), das
// ankommt; trans = Durchlass (was dahinter liegt, wird damit abgeschwächt)
RT_FN vec3 marchVolumes(vec3 o, vec3 d, float tmax, RT_INOUT(uint) seed, bool jitter, RT_OUT(float) trans)
{
    vec3 em = vec3(0.0f);
    trans = 1.0f;
    int nv = ug(HU_NVOLS);
    if (nv == 0)
        return em;
    vec3 inv = safeInv(d);
    vec3 amb = irradiance(vec3(0.0f, 0.0f, 1.0f)) * (1.0f / RT_PI);
    for (int i = 0; i < nv; ++i) {
        int fv = ug(HU_FVOLS) + i * V_SIZE;
        int uv = ug(HU_UVOLS) + i * VU_SIZE;
        vec2 tb = boxHit(o, inv, fvec(fv + V_MIN), fvec(fv + V_MAX));
        float t0 = max(tb.x, 0.0f);
        float t1 = min(tb.y, tmax);
        if (t1 <= t0)
            continue;
        int steps = min(int((t1 - t0) / (F[fv + V_CELL] * 0.7f)) + 1, 384);
        float dt = (t1 - t0) / float(steps);
        float t = t0 + dt * (jitter ? rnd(seed) : 0.5f);
        float alb = F[fv + V_ALB];
        for (int k = 0; k < steps; ++k) {
            vec4 s = volAt(fv, uv, o + d * t);
            float tau = s.w * dt;
            float a = exp(-tau);
            vec3 src = vec3(s.x, s.y, s.z) + amb * (alb * s.w);
            em += src * (trans * (tau > 1e-5f ? (1.0f - a) / s.w : dt));
            trans *= a;
            t += dt;
            if (trans < 0.002f)
                break;
        }
    }
    return em;
}

// Feuer als Lichtquelle von p aus: eine Zelle nach Helligkeit wählen (Vorschau: die Mitte des Leuchtens).
// Rückgabe = Bestrahlungsstärke senkrecht zu L (mal f·cos ergibt den Beitrag); 0 = nichts
RT_FN vec3 sampleVolumeLight(int i, vec3 p, RT_INOUT(uint) seed, bool jitter, RT_OUT(vec3) L, RT_OUT(float) dist)
{
    int fv = ug(HU_FVOLS) + i * V_SIZE;
    int uv = ug(HU_UVOLS) + i * VU_SIZE;
    float cell = F[fv + V_CELL];
    vec3 x;
    vec3 I;
    if (jitter) {
        int n = ug(uv + VU_N);
        int off = ug(uv + VU_CDF);
        int c = cdfFind(off, n, rnd(seed));
        float pc = G[off + c + 1] - G[off + c];
        if (pc <= 0.0f) {
            L = vec3(0.0f, 0.0f, 1.0f);
            dist = 0.0f;
            return vec3(0.0f);
        }
        int nx = int(F[fv + V_DIM] + 0.5f);
        int ny = int(F[fv + V_DIM + 1] + 0.5f);
        int cx = c % nx;
        int cy = (c / nx) % ny;
        int cz = c / (nx * ny);
        x = fvec(fv + V_MIN) + vec3(float(cx) + rnd(seed), float(cy) + rnd(seed), float(cz) + rnd(seed)) * cell;
        int vo = ug(uv + VU_VOX) + c * 4;
        I = vec3(G[vo], G[vo + 1], G[vo + 2]) * (cell * cell * cell / pc);
    } else {
        x = fvec(fv + V_CEN);
        I = fvec(fv + V_INT);
    }
    vec3 dl = x - p;
    float d2 = dot(dl, dl);
    dist = sqrt(max(d2, 1e-12f));
    L = dl / dist;
    // nicht unendlich hell ganz nahe an einer Zelle (Docht, Kerzenrand)
    return I * (F[fv + V_LIGHT] / max(d2, 16.0f * cell * cell));
}

// --- Material (physikalisch: Mikrofacetten nach GGX) ---------------------------------------
// Schichten: Klarlack (Spiegelung %), darunter Glanz (Metall mit gemessener Farbe oder Fresnel des
// Nichtmetalls), diffuse Farbe und Brechung (Glas). Rauheit r -> alpha = r², gerichtet (anisotrop) für
// gebürstetes Metall: quer zu den Rillen rauer als längs.
struct Mat {
    vec3 nrm;
    vec3 tng;     // quer zu den Rillen (alpha x)
    vec3 btg;     // längs der Rillen (alpha y)
    vec3 base;
    vec3 kd;      // diffuse Farbe mal Anteil
    vec3 comp;    // Ausgleich der Mehrfachstreuung (rau spiegelndes Metall verliert sonst Licht)
    float metal;
    float trans;
    float ior;
    float sd;     // Stärke der Fresnel-Spiegelung des Nichtmetalls
    float ax;
    float ay;
    float coat;   // Klarlack: Reflexion senkrecht (0 = keiner)
    float fcv;    // Klarlack-Fresnel zur Kamera
    float pc;     // Wahrscheinlichkeiten der Schichten beim Fortsetzen
    float ps;
    float pd;
    float pt;
    float sss;    // Anteil der diffusen Farbe, der durchscheint (im Inneren gestreut)
    float pss;    // Wahrscheinlichkeit des Durchscheinens beim Fortsetzen
    float wss;    // Gewicht des Durchscheinens (ohne Farbe, die liefert der Weg im Inneren)
};

RT_FN vec3 toLocal(Mat m, vec3 v) { return vec3(dot(v, m.tng), dot(v, m.btg), dot(v, m.nrm)); }
RT_FN vec3 fromLocal(Mat m, vec3 v) { return m.tng * v.x + m.btg * v.y + m.nrm * v.z; }

RT_FN float ggxD(vec3 h, float ax, float ay)
{
    float x = h.x / ax;
    float y = h.y / ay;
    float k = x * x + y * y + h.z * h.z;
    return 1.0f / (RT_PI * ax * ay * k * k);
}

RT_FN float ggxLambda(vec3 v, float ax, float ay)
{
    float z2 = max(v.z * v.z, 1e-8f);
    float a2 = (ax * ax * v.x * v.x + ay * ay * v.y * v.y) / z2;
    return (sqrt(1.0f + a2) - 1.0f) * 0.5f;
}

// Sichtbare Mikrofacetten-Normale (Kugelkappe, Dupuy & Benyoub 2023); v lokal mit v.z > 0
RT_FN vec3 sampleVndf(vec3 v, float ax, float ay, float u1, float u2)
{
    vec3 vh = normalize(vec3(ax * v.x, ay * v.y, v.z));
    float phi = 2.0f * RT_PI * u1;
    float z = (1.0f - u2) * (1.0f + vh.z) - vh.z;
    float st = sqrt(clamp(1.0f - z * z, 0.0f, 1.0f));
    vec3 hh = vec3(st * cos(phi), st * sin(phi), z) + vh;
    return normalize(vec3(ax * hh.x, ay * hh.y, max(hh.z, 1e-6f)));
}

// Fresnel eines Nichtleiters; eta = Brechzahl dahinter / davor, c = Kosinus zur Normalen
RT_FN float fresnelDielectric(float c, float eta)
{
    float s2 = (1.0f - c * c) / (eta * eta);
    if (s2 >= 1.0f)
        return 1.0f;
    float ct = sqrt(1.0f - s2);
    float rs = (c - eta * ct) / (c + eta * ct);
    float rp = (eta * c - ct) / (eta * c + ct);
    return 0.5f * (rs * rs + rp * rp);
}

// Anteil, den eine raue Spiegelung ohne Fresnel zurückwirft (Näherung nach Karis)
RT_FN float ggxAlbedo(float ndv, float rough)
{
    float rx = 1.0f - rough;
    float ry = 0.0425f - 0.0275f * rough;
    float rz = 1.04f - 0.572f * rough;
    float rw = 0.022f * rough - 0.04f;
    float a004 = min(rx * rx, exp2(-9.28f * ndv)) * rx + ry;
    return clamp((-1.04f * a004 + rz) + (1.04f * a004 + rw), 0.05f, 1.0f);
}

RT_FN vec3 specF(Mat m, float c)
{
    float fd = fresnelDielectric(c, m.ior) * m.sd;
    float k = pow(1.0f - clamp(c, 0.0f, 1.0f), 5.0f);
    vec3 fm = (m.base + (vec3(1.0f) - m.base) * k) * m.comp;
    return mix(vec3(fd), fm, m.metal);
}

RT_FN float coatF(Mat m, float c) { return m.coat + (1.0f - m.coat) * pow(1.0f - clamp(c, 0.0f, 1.0f), 5.0f); }

// Spektrum für Farbzerstreuung: Wellenlänge 0 (blau) .. 1 (rot) -> Gewicht je Kanal, im Mittel weiss
RT_FN vec3 spectrum(float lam)
{
    vec3 w = vec3(max(0.0f, 1.0f - abs(lam - 0.8333f) * 3.0f), max(0.0f, 1.0f - abs(lam - 0.5f) * 3.0f),
                  max(0.0f, 1.0f - abs(lam - 0.1667f) * 3.0f));
    return w * vec3(3.4286f, 3.0f, 3.4286f);
}

RT_FN Mat makeMat(int fb, Surf sf, vec3 n, vec3 groove, vec3 V, bool jitter)
{
    Mat m;
    m.nrm = n;
    vec3 t = cross(n, groove - n * dot(n, groove));
    if (dot(t, t) < 1e-8f) {
        vec3 t2;
        basis(n, t, t2);
    }
    m.tng = normalize(t);
    m.btg = cross(m.nrm, m.tng);
    m.base = sf.albedo;
    m.metal = clamp(sf.metal, 0.0f, 1.0f);
    m.trans = clamp(F[fb + B_TRANS], 0.0f, 1.0f);
    m.ior = max(F[fb + B_IOR], 1.0001f);
    float rough = clamp(sf.rough, 0.0f, 1.0f);
    float a = max(rough * rough, 0.001f);
    float asp = sqrt(1.0f - 0.9f * clamp(sf.aniso, 0.0f, 1.0f));
    m.ax = max(a / asp, 0.001f);
    m.ay = max(a * asp, 0.001f);
    m.sd = mix(clamp(F[fb + B_GLOSS] * 2.0f, 0.0f, 2.5f), 1.0f, m.trans);
    float ndv = clamp(dot(n, V), 1e-4f, 1.0f);
    m.comp = vec3(1.0f) + m.base * (1.0f / ggxAlbedo(ndv, rough) - 1.0f);
    float fdv = fresnelDielectric(ndv, m.ior);
    float kdw = (1.0f - m.metal) * (1.0f - m.trans) * max(0.0f, 1.0f - fdv * m.sd);
    m.kd = m.base * kdw;
    m.sss = jitter ? clamp(F[fb + B_TRANSL], 0.0f, 1.0f) : 0.0f;
    m.coat = clamp(F[fb + B_REFL], 0.0f, 1.0f);
    m.fcv = m.coat > 0.0f ? coatF(m, ndv) : 0.0f;
    float ws = luminance(specF(m, ndv));
    ws = ws > 0.0f ? ws * 1.5f + 0.03f : 0.0f;
    float wd = luminance(m.kd) * (1.0f - m.sss);
    float wsss = luminance(m.kd) * m.sss;
    float wt = (1.0f - m.metal) * m.trans * (1.0f - fdv);
    float sum = ws + wd + wsss + wt;
    if (sum <= 0.0f) {
        ws = 1.0f;
        sum = 1.0f;
    }
    m.pc = m.fcv;
    m.ps = (1.0f - m.fcv) * ws / sum;
    m.pd = (1.0f - m.fcv) * wd / sum;
    m.pt = (1.0f - m.fcv) * wt / sum;
    m.pss = (1.0f - m.fcv) * wsss / sum;
    m.wss = (1.0f - m.fcv) * kdw * m.sss;
    return m;
}

// Spiegelnde und diffuse Schichten für Licht aus L (Welt): Rückgabe f·cos, pdf = Wahrscheinlichkeit, mit
// der das Fortsetzen (ohne Brechung) diese Richtung wählt
RT_FN vec3 bsdfEval(Mat m, vec3 V, vec3 L, RT_OUT(float) pdf)
{
    pdf = 0.0f;
    vec3 v = toLocal(m, V);
    vec3 l = toLocal(m, L);
    if (v.z <= 0.0f || l.z <= 0.0f)
        return vec3(0.0f);
    vec3 h = normalize(v + l);
    float vh = clamp(dot(v, h), 1e-6f, 1.0f);
    float lv = ggxLambda(v, m.ax, m.ay);
    float dd = ggxD(h, m.ax, m.ay);
    float g2 = 1.0f / (1.0f + lv + ggxLambda(l, m.ax, m.ay));
    vec3 res = (specF(m, vh) * (dd * g2 / (4.0f * v.z * l.z)) + m.kd * ((1.0f - m.sss) / RT_PI)) * (1.0f - m.fcv);
    pdf = m.ps * dd / (4.0f * v.z * (1.0f + lv)) + m.pd * l.z / RT_PI;
    if (m.coat > 0.0f) {
        float lc = ggxLambda(v, 0.002f, 0.002f);
        float dc = ggxD(h, 0.002f, 0.002f);
        float gc = 1.0f / (1.0f + lc + ggxLambda(l, 0.002f, 0.002f));
        res += vec3(coatF(m, vh) * dc * gc / (4.0f * v.z * l.z));
        pdf += m.pc * dc / (4.0f * v.z * (1.0f + lc));
    }
    return res * l.z;
}

// Für das Feuer als Lichtquelle: nur die Schichten, die das Fortsetzen nicht selbst trifft (diffus und raue
// Spiegelung). Glatte Spiegelung, Klarlack und Brechung sehen das Feuer über den fortgesetzten Strahl.
#define RT_ROUGH_SPLIT 0.1f
RT_FN vec3 bsdfRough(Mat m, vec3 V, vec3 L)
{
    vec3 v = toLocal(m, V);
    vec3 l = toLocal(m, L);
    if (v.z <= 0.0f || l.z <= 0.0f)
        return vec3(0.0f);
    vec3 res = m.kd * ((1.0f - m.sss) / RT_PI);
    if (max(m.ax, m.ay) >= RT_ROUGH_SPLIT) {
        vec3 h = normalize(v + l);
        float vh = clamp(dot(v, h), 1e-6f, 1.0f);
        float g2 = 1.0f / (1.0f + ggxLambda(v, m.ax, m.ay) + ggxLambda(l, m.ax, m.ay));
        res += specF(m, vh) * (ggxD(h, m.ax, m.ay) * g2 / (4.0f * v.z * l.z));
    }
    return res * ((1.0f - m.fcv) * l.z);
}

// Einzelstreu-Albedo aus der gewünschten diffusen Farbe (Pixar, «Approximate Reflectance Profiles»)
RT_FN vec3 sssAlbedo(vec3 a)
{
    vec3 s = vec3(sqrt(9.59217f + 41.6808f * a.x + 17.7126f * a.x * a.x), sqrt(9.59217f + 41.6808f * a.y + 17.7126f * a.y * a.y),
                  sqrt(9.59217f + 41.6808f * a.z + 17.7126f * a.z * a.z));
    vec3 k = vec3(4.09712f) + a * 4.20863f - s;
    return vec3(1.0f) - k * k;
}

RT_FN vec3 uniformSphere(RT_INOUT(uint) seed)
{
    float z = 1.0f - 2.0f * rnd(seed);
    float r = sqrt(max(0.0f, 1.0f - z * z));
    float phi = rnd(seed) * 2.0f * RT_PI;
    return vec3(r * cos(phi), r * sin(phi), z);
}

// Licht direkt auf eine weisse Lambert-Fläche (Austritt beim Durchscheinen)
RT_FN vec3 lambertDirect(vec3 po, vec3 n, RT_INOUT(uint) seed, bool receives, int group)
{
    vec3 res = vec3(0.0f);
    int nl = ug(HU_NLIGHTS);
    int fl = ug(HU_FLIGHTS);
    for (int i = 0; i < nl; ++i) {
        int l = fl + i * L_SIZE;
        float dist;
        float pl;
        vec3 le;
        vec3 L = sampleLight(l, po, seed, true, dist, pl, le);
        float c = dot(n, L);
        if (pl <= 0.0f || c <= 0.0f)
            continue;
        float s = receives && F[l + L_SHADOW] > 0.5f ? shadowRay(po, L, 1e4f, group, dist) : 1.0f;
        float pb = c / RT_PI;
        res += le * (c / RT_PI * s * pl / (pl * pl + pb * pb));
    }
    if (ug(HU_ENVSW) > 0) {
        float pe;
        vec3 L = sampleEnv(seed, pe);
        float c = dot(n, L);
        if (pe > 0.0f && c > 0.0f && L.z > 0.0f) {
            float s = receives ? shadowRay(po, L, 1e4f, group, RT_BIG) : 1.0f;
            float pb = c / RT_PI;
            res += envRadiance(L) * (c / RT_PI * s * pe / (pe * pe + pb * pb));
        }
    }
    for (int i = 0; i < ug(HU_NVOLS); ++i) {
        vec3 L;
        float dist;
        vec3 E = sampleVolumeLight(i, po, seed, true, L, dist);
        float c = dot(n, L);
        if (c <= 0.0f || E.x + E.y + E.z <= 0.0f)
            continue;
        float s = receives ? shadowRay(po, L, 1e4f, group, dist) : 1.0f;
        res += E * (c / RT_PI * s);
    }
    return res;
}

// --- Strahlverfolgung ---------------------------------------------------------------------
struct SurfHit {
    float t;
    int body;
    int tri;
    float bu;
    float bv;
};

RT_FN SurfHit traceFirst(vec3 o, vec3 d)
{
    SurfHit h;
    int hb;
    float ts = march(o, d, RT_BIG, hb);
    int mb;
    int tr;
    float u;
    float v;
    float tm = meshesHit(o, d, ts > 0.0f ? ts : RT_BIG, 0, -1, mb, tr, u, v);
    h.t = -1.0f;
    h.body = -1;
    h.tri = -1;
    h.bu = 0.0f;
    h.bv = 0.0f;
    if (tm > 0.0f) {
        h.t = tm;
        h.body = mb;
        h.tri = tr;
        h.bu = u;
        h.bv = v;
    } else if (ts > 0.0f) {
        h.t = ts;
        h.body = hb;
    }
    return h;
}

// Austrittspunkt aus einem Netz von innen
RT_FN float meshExit(int b, vec3 o, vec3 d, RT_OUT(vec3) nOut)
{
    int tr;
    float u;
    float v;
    float t = meshHit(b, o, d, RT_BIG, tr, u, v);
    nOut = vec3(0.0f, 0.0f, 1.0f);
    if (t < 0.0f)
        return -1.0f;
    int fb = bodyF(b);
    int ub = bodyU(b);
    vec3 n = dirToWorld(fb, meshNormal(ub, tr, u, v));
    if (dot(n, d) < 0.0f)
        n = -n;
    nOut = n;
    return t;
}

// Ein Abtastwert: Farbe (linear, vormultipliziert) und Deckung. Pfadverfolgung mit direkter Abtastung
// der Lichter und der Umgebung (gewichtet nach Veach). Ohne Streuung (ein einziger Abtastwert) eine
// ruhige Vorschau: Lichtmitte, Umgebung diffus aus der Einstrahlung, Spiegelung ohne Streuung.
RT_FN vec4 tracePath(vec3 o, vec3 d, RT_INOUT(uint) seed, bool jitter, RT_OUT(vec3) aovAlbedo, RT_OUT(vec3) aovNormal, RT_OUT(float) aovSpec)
{
    aovAlbedo = vec3(0.0f);
    aovNormal = vec3(0.0f);
    aovSpec = 0.0f;
    vec3 col = vec3(0.0f);
    vec3 thr = vec3(1.0f);
    float alpha = 0.0f;
    float eps = F[H_EPS];
    int bounces = ug(HU_BOUNCES);
    int flags = ug(HU_FLAGS);
    int nl = ug(HU_NLIGHTS);
    int fl = ug(HU_FLIGHTS);
    bool hasEnv = ug(HU_ENVSW) > 0;
    float lastPdf = 0.0f;
    float lam = -1.0f;
    float cap = 1e9f;
    // Feuer auf diesem Strahl zählen: von der Kamera und nach glatter Spiegelung oder Brechung; nach diffuser
    // oder rauer Streuung kommt sein Licht über die direkte Abtastung (sampleVolumeLight)
    bool countVol = true;
    for (int depth = 0; depth <= bounces; ++depth) {
        SurfHit h = traceFirst(o, d);
        float vtr = 1.0f;
        if (ug(HU_NVOLS) > 0) {
            float tEnd = h.body >= 0 ? h.t : (d.z < 0.0f ? (F[H_GROUNDZ] - o.z) / d.z : RT_BIG);
            vec3 ve = marchVolumes(o, d, tEnd, seed, jitter, vtr);
            if (countVol)
                col += capLum(thr * ve, cap);
            thr *= vtr;
        }
        if (h.body < 0) {
            if (depth == 0) {
                float ag = 0.0f;
                if (ug(HU_GROUND) != 0 && d.z < 0.0f) {
                    float t = (F[H_GROUNDZ] - o.z) / d.z;
                    ag = groundOcclusion(o + d * t, seed, jitter) * F[H_SHADOWOP];
                }
                // Feuer und Rauch vor der Seite: Leuchten dazu, die Seite dahinter um den Durchlass schwächer
                alpha = 1.0f - vtr * (1.0f - ag);
                return vec4(col, alpha);
            }
            vec3 bg;
            if (d.z < 0.0f) {
                bg = pageRadiance(o, d, seed, jitter) + lightsHit(o, d, (F[H_GROUNDZ] - o.z) / d.z, lastPdf);
            } else {
                float w = 1.0f;
                if (lastPdf > 0.0f && hasEnv) {
                    float pe = envPdf(d);
                    w = lastPdf * lastPdf / (lastPdf * lastPdf + pe * pe);
                }
                bg = envRadiance(d) * w + lightsHit(o, d, RT_BIG, lastPdf);
            }
            col += capLum(thr * bg, cap);
            break;
        }
        if (depth == 0)
            alpha = 1.0f;
        else
            col += capLum(thr * lightsHit(o, d, h.t, lastPdf), cap);
        int b = h.body;
        int fb = bodyF(b);
        int ub = bodyU(b);
        int kind = ug(ub + BU_KIND);
        vec3 p = o + d * h.t;
        vec3 q = toBody(fb, p);
        vec3 nb;
        vec2 uv = vec2(0.0f);
        bool hasUv = false;
        if (kind == 3) {
            nb = meshNormal(ub, h.tri, h.bu, h.bv);
            uv = meshUv(ub, h.tri, h.bu, h.bv);
            hasUv = true;
        } else {
            nb = dirToBody(fb, partNormal(b, p));
        }
        vec3 n = dirToWorld(fb, nb);
        if (kind == 3 && dot(n, d) > 0.0f) {
            n = -n;
            nb = -nb;
        }
        vec3 ng = n;
        Surf sf = surfaceAt(fb, ub, q, nb, uv, hasUv, kind == 3 ? h.tri : -1);
        if (dot(sf.nb, nb) > 0.0f)
            n = dirToWorld(fb, sf.nb);
        vec3 V = -d;
        float nv = dot(n, V);
        if (nv < 0.02f)
            n = normalize(n + V * (0.02f - nv));
        float ndv = clamp(dot(n, V), 1e-4f, 1.0f);
        Mat m = makeMat(fb, sf, n, dirToWorld(fb, sf.tg), V, jitter);
        if (depth == 0) {
            // Hilfsbilder für den Entrauscher: Farbe der Fläche (Metall: Glanzfarbe, Glas: weiss) und Normale
            aovAlbedo = mix(mix(m.base, vec3(1.0f), m.trans), m.base, m.metal);
            aovNormal = n;
            // glattes Glas (Diamant): das Innere übersteht das Entrauschen schlecht, später kaum entrauschen
            aovSpec = m.trans > 0.5f && max(m.ax, m.ay) < 0.01f ? 1.0f : 0.0f;
        }
        bool receives = (ug(ub + BU_FLAGS) & 2) != 0 && (flags & 1) != 0;
        int group = (flags & 4) != 0 ? -1 : ug(ub + BU_GROUP);
        vec3 po = p + ng * (eps * 3.0f);
        col += capLum(thr * sf.albedo * (F[fb + B_GLOW] * 2.0f), cap);

        // Licht direkt: Lichtscheiben und Umgebung
        vec3 direct = vec3(0.0f);
        if (m.pc + m.ps + m.pd > 0.0f) {
            for (int i = 0; i < nl; ++i) {
                int l = fl + i * L_SIZE;
                float dist;
                float pl;
                vec3 le;
                vec3 L = sampleLight(l, po, seed, jitter, dist, pl, le);
                if (pl <= 0.0f || dot(L, ng) <= 0.0f || le.x + le.y + le.z <= 0.0f)
                    continue;
                float pdf;
                vec3 fc = bsdfEval(m, V, L, pdf);
                if (fc.x + fc.y + fc.z <= 0.0f)
                    continue;
                float s = 1.0f;
                if (receives && F[l + L_SHADOW] > 0.5f)
                    s = shadowRay(po, L, jitter ? 1e4f : F[l + L_SOFT], group, dist);
                float w = jitter ? pl * pl / (pl * pl + pdf * pdf) : 1.0f;
                direct += fc * le * (s * w / pl);
            }
            if (hasEnv && jitter) {
                float pe;
                vec3 L = sampleEnv(seed, pe);
                if (pe > 0.0f && L.z > 0.0f && dot(L, ng) > 0.0f) {
                    float pdf;
                    vec3 fc = bsdfEval(m, V, L, pdf);
                    if (fc.x + fc.y + fc.z > 0.0f) {
                        float s = receives ? shadowRay(po, L, 1e4f, group, RT_BIG) : 1.0f;
                        direct += fc * envRadiance(L) * (s * pe / (pe * pe + pdf * pdf));
                    }
                }
            } else if (hasEnv) {
                // Vorschau: Umgebung diffus; raue Spiegelung als verwischte Umgebung statt Spiegelbild
                float rb = smoothstep(0.05f, 0.4f, max(m.ax, m.ay));
                direct += (m.kd + specF(m, ndv) * rb) * irradiance(n) * (1.0f - m.fcv);
            }
            // Feuer als Lichtquelle (diffus und raue Spiegelung)
            for (int i = 0; i < ug(HU_NVOLS); ++i) {
                vec3 L;
                float dist;
                vec3 E = sampleVolumeLight(i, po, seed, jitter, L, dist);
                if (dot(L, ng) <= 0.0f || E.x + E.y + E.z <= 0.0f)
                    continue;
                vec3 fc = bsdfRough(m, V, L);
                if (fc.x + fc.y + fc.z <= 0.0f)
                    continue;
                float s = receives ? shadowRay(po, L, jitter ? 1e4f : 8.0f, group, dist) : 1.0f;
                direct += fc * E * s;
            }
        }
        col += capLum(thr * direct, cap);
        if (depth == bounces)
            break;

        // Fortsetzen: Spiegelung (Klarlack, Glanz, diffus), Durchscheinen oder Brechung
        float choice = jitter ? rnd(seed) : 0.0f;
        bool refr = jitter ? choice >= m.pc + m.ps + m.pd : m.pt > m.ps + m.pc;
        if (refr && jitter && choice < m.pc + m.ps + m.pd + m.pss) {
            // Durchscheinen: hinein, im Inneren streuen (freie Weglänge exponentiell), Austritt diffus
            float mfp = max(F[fb + B_SSSDIST], 0.01f);
            vec3 alb = sssAlbedo(clamp(m.base, 0.0f, 0.999f));
            thr *= m.wss / m.pss;
            vec3 dir = cosineSample(-ng, seed);
            vec3 pin = p - ng * (eps * 3.0f);
            vec3 pex = pin;
            vec3 ne = ng;
            bool exited = false;
            for (int k = 0; k < 64; ++k) {
                float ts = -log(max(rnd(seed), 1e-7f)) * mfp;
                float te;
                if (kind == 3) {
                    te = meshExit(b, pin, dir, ne);
                    if (te < 0.0f)
                        te = 0.0f;
                } else {
                    // weiter weg von der Oberfläche als der nächste Streupunkt: kein Austritt möglich, nicht suchen
                    float inside = -partDist(b, pin);
                    te = ts < inside ? RT_BIG : marchInsideMax(b, pin, dir, ts);
                }
                if (ts >= te) {
                    pex = pin + dir * te;
                    if (kind != 3)
                        ne = partNormal(b, pex);
                    exited = true;
                    break;
                }
                pin = pin + dir * ts;
                thr *= alb;
                dir = uniformSphere(seed);
                if (k >= 8) {
                    float qq = clamp(max(thr.x, max(thr.y, thr.z)), 0.05f, 0.98f);
                    if (rnd(seed) > qq)
                        break;
                    thr = thr / qq;
                }
            }
            if (!exited)
                break;
            vec3 pout = pex + ne * (eps * 3.0f);
            cap = min(cap, 4.0f);
            col += capLum(thr * lambertDirect(pout, ne, seed, receives, group), cap);
            o = pout;
            d = cosineSample(ne, seed);
            lastPdf = max(dot(d, ne), 1e-4f) / RT_PI;
            countVol = false;
        } else if (!refr) {
            vec3 L;
            if (jitter) {
                vec3 v = toLocal(m, V);
                float r = rnd(seed) * (m.pc + m.ps + m.pd);
                vec3 l;
                if (r < m.pc) {
                    vec3 hh = sampleVndf(v, 0.002f, 0.002f, rnd(seed), rnd(seed));
                    l = hh * (2.0f * dot(v, hh)) - v;
                    countVol = true;
                } else if (r < m.pc + m.ps) {
                    vec3 hh = sampleVndf(v, m.ax, m.ay, rnd(seed), rnd(seed));
                    l = hh * (2.0f * dot(v, hh)) - v;
                    countVol = max(m.ax, m.ay) < RT_ROUGH_SPLIT;
                } else {
                    l = cosineSample(vec3(0.0f, 0.0f, 1.0f), seed);
                    cap = min(cap, 2.0f);
                    countVol = false;
                }
                if (l.z <= 0.0f)
                    break;
                L = fromLocal(m, l);
                if (dot(L, ng) <= 0.0f)
                    break;
                float pdf;
                vec3 fc = bsdfEval(m, V, L, pdf);
                if (pdf <= 0.0f)
                    break;
                thr *= fc / pdf;
                lastPdf = pdf;
                // nach rauer Spiegelung oder der zweiten Spiegelung keine hellen Einzelkörner (Lichtscheiben über
                // mehrere Ecken)
                if (max(m.ax, m.ay) > 0.25f)
                    cap = min(cap, 4.0f);
                else if (depth >= 1)
                    cap = min(cap, 3.0f);
                else
                    cap = min(cap, 12.0f);
            } else {
                L = reflect(d, n);
                if (dot(L, ng) <= 0.0f)
                    L = reflect(d, ng);
                vec3 w = vec3(m.fcv) + specF(m, ndv) * ((1.0f - m.fcv) * (1.0f - smoothstep(0.05f, 0.4f, max(m.ax, m.ay))));
                if (max(w.x, max(w.y, w.z)) < 0.01f)
                    break;
                thr *= w;
                lastPdf = 0.0f;
                countVol = true;
            }
            o = po;
            d = L;
        } else {
            float ior = m.ior;
            float disp = F[fb + B_DISP];
            if (disp > 0.0f && jitter) {
                if (lam < 0.0f) {
                    lam = rnd(seed);
                    thr *= spectrum(lam);
                }
                ior = max(1.0001f, ior + disp * (0.5f - lam));
            }
            vec3 v = toLocal(m, V);
            vec3 hh = jitter ? sampleVndf(v, m.ax, m.ay, rnd(seed), rnd(seed)) : vec3(0.0f, 0.0f, 1.0f);
            vec3 H = fromLocal(m, hh);
            float vh = dot(V, H);
            if (vh <= 0.0f)
                break;
            float fr = fresnelDielectric(vh, ior);
            vec3 td = refract(d, H, 1.0f / ior);
            if (dot(td, td) < 1e-8f || dot(td, ng) >= 0.0f)
                break;
            if (!jitter) {
                // Vorschau: was die Oberfläche spiegelt, ohne Verdeckung dazu
                vec3 rd = reflect(d, n);
                vec3 refl = rd.z < 0.0f ? pageColor(p, rd) : envRadiance(rd);
                col += capLum(thr * (vec3(m.fcv) + specF(m, ndv) * (1.0f - m.fcv)) * refl, cap);
            }
            float lv = ggxLambda(v, m.ax, m.ay);
            float gw = (1.0f + lv) / (1.0f + lv + ggxLambda(toLocal(m, td), m.ax, m.ay));
            thr *= (1.0f - m.fcv) * (1.0f - m.metal) * m.trans * (1.0f - fr) * gw / (jitter ? m.pt : 1.0f);
            // Weg durch den Körper: an jeder Grenzfläche Spiegelung oder Austritt nach Fresnel
            vec3 pin = p - ng * (eps * 3.0f);
            vec3 dir = td;
            vec3 pex = pin;
            vec3 ne = ng;
            float travelled = 0.0f;
            bool escaped = false;
            bool rough = jitter && max(m.ax, m.ay) > 0.0015f;
            for (int k = 0; k < 24; ++k) {
                float te;
                if (kind == 3) {
                    te = meshExit(b, pin, dir, ne);
                    if (te < 0.0f)
                        te = 0.0f;
                } else {
                    te = marchInside(b, pin, dir);
                }
                pex = pin + dir * te;
                travelled += te;
                if (kind != 3)
                    ne = partNormal(b, pex);
                vec3 hw = -ne;
                if (rough) {
                    vec3 t1;
                    vec3 t2;
                    basis(-ne, t1, t2);
                    vec3 vl = vec3(dot(-dir, t1), dot(-dir, t2), dot(-dir, -ne));
                    if (vl.z > 0.0f) {
                        vec3 hl = sampleVndf(vl, m.ax, m.ay, rnd(seed), rnd(seed));
                        hw = t1 * hl.x + t2 * hl.y - ne * hl.z;
                    }
                }
                float c = dot(-dir, hw);
                if (c <= 0.0f) {
                    hw = -ne;
                    c = max(dot(-dir, hw), 1e-4f);
                }
                float fe = fresnelDielectric(c, 1.0f / ior);
                bool mirror = jitter ? rnd(seed) < fe : fe > 0.5f;
                vec3 ex = refract(dir, hw, ior);
                if (mirror || dot(ex, ex) < 1e-8f) {
                    dir = reflect(dir, hw);
                    pin = pex - ne * (eps * 3.0f);
                    continue;
                }
                dir = ex;
                escaped = true;
                break;
            }
            if (!escaped)
                break;
            thr *= pow(max(m.base, vec3(1e-3f)), vec3(travelled / max(F[fb + B_ABSORB], 0.1f)));
            o = pex + ne * (eps * 3.0f);
            d = dir;
            lastPdf = 0.0f;
            countVol = true;
        }
        // Russisches Roulette: schwache Pfade zufällig beenden, die übrigen verstärken
        if (depth >= 3 && jitter) {
            float qq = clamp(max(thr.x, max(thr.y, thr.z)), 0.05f, 0.95f);
            if (rnd(seed) > qq)
                break;
            thr = thr / qq;
        }
    }
    return vec4(col, alpha);
}

// Kamerastrahl durch Bildpunkt (px, py) mit Versatz (jx, jy) im Bildpunkt
RT_FN vec4 renderPixelSample(int px, int py, int sIdx, RT_OUT(vec3) aovAlbedo, RT_OUT(vec3) aovNormal, RT_OUT(float) aovSpec)
{
    uint seed = pcgHash(uint(px) * 1973u + uint(py) * 9277u + uint(sIdx) * 26699u + 1u);
    bool jitter = P.spp > 1;
    float jx = 0.5f;
    float jy = 0.5f;
    if (jitter) {
        // geschichtet: n × n Felder je Bildpunkt, darin zufällig
        int n = max(1, int(sqrt(float(P.spp))));
        int cell = sIdx % (n * n);
        jx = (float(cell % n) + rnd(seed)) / float(n);
        jy = (float(cell / n) + rnd(seed)) / float(n);
    }
    float sx = F[H_AREA] + (float(px) + jx) * F[H_AREA + 2];
    float sy = F[H_AREA + 1] + (float(py) + jy) * F[H_AREA + 3];
    vec3 tgt = fvec(H_TARGET);
    vec3 right = fvec(H_RIGHT);
    vec3 down = fvec(H_DOWN);
    vec3 back = fvec(H_BACK);
    vec3 x = tgt + right * (sx - tgt.x) + down * (sy - tgt.y);
    vec3 o;
    vec3 d;
    if ((ug(HU_FLAGS) & 8) != 0) {
        o = x + back * F[H_DIST];
        d = -back;
    } else {
        o = fvec(H_CAMPOS);
        d = normalize(x - o);
        float ap = F[H_APERTURE];
        if (ap > 0.0f && jitter) {
            float ft = F[H_FOCUS] / max(dot(d, -back), 1e-3f);
            vec3 fp = o + d * ft;
            float r = sqrt(rnd(seed)) * ap * 0.5f;
            float phi = rnd(seed) * 2.0f * RT_PI;
            o = o + right * (cos(phi) * r) + down * (sin(phi) * r);
            d = normalize(fp - o);
        }
    }
    return tracePath(o, d, seed, jitter, aovAlbedo, aovNormal, aovSpec);
}

// Summe der Abtastwerte; aux1 = Flächenfarbe, aux2 = Normale (Summen, für den Entrauscher)
RT_FN vec4 renderPixel(int px, int py, RT_OUT(vec4) aux1, RT_OUT(vec4) aux2)
{
    vec4 sum = vec4(0.0f);
    aux1 = vec4(0.0f);
    aux2 = vec4(0.0f);
    for (int s = 0; s < P.sampleCount; ++s) {
        vec3 a;
        vec3 nn;
        float sp;
        sum += renderPixelSample(px, py, P.sampleStart + s, a, nn, sp);
        aux1 += vec4(a, 0.0f);
        aux2 += vec4(nn, sp);
    }
    return sum;
}
