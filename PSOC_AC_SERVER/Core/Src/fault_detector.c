/* =============================================================================
 * fault_detector.c  —  ML-Based HVAC Fault Detection (Random Forest)
 * =============================================================================
 *
 *  Replaces the old rule/threshold-based fault_detector.c.
 *  Calls hvac_rf_predict() from the emlearn-exported rf_model.h.
 *
 *  HOW IT WORKS:
 *  1. Float sensor values are cast to int16_t  (emlearn requirement)
 *  2. 50-tree Random Forest votes on the class
 *  3. Majority-vote winner → FaultResult_t returned to main.c
 *
 *  Feature index map (must match training CSV column order):
 *    features[0]  = Temp1     features[7]  = Temp2
 *    features[1]  = Ax1       features[8]  = Ax2
 *    features[2]  = Ay1       features[9]  = Ay2
 *    features[3]  = Az1       features[10] = Az2
 *    features[4]  = Gx1       features[11] = Gx2
 *    features[5]  = Gy1       features[12] = Gy2
 *    features[6]  = Gz1       features[13] = Gz2
 *
 * =============================================================================
 */

#include "fault_detector.h"
#include "rf_model.h"          /* emlearn-generated 50-tree RF (hvac_rf_predict) */

#include <string.h>
#include <stdio.h>

/* Number of classes and trees — must match rf_model.h */
#define RF_NUM_CLASSES   5
#define RF_NUM_TREES     50
#define RF_NUM_FEATURES  14

/* ── Class name table ─────────────────────────────────────────────────────── */
static const char* const class_names[RF_NUM_CLASSES] = {
    "Normal",          /* 0 */
    "FilterClog",      /* 1 */
    "CompressorFail",  /* 2 */
    "RefrigerantLeak", /* 3 */
    "FanFailure"       /* 4 */
};

/* ── Recommended action per class ────────────────────────────────────────── */
static const char* const class_actions[RF_NUM_CLASSES] = {
    "System OK",                      /* 0 - Normal           */
    "Check and replace air filters",  /* 1 - FilterClog       */
    "Inspect compressor immediately", /* 2 - CompressorFail   */
    "Check refrigerant lines/levels", /* 3 - RefrigerantLeak  */
    "Inspect fan motor and bearings"  /* 4 - FanFailure       */
};

/* ── Helper: round float → int16_t ──────────────────────────────────────── */
static inline int16_t f2i(float v)
{
    /* Simple truncation — matches emlearn's default feature encoding.
     * emlearn stores thresholds as integers derived from the raw float
     * training data rounded to int16.  e.g. 29.38 → 29, -0.04 → 0        */
    if(v >= 0.0f)
        return (int16_t)(v + 0.5f);
    else
        return (int16_t)(v - 0.5f);
}

/* ══════════════════════════════════════════════════════════════════════════
 * FAULT_Classify — main entry point
 *
 *  Builds the int16_t feature array and calls hvac_rf_predict().
 *  The FaultCalibration_t* parameter is accepted for API compatibility
 *  but is NOT used — the ML model has no baseline calibration step.
 * ══════════════════════════════════════════════════════════════════════════ */
