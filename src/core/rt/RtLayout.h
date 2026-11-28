// Speicherlayout der Raytracer-Daten. Gemeinsam für den Wirt (C++), die CPU-Fassung des Kerns,
// den Compute-Shader (GLSL, über Qt RHI: Vulkan, OpenGL, Direct3D, Metal) und CUDA. Nur
// Präprozessor-Konstanten, damit GLSL dieselbe Datei lesen kann.
//
// Puffer:
//   F  float  Kopf, Lichter, Körper (klein, ändert sich beim Drehen)
//   U  uint   Kopf, Körper (klein)
//   G  float  grosse Daten: 2D-Distanzfelder, Dreiecke, BVH-Grenzen
//   T  uint   grosse Daten: Texturen (RGBA8), BVH-Kinder
//   BD uint   Hintergrund (was auf der Seite unter dem Objekt liegt), RGBA8
//   ACC vec4  je Bildpunkt einer Kachel drei Werte (RT_ACC_STRIDE): Summe der Abtastwerte (vormultipliziert,
//             linear), Summe der Flächenfarben, Summe der Normalen (Hilfsbilder für den Entrauscher)

#ifndef VEK_RT_LAYOUT_H
#define VEK_RT_LAYOUT_H

// --- Kopf in F -------------------------------------------------------------------
#define H_CAMPOS 0      // 3 Kameraposition
#define H_RIGHT 3       // 3 Bildrichtung rechts
#define H_DOWN 6        // 3 Bildrichtung unten
#define H_BACK 9        // 3 vom Ziel zur Kamera
#define H_TARGET 12     // 3 Zielpunkt (Bildebene mit Massstab 1)
#define H_DIST 15       // Kameraabstand mm
#define H_APERTURE 16   // Blendendurchmesser mm (0 = keine Tiefenschärfe)
#define H_FOCUS 17      // Abstand der Schärfeebene von der Kamera mm
#define H_AREA 18       // 4: x, y der Bildecke (Szene mm), mm je Bildpunkt x, y
#define H_GROUNDZ 22    // Höhe der Seite (Schattenfänger)
#define H_SHADOWOP 23   // Deckkraft des Schattens auf der Seite 0..1
#define H_AMBIENT 24    // Umgebungslicht 0..1
#define H_SKY 25        // 3 Himmel (linear)
#define H_HORIZON 28    // 3 Horizont (linear)
#define H_PAGE 31       // 3 Seitenfarbe ausserhalb des Hintergrunds (linear)
#define H_SMIN 34       // 3 Szenengrenzen (Welt)
#define H_SMAX 37       // 3
#define H_EPS 40        // Trefferschwelle mm
#define H_BDRECT 41     // 4 Hintergrund: x, y, Breite, Höhe (Szene mm)
#define H_AOSCALE 45    // Schrittweite der Umgebungsverdeckung mm
#define H_ENVROT 46     // Drehung der HDRI-Umgebung (rad)
#define H_ENVINT 47     // Stärke der HDRI-Umgebung
#define H_SIZE 64

// --- Kopf in U -------------------------------------------------------------------
#define HU_NLIGHTS 0
#define HU_FLIGHTS 1    // Beginn der Lichter in F
#define HU_NBODIES 2
#define HU_FBODIES 3    // Beginn der Körper in F
#define HU_UBODIES 4    // Beginn der Körper in U
#define HU_GROUND 5     // 1 = Schatten auf der Seite
#define HU_BDW 6        // Hintergrund Breite (0 = keiner)
#define HU_BDH 7
#define HU_BOUNCES 8    // Spiegelungen/Brechungen hintereinander
#define HU_MARCH 9      // Schritte je Strahl
#define HU_FLAGS 10     // Bit 0 Schatten, 1 Umgebungsverdeckung, 2 Körper beschatten sich gegenseitig, 3 Parallelprojektion
#define HU_SHSTEPS 11   // Schritte je Schattenstrahl
#define HU_ENVOFF 12    // HDRI-Umgebung in T (RGBE, Länge/Breite-Abbildung)
#define HU_ENVW 13      // 0 = keine HDRI-Umgebung (Studioverlauf)
#define HU_ENVH 14
#define HU_IRROFF 15    // diffuse Einstrahlung der Umgebung in G (IRR_W × IRR_H × 3)
#define HU_ENVCDF 16    // Wahl einer Umgebungsrichtung nach Helligkeit in G: Zeilen-Verteilung (SH + 1), dann je Zeile (SW + 1)
#define HU_ENVSW 17
#define HU_ENVSH 18
#define HU_NVOLS 19     // Feuer und Rauch: Anzahl Volumen
#define HU_FVOLS 20     // Beginn der Volumen in F (V_SIZE je Volumen)
#define HU_UVOLS 21     // Beginn der Volumen in U (VU_SIZE je Volumen)
#define HU_SIZE 24

