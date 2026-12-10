#pragma once
#include "blister_inspection_api.h"
#include <opencv2/core.hpp>
#include <vector>

struct BTI_Inspector {
    std::vector<BTI_Rect> pockets;
    BTI_InspectionConfig config{};
};

BTI_Status inspect_frame(
    const BTI_Inspector& inspector,
    const cv::Mat& bgr,
    BTI_PocketResult* pocket_results,
    BTI_FrameResult* frame_result);
