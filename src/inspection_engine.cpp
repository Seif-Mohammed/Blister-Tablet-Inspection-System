#include "inspection_engine.h"
#include <opencv2/imgproc.hpp>
#include <cmath>

BTI_Status inspect_frame(
    const BTI_Inspector& inspector,
    const cv::Mat& bgr,
    BTI_PocketResult* pocket_results,
    BTI_FrameResult* frame_result)
{
    if (bgr.empty() || bgr.type() != CV_8UC3 || !pocket_results || !frame_result)
        return BTI_STATUS_INVALID_ARGUMENT;

    uint32_t defective = 0;
    for (size_t i = 0; i < inspector.pockets.size(); ++i) {
        const auto& r = inspector.pockets[i];
        if (r.x < 0 || r.y < 0 || r.width <= 0 || r.height <= 0 ||
            r.x + r.width > bgr.cols || r.y + r.height > bgr.rows)
            return BTI_STATUS_INVALID_ARGUMENT;

        cv::Mat roi = bgr(cv::Rect(r.x, r.y, r.width, r.height));
        cv::Mat gray;
        cv::cvtColor(roi, gray, cv::COLOR_BGR2GRAY);

        cv::Scalar mean, stddev;
        cv::meanStdDev(gray, mean, stddev);

        cv::Mat mask;
        const int threshold_type = inspector.config.threshold_is_inverse
            ? cv::THRESH_BINARY_INV : cv::THRESH_BINARY;
        cv::threshold(gray, mask, inspector.config.threshold_value, 255, threshold_type);
        const float occupancy = static_cast<float>(cv::countNonZero(mask)) /
                                static_cast<float>(mask.total());

        int defect = BTI_DEFECT_NONE;
        if (occupancy < inspector.config.min_occupancy_ratio)
            defect = BTI_DEFECT_EMPTY_OR_LOW_OCCUPANCY;
        else if (mean[0] < inspector.config.min_mean_intensity)
            defect = BTI_DEFECT_LOW_INTENSITY;
        else if (mean[0] > inspector.config.max_mean_intensity)
            defect = BTI_DEFECT_HIGH_INTENSITY;

        pocket_results[i].pocket_id = static_cast<uint32_t>(i);
        pocket_results[i].defect_code = defect;
        pocket_results[i].occupancy_ratio = occupancy;
        pocket_results[i].mean_intensity = static_cast<float>(mean[0]);
        pocket_results[i].intensity_stddev = static_cast<float>(stddev[0]);
        if (defect != BTI_DEFECT_NONE) ++defective;
    }

    frame_result->status = BTI_STATUS_OK;
    frame_result->is_pass = defective == 0 ? 1u : 0u;
    frame_result->pocket_count = static_cast<uint32_t>(inspector.pockets.size());
    frame_result->defective_pocket_count = defective;
    return BTI_STATUS_OK;
}
