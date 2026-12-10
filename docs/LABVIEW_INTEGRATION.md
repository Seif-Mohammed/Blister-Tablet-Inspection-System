# LabVIEW Integration

## 1. Bitness and deployment

Build the DLL as x64 for 64-bit LabVIEW, or as Win32 for 32-bit LabVIEW. Both processes must use the same architecture. Deploy the required OpenCV runtime DLLs beside `BlisterInspection.dll` or in a configured DLL search location.

## 2. Recommended call sequence

1. At application/recipe initialization, create an array of `BTI_Rect` values.
2. Populate `BTI_InspectionConfig` and set `struct_size = sizeof(BTI_InspectionConfig)`.
3. Call `BTI_CreateInspector` and retain the returned opaque handle.
4. For each acquired image, call `BTI_InspectBGR8`.
5. Read `BTI_FrameResult` and the per-pocket `BTI_PocketResult[]`.
6. At shutdown or recipe unload, call `BTI_DestroyInspector` exactly once.

Do not destroy the handle while an inspection call is in progress.

## 3. Call Library Function Node settings

Use these settings:

| Function | Return | Notes |
|---|---|---|
| `BTI_GetApiVersion` | U32 | No parameters |
| `BTI_CreateInspector` | I32 | Pointer parameters; `inspector_out` is pointer-to-pointer |
| `BTI_InspectBGR8` | I32 | Image pointer, U32 dimensions/stride, result arrays and frame result |
| `BTI_DestroyInspector` | Void | Pass opaque handle |

Set calling convention to **C** (`__cdecl`). Set the DLL path to the built `BlisterInspection.dll`.

## 4. Cluster layout

Use LabVIEW clusters matching the C structures exactly. Use 32-bit signed integers for `BTI_Rect.x/y/width/height`; 32-bit unsigned integers for U32 fields; 32-bit IEEE float for float fields; and U8 for byte fields. Preserve field order and alignment.

For the `BTI_FrameResult` cluster, initialize `struct_size` to the cluster's C size before each call. The DLL writes the remaining output fields.

## 5. Image pointer

The DLL expects interleaved B, G, R bytes. `stride_bytes` is the number of bytes between the start of consecutive rows; it is not necessarily `width * 3` if the acquisition buffer is padded.

Pass a pointer to the first pixel. Ensure the image buffer remains allocated and unchanged until the DLL call returns. Do not pass a LabVIEW 2D array without converting it to a contiguous interleaved BGR buffer.

## 6. Error handling

Only `BTI_STATUS_OK` means the inspection call executed successfully. A product PASS is separately reported in `frame_result.is_pass`. Treat all nonzero API statuses as equipment/software faults and route them through the machine's defined safe-state/reject strategy.

## 7. Threading

The initial API is synchronous. Call it from a controlled acquisition/inspection loop. If LabVIEW uses parallel loops, protect inspector lifetime and ensure each frame has its own output buffers. Add a queue and frame ID at the application layer to prevent result-to-product mix-ups.
