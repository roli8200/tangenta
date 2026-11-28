// Parameter je Aufruf des Raytracer-Kerns (Kachel und Abtastwerte). Gleiche Reihenfolge wie
// der Uniform-Block im Compute-Shader (tools/build-rt-kernels.py).
#ifndef VEK_RT_PARAMS_H
#define VEK_RT_PARAMS_H
struct RtParams {
    int tileX;
    int tileY;
    int tileW;
    int tileH;
    int sampleStart;
    int sampleCount;
    int accumulate;
    int spp;
};
#endif