// --- Licht in F --------------------------------------------------------------------
#define L_DIR 0         // 3 Richtung zum Licht
#define L_COLOR 3       // 3 Bestrahlungsstärke: Farbe × Stärke × pi (linear)
#define L_SHADOW 6      // 1 = wirft Schatten
#define L_SOFT 7        // Weichheit k (klein = weich)
#define L_CONE 8        // Winkelradius rad (Flächenlicht, Scheibe)
#define L_COSMAX 9      // cos(L_CONE)
#define L_INVOMEGA 10   // 1 / Raumwinkel der Scheibe (Leuchtdichte = Farbe × L_INVOMEGA)
#define L_TYPE 11       // 0 Sonne (Scheibe am Himmel), 1 Kugel, 2 Röhre, 3 Fläche; ab 1 ist L_COLOR die Leuchtdichte
#define L_POS 12        // 3 Mitte (Welt)
#define L_RADIUS 15     // Kugel- und Röhrenradius
#define L_AXIS 16       // 3 Röhre: halbe Länge; Fläche: halbe Breite
#define L_AXIS2 19      // 3 Fläche: halbe Höhe; leuchtet zur Seite von cross(L_AXIS, L_AXIS2)
#define L_SPOT 22       // 3 Kugel als Scheinwerfer: Strahlrichtung, (0, 0, 0) = rundum
#define L_SPOTOUT 25    // cos des halben Öffnungswinkels
#define L_SPOTIN 26     // cos, ab dem die volle Stärke gilt
#define L_SIZE 28

// --- Körper (Teil) in F ----------------------------------------------------------
#define B_INV 0         // 9 Drehung Welt -> Körper (Zeilen)
#define B_T 9           // 3 Verschiebung Welt -> Körper
#define B_MIN 12        // 3 Grenzen (Welt)
#define B_MAX 15        // 3
#define B_COLOR 18      // 3 Grundfarbe (linear)
#define B_SIDE 21       // 3 Farbe der Seiten (linear)
#define B_GLOSS 24      // Glanz 0..1
#define B_ROUGH 25      // Rauheit 0..1
#define B_METAL 26      // Metall 0..1
#define B_REFL 27       // Spiegelung 0..1
#define B_TRANS 28      // Durchsichtigkeit 0..1
#define B_IOR 29        // Brechzahl
#define B_GLOW 30       // Leuchten 0..1
#define B_TEXRECT 31    // 4 Bildtextur: x, y, Breite, Höhe (Körperkoordinaten mm)
#define B_TEXSCALE 35   // mm je Wiederholung
#define B_TEXCOLOR2 36  // 3 zweite Farbe der Mustertexturen (linear)
#define B_BUMP 39       // Relief 0..1
#define B_GRID 40       // 4 Distanzfeld: x0, y0, Zellweite, Rand
#define B_WF 44         // Vorderseite (Körper z)
#define B_WB 45         // Rückseite
#define B_PMIN 46       // kleinstes u des Profils
#define B_ABSORB 47     // Bezugslänge der Glastönung mm
#define B_NEPS 48       // Schrittweite für Normalen mm
#define B_PRIM 49       // 8 Masse der Grundkörper
#define B_PROF 57       // bis 4 Stücke des Querschnitts zu je 6: Art (0 Strecke, 1 Viertelellipse), 4 Werte
#define B_PU0 81        // u am Rand der Vorderfläche
#define B_PUN 82        // u am Rand der Rückfläche
#define B_NSTR 83       // Stärke der Normalenkarte
#define B_TEXCOLOR3 84  // 3 dritte Farbe der Mustertexturen (linear)
#define B_ANISO 87      // gerichteter Glanz 0..1 (Rillen entlang x des Körpers)
#define B_DISP 88       // Farbzerstreuung: Brechzahl blau minus rot
#define B_SLAB 89       // 2 Scheibe eines geschnittenen Körpers: y von, bis (Körper); gleich = ungeschnitten
#define B_TRANSL 91     // Durchscheinen 0..1 (Anteil der diffusen Farbe, der im Inneren gestreut wird)
#define B_SSSDIST 92    // mittlere freie Weglänge im Inneren mm
#define B_CSGK 93       // weicher Übergang beim Verknüpfen mm (0 = hart)
#define B_CMIN 96       // 3 Grenzen der ganzen Verknüpfung (Welt, nur am Kopf)
#define B_CMAX 99       // 3
#define B_SIZE 104
#define B_MAXPIECES 4
#define PIECE_SIZE 6

