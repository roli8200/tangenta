#!/usr/bin/env python
"""Raytracer-Kern (src/core/rt/RtKernel.inc) für die GPU übersetzen.

Erzeugt
  resources/rt/raytrace.qsb   Compute-Shader für Qt RHI (SPIR-V/Vulkan, GLSL 430, HLSL 5.0, MSL)
  resources/rt/raytrace.ptx   CUDA-PTX (compute_52, läuft ab Maxwell)
  resources/rt/kernel.sha256  Prüfsumme der Quellen (tst_core prüft, dass die Dateien aktuell sind)

Braucht qsb (Qt ShaderTools, z. B. per aqt: -m qtshadertools) und NVRTC
(pip install nvidia-cuda-nvrtc-cu12). Der TANGENTA-Bau selbst braucht beides nicht.

Aufruf: python tools/build-rt-kernels.py [--qsb PFAD] [--nvrtc PFAD]
"""

import argparse
import ctypes
import glob
import hashlib
import os
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RT = os.path.join(ROOT, "src", "core", "rt")
OUT = os.path.join(ROOT, "resources", "rt")
SOURCES = ["RtMath.h", "RtLayout.h", "RtParams.h", "RtKernel.inc"]


def read(name):
    with open(os.path.join(RT, name), encoding="utf-8") as f:
        return f.read()


def ascii_only(text):
    return "".join(c if ord(c) < 128 else "?" for c in text)


def source_hash():
    h = hashlib.sha256()
    for name in SOURCES:
        with open(os.path.join(RT, name), "rb") as f:
            h.update(f.read().replace(b"\r\n", b"\n"))
    return h.hexdigest()


GLSL_HEAD = """#version 450
layout(local_size_x = 8, local_size_y = 8, local_size_z = 1) in;
layout(std140, binding = 0) uniform Params {
    int tileX; int tileY; int tileW; int tileH; int sampleStart; int sampleCount; int accumulate; int spp;
} P;
layout(std430, binding = 1) readonly buffer FBuf { float F[]; };
layout(std430, binding = 2) readonly buffer UBuf { uint U[]; };
layout(std430, binding = 3) readonly buffer GBuf { float G[]; };
layout(std430, binding = 4) readonly buffer TBuf { uint T[]; };
layout(std430, binding = 5) readonly buffer BBuf { uint BD[]; };
layout(std430, binding = 6) buffer ABuf { vec4 ACC[]; };
#define RT_FN
#define RT_OUT(X) out X
#define RT_INOUT(X) inout X
"""

GLSL_MAIN = """
void main()
{
    int lx = int(gl_GlobalInvocationID.x);
    int ly = int(gl_GlobalInvocationID.y);
    if (lx >= P.tileW || ly >= P.tileH)
        return;
    vec4 a1;
    vec4 a2;
    vec4 s = renderPixel(P.tileX + lx, P.tileY + ly, a1, a2);
    int idx = (ly * P.tileW + lx) * 3;
    if (P.accumulate != 0) {
        ACC[idx] = ACC[idx] + s;
        ACC[idx + 1] = ACC[idx + 1] + a1;
        ACC[idx + 2] = ACC[idx + 2] + a2;
    } else {
        ACC[idx] = s;
        ACC[idx + 1] = a1;
        ACC[idx + 2] = a2;
    }
}
"""

CUDA_TAIL = """
extern "C" __global__ void rtTile(const float* F, const unsigned* U, const float* G, const unsigned* T, const unsigned* BD,
                                  RtParams P, rtk::vec4* ACC)
{
    int lx = int(blockIdx.x * blockDim.x + threadIdx.x);
    int ly = int(blockIdx.y * blockDim.y + threadIdx.y);
    if (lx >= P.tileW || ly >= P.tileH)
        return;
    rtk::CudaKernel k;
    k.F = F;
    k.U = U;
    k.G = G;
    k.T = T;
    k.BD = BD;
    k.P = P;
    rtk::vec4 a1;
    rtk::vec4 a2;
    rtk::vec4 s = k.renderPixel(P.tileX + lx, P.tileY + ly, a1, a2);
    int idx = (ly * P.tileW + lx) * 3;
    if (P.accumulate != 0) {
        ACC[idx] = ACC[idx] + s;
        ACC[idx + 1] = ACC[idx + 1] + a1;
        ACC[idx + 2] = ACC[idx + 2] + a2;
    } else {
        ACC[idx] = s;
        ACC[idx + 1] = a1;
        ACC[idx + 2] = a2;
    }
}
"""


