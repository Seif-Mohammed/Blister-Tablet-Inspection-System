# Inspection Method and Roadmap

## Current baseline

The prototype takes fixed rectangular ROIs, one per blister cavity. For each ROI it computes:
- grayscale mean intensity,
- grayscale standard deviation,
- binary threshold occupancy ratio.

A cavity is flagged when occupancy is below the configured minimum or its mean intensity is outside configured limits. This is a simple baseline suitable for API and integration testing, not a complete pharmaceutical inspection algorithm.

## Known limitations

- Fixed ROIs require stable camera/blister registration.
- A tablet with a similar intensity to the empty cavity can be misclassified.
- The baseline does not identify tablet shape, cracks, chips, color deviations, foreign particles, foil defects, or print/OCR errors.
- The same thresholds may not work across different tablet colors, coatings, cameras, or lighting.
- The example coordinates and thresholds are not production settings.

## Recommended development phases

1. **Image acquisition:** camera trigger, exposure control, frame IDs, timeout and stale-frame detection.
2. **Registration:** locate blister outline or fiducials and compensate for XY/rotation variation.
3. **Pocket segmentation:** derive a mask for each cavity; exclude cavity walls and reflections.
4. **Tablet presence:** robust empty-cavity classification using calibrated features.
5. **Appearance inspection:** shape, area, contour, color, texture, chips and broken-tablet detection.
6. **Foreign matter:** detect particles and contamination with validated lighting and resolution.
7. **Foil and seal:** add dedicated transmitted/reflected-light imaging if required.
8. **Traceability:** recipe, lot, timestamp, frame ID, defect code, image retention and audit trail.
9. **Validation:** challenge sets, GR&R where applicable, false-accept/false-reject analysis, change control and documented qualification.

## Lighting guidance

Use rigid camera mounting, controlled diffuse lighting, fixed exposure and locked white balance. Test representative transparent, opaque, colored and reflective blister materials. Consider separate top and backlight channels when tablet and foil inspection have different optical requirements.