// --- Körper (Teil) in U ----------------------------------------------------------
#define BU_KIND 0       // 0 Profil (Extrusion/Aufblasen), 1 Rotation, 2 Grundkörper, 3 Netz
#define BU_PRIM 1       // Grundkörper: 0 Kugel, 1 Quader, 2 Zylinder, 3 Kegel, 4 Torus, 5 Kapsel
#define BU_GRIDOFF 2    // Distanzfeld in G
#define BU_GRIDW 3
#define BU_GRIDH 4
#define BU_NPROF 5
#define BU_TEXKIND 6    // 0 keine, 1 Bild, ab 2 gerechnete Muster (d3::Texture::Kind)
#define BU_TEXMAP 7     // 0 eben, 1 Würfel, 2 Zylinder, 3 Kugel, 4 UV (Netz)
#define BU_TEXOFF 8     // Bild in T
#define BU_TEXW 9
#define BU_TEXH 10
#define BU_FLAGS 11     // Bit 0 wirft Schatten, 1 empfängt Schatten, 2 eigene Seitenfarbe
#define BU_FNODES 12    // BVH-Grenzen in G (6 je Knoten)
#define BU_UNODES 13    // BVH-Kinder in T (2 je Knoten)
#define BU_FTRIS 14     // Dreiecke in G (24 je Dreieck)
#define BU_NTRIS 15
#define BU_GROUP 16     // Körper, zu dem der Teil gehört
#define BU_NOFF 17      // Normalenkarte in T (0 Breite = keine)
#define BU_NW 18
#define BU_NH 19
#define BU_ROFF 20      // Rauheitskarte
#define BU_RW 21
#define BU_RH 22
#define BU_MOFF 23      // Metallkarte
#define BU_MW 24
#define BU_MH 25
#define BU_CSG 26        // Verknüpfung: Bits 0-1 Art (0/1 vereinigen, 2 ausschneiden, 3 Schnittmenge),
                        // 2-4 Klammern auf, 5-7 Klammern zu, 8 sichtbar; am Kopf: 9 weicher Übergang
                        // dabei (dann nichts über Boxen abkürzen), ab 10 Anzahl Teile
#define BU_CSGHEAD 27   // erster Teil der Verknüpfung (eigenständig: der Teil selbst)
#define BU_SIZE 28

// --- Volumen (Feuer, Rauch) in F: Gitter achsparallel in der Welt -------------------
#define V_MIN 0         // 3 Ecke (Welt)
#define V_MAX 3         // 3 gegenüberliegende Ecke
#define V_CELL 6        // Zellweite mm
#define V_DIM 7         // 3 Zellen in x, y, z
#define V_ALB 10        // Rauch: Anteil gestreut
#define V_INT 11        // 3 Lichtstärke (Summe Leuchten × Zellvolumen), für die Vorschau
#define V_CEN 14        // 3 Mitte des Leuchtens (Welt), für die Vorschau
#define V_LIGHT 17      // Licht, das die Flamme abgibt, im Verhältnis zu ihrem sichtbaren Leuchten (eine echte Flamme ist
                        // viel heller, als die Tonwertkurve zeigen kann: auf Fotos überbelichtet)
#define V_SIZE 20
// --- Volumen in U --------------------------------------------------------------------
#define VU_VOX 0        // Zellen in G: je 4 Werte Leuchten r, g, b (Leuchtdichte je mm), Auslöschung je mm
#define VU_CDF 1        // Verteilung nach Helligkeit in G (Zellen + 1 Werte, 0 .. 1)
#define VU_N 2          // Anzahl Zellen
#define VU_SIZE 4

#define TRI_SIZE 24
#define IRR_W 32        // Auflösung der diffusen Einstrahlung
#define IRR_H 16     // 3 Ecken, 3 Normalen, 3 UV

#define RT_ACC_STRIDE 3
#define RT_PI 3.14159265358979f
#define RT_BIG 1e30f

#endif