def glsl_source():
    return ascii_only(GLSL_HEAD + read("RtLayout.h") + "\n" + read("RtKernel.inc") + GLSL_MAIN)


def cuda_source():
    body = (
        read("RtMath.h") + "\n" + read("RtLayout.h") + "\n" + read("RtParams.h") + "\n"
        "namespace rtk {\nstruct CudaKernel {\n"
        "    const float* F; const uint* U; const float* G; const uint* T; const uint* BD; RtParams P;\n"
        "#define RT_FN __device__ inline\n#define RT_OUT(X) X&\n#define RT_INOUT(X) X&\n"
        + read("RtKernel.inc") + "\n};\n}\n" + CUDA_TAIL
    )
    return ascii_only(body)


def find_qsb(given):
    if given:
        return given
    home = os.path.expanduser("~")
    for pattern in [os.path.join(home, "Qt", "*", "*", "bin", "qsb.exe"), os.path.join(home, "Qt", "*", "*", "bin", "qsb")]:
        hits = sorted(glob.glob(pattern))
        if hits:
            return hits[-1]
    return "qsb"


def build_qsb(qsb):
    with tempfile.TemporaryDirectory() as tmp:
        comp = os.path.join(tmp, "raytrace.comp")
        with open(comp, "w", encoding="ascii", newline="\n") as f:
            f.write(glsl_source())
        out = os.path.join(OUT, "raytrace.qsb")
        cmd = [qsb, "--glsl", "430", "--hlsl", "50", "--msl", "12", "-o", out, comp]
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode != 0:
            sys.stderr.write(r.stdout + r.stderr)
            # Quelle zum Nachsehen aufheben
            keep = os.path.join(OUT, "raytrace.comp.failed")
            with open(keep, "w", encoding="ascii", newline="\n") as f:
                f.write(glsl_source())
            raise SystemExit("qsb fehlgeschlagen (Quelle in %s)" % keep)
        print("qsb:", out, os.path.getsize(out), "Bytes")


def d3d_compile(hlsl, target="cs_5_0"):
    """HLSL -> DXBC mit d3dcompiler_47.dll (Windows); dauert für den grossen Kern rund 1-2 Minuten,
    die TANGENTA sonst beim ersten Bild über Direct3D selbst bräuchte."""
    lib = ctypes.WinDLL("d3dcompiler_47.dll")
    code = ctypes.c_void_p()
    errors = ctypes.c_void_p()
    src = hlsl.encode("utf-8")
    # Verzweigungen nicht ausflachen (D3DCOMPILE_PREFER_FLOW_CONTROL), sonst rechnet die GPU jeden Zweig
    hr = lib.D3DCompile(src, ctypes.c_size_t(len(src)), b"raytrace.hlsl", None, None, b"main", target.encode(), 1 << 10, 0,
                        ctypes.byref(code), ctypes.byref(errors))

    def blob(ptr):
        if not ptr.value:
            return b""
        vtbl = ctypes.cast(ctypes.cast(ptr, ctypes.POINTER(ctypes.c_void_p))[0], ctypes.POINTER(ctypes.c_void_p))
        get_ptr = ctypes.WINFUNCTYPE(ctypes.c_void_p, ctypes.c_void_p)(vtbl[3])
        get_size = ctypes.WINFUNCTYPE(ctypes.c_size_t, ctypes.c_void_p)(vtbl[4])
        release = ctypes.WINFUNCTYPE(ctypes.c_ulong, ctypes.c_void_p)(vtbl[2])
        data = ctypes.string_at(get_ptr(ptr), get_size(ptr))
        release(ptr)
        return data

    out, err = blob(code), blob(errors)
    if hr != 0:
        raise SystemExit("D3DCompile fehlgeschlagen: " + err.decode("utf-8", "replace"))
    return out


