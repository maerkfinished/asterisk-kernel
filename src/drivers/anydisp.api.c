#include "anydisp.api"
#include <efi.h>
#include <efilib.h>


typedef struct {
	EFI_PHYSICAL_ADDRESS framebuffer_base;
	UINTN framebuffer_size;
	UINT32 width;
	UINT32 height;
	UINT32 pixels_per_scanline;
	EFI_GRAPHICS_PIXEL_FORMAT pixel_format;
} GopDisplayInfo;

static int GOP_SUPPORTED = 0;


EFI_STATUS IsGopSupported(EFI_SYSTEM_TABLE *SystemTable) {
	EFI_GUID gopGuid = EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;
        EFI_GRAPHICS_OUTPUT_PROTOCOL *gop = NULL;
        EFI_STATUS status;

        // IMPORTANT: Check if GOP is supported
        status = uefi_call_wrapper(
                        SystemTable->BootServices->LocateProtocol,
                        3,
                        &gopGuid,
                        NULL,
                        (void **) &gop
        );
        if (!EFI_ERROR(status) && gop != NULL) {
		GOP_SUPPORTED = 1;
		return EFI_SUCCESS;
        else return EFI_UNSUPPORTED;

}
EFI_STATUS InitGop(EFI_SYSTEM_TABLE *SystemTable, GopDisplayInfo *gpinf) {
	EFI_GUID gopGuid = EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;
	EFI_GRAPHICS_OUTPUT_PROTOCOL *gop = NULL;
	EFI_STATUS status;

	if (IsGopSupported(SystemTable) != EFI_SUCCESS) return EFI_UNSUPPORTED;

	// Ensure that gop->Mode is initialized
	EFI_GRAPHICS_OUTPUT_MODE_INFORMATION *info;
	UINTN sizeOfInfo;
	UINT32 currentMode = (gop->Mode == NULL) ? 0 : gop->Mode->Mode;

	status = uefi_call_wrapper(
			gop->QueryMode,
			4,
			gop,
			currentMode,
			&sizeOfInfo,
			&info
	);
	if (status == EFI_NOT_STARTED) {
		status = uefi_call_wrapper(gop->SetMode, 2, gop, 0);
		if (EFI_ERROR(status)) {
			return status;
		}
	} else if (EFI_ERROR(status)) {
		return status;
	}

	gpinf->framebuffer_base    = gop->Mode->FrameBufferBase;
	gpinf->framebuffer_size    = gop->Mode->FrameBufferSize;
	gpinf->width               = gop->Mode->Info->HorizontalResolution;
	gpinf->height              = gop->Mode->Info->VerticalResolution;
	gpinf->pixels_per_scanline = gop->Mode->Info->PixelsPerScanLine;
	gpinf->pixel_format        = gop->Mode->Info->PixelFormat;

	return EFI_SUCCESS;

}




// VGA = 0, VESA BE = 1, (unsupported for now, GOP = 2)
int get_adapter_type() {
	return 0;
}
