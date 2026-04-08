/* =============================================================================
 * fault_detector.h  —  ML-Based HVAC Fault Detection (Random Forest)
 * =============================================================================
 *
 *  Model  : Random Forest, 50 trees, trained in Python (scikit-learn)
 *  Export : emlearn  →  rf_model.h  (inline C, no dynamic alloc)
 *
 *  Classes:
 *    0 = Normal
 *    1 = FilterClog
 *    2 = CompressorFail
 *    3 = RefrigerantLeak
 *    4 = FanFailure
 *
 *  Feature order (matches training CSV columns):
 *    [0]  Temp1   [1]  Ax1  [2]  Ay1  [3]  Az1
 *    [4]  Gx1     [5]  Gy1  [6]  Gz1
 *    [7]  Temp2   [8]  Ax2  [9]  Ay2  [10] Az2
 *    [11] Gx2     [12] Gy2  [13] Gz2
 *
 *  Input conversion:
 *    emlearn uses int16_t features → pass (int16_t)roundf(float_value)
 *    e.g. Temp1=29.38f → features[0] = 29
 *         Ax1 =-0.04f  → features[1] = 0
 *         Gz2 =-0.67f  → features[13]= -1
 *
 *  Usage (from main.c):
 *    FaultResult_t r = FAULT_ML_Classify(t1,ax1,ay1,az1,gx1,gy1,gz1,
 *                                        t2,ax2,ay2,az2,gx2,gy2,gz2);
 *    FAULT_Print(&r);
 *
 * =============================================================================
 */

#ifndef FAULT_DETECTOR_H
#define FAULT_DETECTOR_H

#include <stdbool.h>
#include <stdint.h>

/* ── Result struct (same as before — main.c needs no changes here) ── */
typedef struct {
    uint8_t  fault_class;      /* 0=Normal 1=FilterClog 2=CompressorFail
                                   3=RefrigerantLeak 4=FanFailure          */
    bool     is_fault;         /* true for classes 1-4                      */
    char     fault_name[32];   /* human-readable label                      */
    uint8_t  confidence_pct;   /* 0-100: (winning_votes / 50) * 100         */
} FaultResult_t;

/* ── Dummy calibration struct kept for source compatibility with main.c ──
 *    ML model needs no baseline — this struct is ignored internally.
 *    You can safely remove the FAULT_Init / FAULT_SetThresholds /
 *    baseline assignment lines from main.c, but keeping them is harmless.
 */
typedef struct {
    float base_temp1, base_temp2;
    float base_ax1, base_ay1, base_az1;
    float base_gx1, base_gy1, base_gz1;
    float base_ax2, base_ay2, base_az2;
    float base_gx2, base_gy2, base_gz2;
    float temp_delta_warn;
    float accel_delta_warn;
    float gyro_delta_warn;
    bool  calibrated;
    uint8_t calib_sample_count;
} FaultCalibration_t;

/* ── Public API ─────────────────────────────────────────────────────────── */

/* No-op inits kept so main.c compiles unchanged */
void FAULT_Init(FaultCalibration_t* cal);
void FAULT_SetThresholds(FaultCalibration_t* cal,
                         float temp_delta, float accel_delta, float gyro_delta);
void FAULT_AddCalibSample(FaultCalibration_t* cal,
                          float t1,  float ax1, float ay1, float az1,
                          float gx1, float gy1, float gz1,
                          float t2,  float ax2, float ay2, float az2,
                          float gx2, float gy2, float gz2);

/* ── Main classify function — ML-based ──────────────────────────────────── *
 *  The FaultCalibration_t* parameter is accepted but ignored.
 *  Signature kept identical to the old rule-based version.
 */
FaultResult_t FAULT_Classify(FaultCalibration_t* cal,
                              float t1,  float ax1, float ay1, float az1,
                              float gx1, float gy1, float gz1,
                              float t2,  float ax2, float ay2, float az2,
                              float gx2, float gy2, float gz2);

/* Debug print — unchanged */
void FAULT_Print(const FaultResult_t* f);

#endif /* FAULT_DETECTOR_H */