FaultResult_t FAULT_Classify(FaultCalibration_t* cal,
                              float t1,  float ax1, float ay1, float az1,
                              float gx1, float gy1, float gz1,
                              float t2,  float ax2, float ay2, float az2,
                              float gx2, float gy2, float gz2)
{
    (void)cal;   /* intentionally unused — ML model needs no calibration */

    FaultResult_t result;

    /* ── Build feature vector ────────────────────────────────────────────── */
    int16_t features[RF_NUM_FEATURES] = {
        f2i(t1),   /* [0]  Temp1 */
        f2i(ax1),  /* [1]  Ax1   */
        f2i(ay1),  /* [2]  Ay1   */
        f2i(az1),  /* [3]  Az1   */
        f2i(gx1),  /* [4]  Gx1   */
        f2i(gy1),  /* [5]  Gy1   */
        f2i(gz1),  /* [6]  Gz1   */
        f2i(t2),   /* [7]  Temp2 */
        f2i(ax2),  /* [8]  Ax2   */
        f2i(ay2),  /* [9]  Ay2   */
        f2i(az2),  /* [10] Az2   */
        f2i(gx2),  /* [11] Gx2   */
        f2i(gy2),  /* [12] Gy2   */
        f2i(gz2)   /* [13] Gz2   */
    };

    /* ── Run Random Forest (50-tree majority vote) ────────────────────────── */
    int32_t predicted_class = hvac_rf_predict(features, RF_NUM_FEATURES);

    /* Guard against out-of-range return (should never happen) */
    if(predicted_class < 0 || predicted_class >= RF_NUM_CLASSES)
        predicted_class = 0;

    /* ── Compute confidence: re-run probability to get vote count ─────────── */
    float proba[RF_NUM_CLASSES] = {0};
    hvac_rf_predict_proba(features, RF_NUM_FEATURES, proba, RF_NUM_CLASSES);
    /* proba[i] is votes[i]/50 — multiply back to get vote count as % */
    uint8_t confidence = (uint8_t)(proba[predicted_class] * 100.0f + 0.5f);

    /* ── Fill result struct ──────────────────────────────────────────────── */
    result.fault_class    = (uint8_t)predicted_class;
    result.is_fault       = (predicted_class != 0);
    result.confidence_pct = confidence;
    strncpy(result.fault_name,
            class_names[predicted_class],
            sizeof(result.fault_name) - 1);
    result.fault_name[sizeof(result.fault_name) - 1] = '\0';

    return result;
}

/* ══════════════════════════════════════════════════════════════════════════
 * No-op stubs — kept so main.c compiles without any changes
 * ══════════════════════════════════════════════════════════════════════════ */
void FAULT_Init(FaultCalibration_t* cal)
{
    if(cal) memset(cal, 0, sizeof(FaultCalibration_t));
    /* ML model requires no initialisation */
}

void FAULT_SetThresholds(FaultCalibration_t* cal,
                         float temp_delta, float accel_delta, float gyro_delta)
{
    (void)cal; (void)temp_delta; (void)accel_delta; (void)gyro_delta;
    /* Thresholds are baked into the trained model — no runtime config needed */
}

void FAULT_AddCalibSample(FaultCalibration_t* cal,
                          float t1,  float ax1, float ay1, float az1,
                          float gx1, float gy1, float gz1,
                          float t2,  float ax2, float ay2, float az2,
                          float gx2, float gy2, float gz2)
{
    (void)cal;
    (void)t1;(void)ax1;(void)ay1;(void)az1;
    (void)gx1;(void)gy1;(void)gz1;
    (void)t2;(void)ax2;(void)ay2;(void)az2;
    (void)gx2;(void)gy2;(void)gz2;
    /* Not needed — model is pre-trained */
}

/* ══════════════════════════════════════════════════════════════════════════
 * FAULT_Print — enhanced to show ML confidence
 * ══════════════════════════════════════════════════════════════════════════ */
void FAULT_Print(const FaultResult_t* f)
{
    if(f->is_fault)
    {
        printf("\r\n╔══════════════════════════════════════════╗\r\n");
        printf("║      *** ML FAULT DETECTED ***           ║\r\n");
        printf("╠══════════════════════════════════════════╣\r\n");
        printf("║  Class      : %d                          ║\r\n", f->fault_class);
        printf("║  Fault      : %-22s    ║\r\n", f->fault_name);
        printf("║  Confidence : %3d%%                       ║\r\n", f->confidence_pct);
        printf("╚══════════════════════════════════════════╝\r\n");
    }
    else
    {
        printf("[ML] Normal  (confidence %d%%)\r\n", f->confidence_pct);
    }
}
