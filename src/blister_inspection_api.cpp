#include "inspection_engine.h"
#include <new>
#include <cstring>
#include <limits>

extern "C" {

uint32_t BTI_CALL BTI_GetApiVersion(void) {
    return 0x00010000u;
}

BTI_Status BTI_CALL BTI_CreateInspector(
    const BTI_Rect* pockets,
    uint32_t pocket_count,
    const BTI_InspectionConfig* config,
    BTI_Inspector** inspector_out)
{
    if (!pockets || pocket_count == 0 || !config || !inspector_out ||
        config->struct_size < sizeof(BTI_InspectionConfig) ||
        config->min_occupancy_ratio < 0.0f || config->min_occupancy_ratio > 1.0f ||
        config->min_mean_intensity < 0.0f || config->max_mean_intensity > 255.0f ||
        config->min_mean_intensity > config->max_mean_intensity ||
        config->threshold_is_inverse > 1)
        return BTI_STATUS_INVALID_ARGUMENT;

    *inspector_out = nullptr;
    try {
        auto* instance = new BTI_Inspector();
        instance->pockets.assign(pockets, pockets + pocket_count);
        instance->config = *config;
        *inspector_out = instance;
        return BTI_STATUS_OK;
    } catch (...) {
        return BTI_STATUS_INTERNAL_ERROR;
    }
}

BTI_Status BTI_CALL BTI_InspectBGR8(
    BTI_Inspector* inspector,
    const uint8_t* image_data,
    uint32_t width,
    uint32_t height,
    uint32_t stride_bytes,
    BTI_PocketResult* pocket_results,
    uint32_t pocket_results_capacity,
    BTI_FrameResult* frame_result)
{
    if (!inspector || !image_data || !pocket_results || !frame_result ||
        frame_result->struct_size < sizeof(BTI_FrameResult) ||
        width == 0 || height == 0 ||
        width > static_cast<uint32_t>(std::numeric_limits<int>::max()) ||
        height > static_cast<uint32_t>(std::numeric_limits<int>::max()) ||
        width > std::numeric_limits<uint32_t>::max() / 3u ||
        stride_bytes < width * 3u)
        return BTI_STATUS_INVALID_ARGUMENT;

    if (pocket_results_capacity < inspector->pockets.size())
        return BTI_STATUS_BUFFER_TOO_SMALL;

    try {
        cv::Mat image(static_cast<int>(height), static_cast<int>(width),
                      CV_8UC3, const_cast<uint8_t*>(image_data), stride_bytes);
        return inspect_frame(*inspector, image, pocket_results, frame_result);
    } catch (...) {
        frame_result->status = BTI_STATUS_INTERNAL_ERROR;
        frame_result->is_pass = 0;
        return BTI_STATUS_INTERNAL_ERROR;
    }
}

void BTI_CALL BTI_DestroyInspector(BTI_Inspector* inspector) {
    delete inspector;
}

}
