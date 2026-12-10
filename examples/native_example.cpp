#include "blister_inspection_api.h"
#include <iostream>
#include <vector>

int main() {
    const BTI_Rect pockets[] = {
        {20, 20, 60, 60}, {100, 20, 60, 60}
    };
    BTI_InspectionConfig cfg{};
    cfg.struct_size = sizeof(cfg);
    cfg.min_occupancy_ratio = 0.15f;
    cfg.min_mean_intensity = 25.0f;
    cfg.max_mean_intensity = 245.0f;
    cfg.threshold_value = 80;
    cfg.threshold_is_inverse = 0;

    BTI_Inspector* inspector = nullptr;
    const auto create_status = BTI_CreateInspector(pockets, 2, &cfg, &inspector);
    if (create_status != BTI_STATUS_OK) {
        std::cerr << "Could not create inspector\n";
        return 1;
    }

    /* Replace this buffer with a real BGR8 frame from your camera. */
    const uint32_t width = 200, height = 100, stride = width * 3;
    std::vector<uint8_t> image(static_cast<size_t>(stride) * height, 180);
    BTI_PocketResult pocket_results[2]{};
    BTI_FrameResult frame{};
    frame.struct_size = sizeof(frame);

    const auto status = BTI_InspectBGR8(
        inspector, image.data(), width, height, stride,
        pocket_results, 2, &frame);

    std::cout << "Status=" << status
              << " PASS=" << frame.is_pass
              << " defective=" << frame.defective_pocket_count << "\n";

    BTI_DestroyInspector(inspector);
    return status == BTI_STATUS_OK ? 0 : 2;
}
