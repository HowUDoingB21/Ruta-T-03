// aero_table.h - Generado por AeroSim Analyzer
// Metodo: spline_cl  Sref=0.0191 m2
// AOA [0.00, 40.94] deg  CL [0.00047, 1.05290]  N=32
#pragma once
#include <Arduino.h>

#define AERO_SREF    0.019100f
#define AERO_TABLE_N 32
#define AERO_CL_MIN  0.00047289f
#define AERO_CL_MAX  1.05289792f

static const float AERO_AOA_TABLE[AERO_TABLE_N] = {
    0.000000f, 1.112787f, 2.150748f, 3.138238f,
    4.091496f, 5.022402f, 5.940441f, 6.853886f,
    7.770624f, 8.698823f, 9.637221f, 10.539691f,
    11.365720f, 12.127067f, 12.895387f, 13.705438f,
    14.548121f, 15.406644f, 16.260898f, 17.091693f,
    17.887713f, 18.718173f, 19.784647f, 21.127835f,
    22.349839f, 23.288011f, 24.164421f, 25.221449f,
    27.261385f, 33.823931f, 36.813687f, 40.941884f
};

// Invierte CL -> AOA [deg] por interpolacion lineal
static inline float aero_cl_to_aoa(float cl) {
    if (cl <= AERO_CL_MIN) return AERO_AOA_TABLE[0];
    if (cl >= AERO_CL_MAX) return AERO_AOA_TABLE[AERO_TABLE_N-1];
    float t = (cl - AERO_CL_MIN) / (AERO_CL_MAX - AERO_CL_MIN)
              * (float)(AERO_TABLE_N - 1);
    int i   = (int)t;
    float f = t - (float)i;
    if (i >= AERO_TABLE_N-1) return AERO_AOA_TABLE[AERO_TABLE_N-1];
    return AERO_AOA_TABLE[i]*(1.0f-f) + AERO_AOA_TABLE[i+1]*f;
}

// Calcula AOA [deg] para producir force_N con presion dinamica q_Pa
static inline float aero_aoa_for_force(float force_N, float q_Pa) {
    if (q_Pa < 1.0f) return 0.0f;
    float cl_cmd = fabsf(force_N) / (q_Pa * AERO_SREF);
    return aero_cl_to_aoa(cl_cmd);
}
