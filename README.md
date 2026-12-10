# Blister Tablet Inspection System

A Windows machine-vision starter project for inspecting pharmaceutical blister packs through a **LabVIEW GUI + native C++ DLL**.
<img width="1435" height="730" alt="image" src="https://github.com/user-attachments/assets/8b1b5025-40d9-4dff-aaa2-98bef8050230" />

> **Project status:** starter implementation / engineering prototype. It is not validated for GMP production use and must not be used as the sole release control for pharmaceutical products.

## Current capabilities

- C ABI designed for stable LabVIEW Call Library Function Node integration.
- OpenCV-based inspection of configured rectangular tablet-pocket regions.
- Per-pocket occupancy, mean intensity, and intensity variation measurements.
- Configurable thresholds for empty-pocket screening.
- Frame-level PASS / FAIL result and per-pocket defect codes.
- CMake build and a small native test executable.

This first version intentionally uses deterministic image metrics rather than claiming a trained AI model. It is a foundation for adding validated tablet appearance models, segmentation, OCR/printing checks, and production traceability.

## Architecture

```text
Camera / frame grabber
        |
        v
LabVIEW acquisition + HMI
        |
        | BGR8 image pointer + dimensions + inspection configuration
        v
BlisterInspection.dll  (C ABI)
        |
        +--> image validation
        +--> pocket ROI extraction
        +--> grayscale / threshold metrics
        +--> pocket decision
        +--> result structures
        |
        v
LabVIEW result display / reject handshake / logging
```

## Repository layout

```text
include/                 Public C-compatible DLL interface
src/                     OpenCV inspection engine and exported API
examples/                Native example caller
tests/                   Basic API tests
docs/                    LabVIEW integration and inspection notes
config/                  Example pocket layout
scripts/                 Windows build helper
CMakeLists.txt           Build definition
```


