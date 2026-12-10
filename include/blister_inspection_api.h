#ifndef BLISTER_INSPECTION_API_H
#define BLISTER_INSPECTION_API_H

#include <stdint.h>

#ifdef _WIN32
  #ifdef BTI_BUILD_DLL
    #define BTI_API __declspec(dllexport)
  #else
    #define BTI_API __declspec(dllimport)
  #endif
  #define BTI_CALL __cdecl
#else
  #define BTI_API
  #define BTI_CALL
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define BTI_API_VERSION 1u

typedef struct BTI_Inspector BTI_Inspector;

typedef enum BTI_Status {
    BTI_STATUS_OK = 0,
    BTI_STATUS_INVALID_ARGUMENT = 1,
    BTI_STATUS_BUFFER_TOO_SMALL = 2,
    BTI_STATUS_INTERNAL_ERROR = 3
} BTI_Status;

typedef enum BTI_DefectCode {
    BTI_DEFECT_NONE = 0,
    BTI_DEFECT_EMPTY_OR_LOW_OCCUPANCY = 1,
    BTI_DEFECT_LOW_INTENSITY = 2,
    BTI_DEFECT_HIGH_INTENSITY = 3
} BTI_DefectCode;

typedef struct BTI_Rect {
    int32_t x;
    int32_t y;
    int32_t width;
    int32_t height;
} BTI_Rect;

typedef struct BTI_InspectionConfig {
    uint32_t struct_size;
    float min_occupancy_ratio;   /* 0..1 */
    float min_mean_intensity;    /* 0..255 */
    float max_mean_intensity;    /* 0..255 */
    uint8_t threshold_value;     /* grayscale threshold, 0..255 */
    uint8_t threshold_is_inverse;/* 0: gray > threshold, 1: gray < threshold */
    uint8_t reserved[2];
} BTI_InspectionConfig;

typedef struct BTI_PocketResult {
    uint32_t pocket_id;
    int32_t defect_code;
    float occupancy_ratio;
    float mean_intensity;
    float intensity_stddev;
} BTI_PocketResult;

typedef struct BTI_FrameResult {
    uint32_t struct_size;
    uint32_t status;
    uint32_t is_pass;
    uint32_t pocket_count;
    uint32_t defective_pocket_count;
    uint32_t reserved[3];
} BTI_FrameResult;

/* Returns the API version encoded as 0x00010000 for version 1.0. */
BTI_API uint32_t BTI_CALL BTI_GetApiVersion(void);

/* Creates an inspector. Pocket rectangles and configuration are copied internally. */
BTI_API BTI_Status BTI_CALL BTI_CreateInspector(
    const BTI_Rect* pockets,
    uint32_t pocket_count,
    const BTI_InspectionConfig* config,
    BTI_Inspector** inspector_out);

/* Inspects one interleaved BGR8 image. stride_bytes is the byte distance between rows.
   pocket_results must point to an array with at least pocket_count elements. */
BTI_API BTI_Status BTI_CALL BTI_InspectBGR8(
    BTI_Inspector* inspector,
    const uint8_t* image_data,
    uint32_t width,
    uint32_t height,
    uint32_t stride_bytes,
    BTI_PocketResult* pocket_results,
    uint32_t pocket_results_capacity,
    BTI_FrameResult* frame_result);

/* Destroys an inspector created by BTI_CreateInspector. */
BTI_API void BTI_CALL BTI_DestroyInspector(BTI_Inspector* inspector);

#ifdef __cplusplus
}
#endif

#endif
