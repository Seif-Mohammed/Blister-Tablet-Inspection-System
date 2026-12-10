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

## Publish to GitHub

The repository is prepared for the GitHub account `Seif-Mohammed`. To create it as a **public** repository and push the initial commit:

1. Install Git and GitHub CLI (`gh`).
2. Extract this ZIP and open PowerShell in the extracted project folder.
3. Run `gh auth login` and complete sign-in.
4. Run:

```powershell
.\\scripts\\publish_github.ps1
```

The script creates `Seif-Mohammed/Blister-Tablet-Inspection-System` as a public repository and pushes the project. If that repository name already exists, choose another name in the script before running it.

## Requirements

- Windows 10/11 x64
- Visual Studio 2022 or newer with Desktop development with C++
- CMake 3.20+
- OpenCV 4.x (world DLL or standard OpenCV installation)
- LabVIEW 64-bit recommended when using the x64 DLL

The DLL and LabVIEW process must have matching bitness. A 32-bit LabVIEW process cannot load a 64-bit DLL.

## Build

Set `OpenCV_DIR` to the directory containing `OpenCVConfig.cmake`:

```powershell
cmake -S . -B build -A x64 -DOpenCV_DIR="C:/opencv/build"
cmake --build build --config Release
```

Outputs are placed in `build/bin/Release` (DLL) and `build/lib/Release` (import library), depending on generator.

For a quick build, edit `scripts/build_windows.ps1` and set the OpenCV path, then run:

```powershell
.\scripts\build_windows.ps1
```

## LabVIEW integration

See [docs/LABVIEW_INTEGRATION.md](docs/LABVIEW_INTEGRATION.md).

The public functions use `extern "C"` and `__cdecl`. Configure the Call Library Function Node for:
- Calling convention: C
- Function: `BTI_CreateInspector`, `BTI_InspectBGR8`, `BTI_DestroyInspector`
- Image input: pointer to U8, passed as an array-data pointer
- Width, height, stride: unsigned 32-bit integers
- Result: pass a pointer to a preallocated `BTI_FrameResult` cluster with C-compatible layout

Use the exact field order and integer widths in `include/blister_inspection_api.h`. Do not pass a LabVIEW string as a C string unless it is explicitly null-terminated.

## Inspection configuration

`config/example_layout.json` documents the intended layout format for the GUI/configuration layer. The initial DLL API receives pocket rectangles through a typed array rather than parsing JSON internally.

Each pocket ROI is defined in image coordinates. Calibrate and lock camera position, lens, lighting, exposure, and blister presentation before using fixed ROIs.

## Important engineering notes

- Use controlled diffuse lighting and fixed exposure/white balance.
- Add a trigger/encoder strategy so every blister is associated with the correct frame.
- Treat `BTI_STATUS_INVALID_ARGUMENT` and `BTI_STATUS_INTERNAL_ERROR` as inspection-system faults, not product PASS.
- A missing image, stale frame, camera timeout, or DLL error must lead to a machine-defined safe response.
- Validate false-accept and false-reject rates with representative samples before production.
- For GMP use, add audit trails, recipe/version control, access control, electronic records/signatures where applicable, and documented validation.

## License

MIT. See [LICENSE](LICENSE).
