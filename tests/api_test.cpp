#include "blister_inspection_api.h"
#include <cassert>
#include <vector>

int main() {
    assert(BTI_GetApiVersion() == 0x00010000u);

    BTI_Rect pocket{0, 0, 16, 16};
    BTI_InspectionConfig cfg{};
    cfg.struct_size = sizeof(cfg);
    cfg.min_occupancy_ratio = 0.10f;
    cfg.min_mean_intensity = 0.0f;
    cfg.max_mean_intensity = 255.0f;
    cfg.threshold_value = 80;
    cfg.threshold_is_inverse = 0;

    BTI_Inspector* inspector = nullptr;
    assert(BTI_CreateInspector(&pocket, 1, &cfg, &inspector) == BTI_STATUS_OK);
    assert(inspector != nullptr);

    std::vector<uint8_t> image(16 * 16 * 3, 200);
    BTI_PocketResult pocket_result{};
    BTI_FrameResult frame{};
    frame.struct_size = sizeof(frame);

    assert(BTI_InspectBGR8(inspector, image.data(), 16, 16, 16 * 3,
                           &pocket_result, 1, &frame) == BTI_STATUS_OK);
    assert(frame.pocket_count == 1);
    assert(frame.is_pass == 1);

    BTI_DestroyInspector(inspector);
    return 0;
}