def add_dxbc(qsb):
    """HLSL im Shaderpaket durch vorübersetzten DXBC ersetzen (Direct3D 11/12 startet dann sofort)."""
    pack = os.path.join(OUT, "raytrace.qsb")
    with tempfile.TemporaryDirectory() as tmp:
        hlsl_file = os.path.join(tmp, "raytrace.hlsl")
        r = subprocess.run([qsb, "-x", "hlsl,50", "-o", hlsl_file, pack], capture_output=True, text=True)
        if r.returncode != 0:
            raise SystemExit("qsb -x: " + r.stdout + r.stderr)
        with open(hlsl_file, encoding="utf-8") as f:
            hlsl = f.read()
        dxbc = d3d_compile(hlsl)
        dxbc_file = os.path.join(tmp, "raytrace.dxbc")
        with open(dxbc_file, "wb") as f:
            f.write(dxbc)
        r = subprocess.run([qsb, "-r", "dxbc,50," + dxbc_file, "-o", pack, pack], capture_output=True, text=True)
        if r.returncode != 0:
            raise SystemExit("qsb -r: " + r.stdout + r.stderr)
        print("dxbc:", len(dxbc), "Bytes eingesetzt")


def find_nvrtc(given):
    if given:
        return given
    try:
        import nvidia.cuda_nvrtc as m
        base = os.path.join(os.path.dirname(m.__file__), "bin" if os.name == "nt" else "lib")
        hits = sorted(glob.glob(os.path.join(base, "nvrtc64_*.dll" if os.name == "nt" else "libnvrtc.so*")))
        hits = [h for h in hits if "builtins" not in h]
        if hits:
            if os.name == "nt":
                os.add_dll_directory(base)
                os.environ["PATH"] = base + os.pathsep + os.environ.get("PATH", "")
            return hits[-1]
    except ImportError:
        pass
    raise SystemExit("NVRTC nicht gefunden (pip install nvidia-cuda-nvrtc-cu12)")


def build_ptx(nvrtc_path):
    lib = ctypes.CDLL(nvrtc_path)
    prog = ctypes.c_void_p()
    src = cuda_source().encode("ascii")
    r = lib.nvrtcCreateProgram(ctypes.byref(prog), src, b"raytrace.cu", 0, None, None)
    if r != 0:
        raise SystemExit("nvrtcCreateProgram: %d" % r)
    # schnelle Mathematik wie die Shader-Compiler (Abweichung zur CPU bleibt unter 1/255)
    opts = [b"--gpu-architecture=compute_52", b"--std=c++17", b"-DNDEBUG", b"--use_fast_math"]
    arr = (ctypes.c_char_p * len(opts))(*opts)
    r = lib.nvrtcCompileProgram(prog, len(opts), arr)
    size = ctypes.c_size_t()
    lib.nvrtcGetProgramLogSize(prog, ctypes.byref(size))
    log = ctypes.create_string_buffer(size.value)
    lib.nvrtcGetProgramLog(prog, log)
    if r != 0:
        sys.stderr.write(log.value.decode("utf-8", "replace"))
        keep = os.path.join(OUT, "raytrace.cu.failed")
        with open(keep, "w", encoding="ascii", newline="\n") as f:
            f.write(cuda_source())
        raise SystemExit("NVRTC fehlgeschlagen (Quelle in %s)" % keep)
    lib.nvrtcGetPTXSize(prog, ctypes.byref(size))
    ptx = ctypes.create_string_buffer(size.value)
    lib.nvrtcGetPTX(prog, ptx)
    out = os.path.join(OUT, "raytrace.ptx")
    with open(out, "wb") as f:
        f.write(ptx.value)
    print("ptx:", out, os.path.getsize(out), "Bytes")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--qsb")
    ap.add_argument("--nvrtc")
    ap.add_argument("--only", choices=["qsb", "ptx"])
    ap.add_argument("--print", choices=["glsl", "cuda"], help="nur die erzeugte Quelle ausgeben")
    a = ap.parse_args()
    if a.print:
        sys.stdout.write(glsl_source() if a.print == "glsl" else cuda_source())
        return
    os.makedirs(OUT, exist_ok=True)
    if a.only in (None, "qsb"):
        qsb = find_qsb(a.qsb)
        build_qsb(qsb)
        if os.name == "nt":
            add_dxbc(qsb)
    if a.only in (None, "ptx"):
        build_ptx(find_nvrtc(a.nvrtc))
    with open(os.path.join(OUT, "kernel.sha256"), "w", encoding="ascii", newline="\n") as f:
        f.write(source_hash() + "\n")


if __name__ == "__main__":
    main()
