#include "handmade.h"

#ifndef WIN32_HANDMADE_H
#define WIN32_HANDMADE_H

#  define _CRT_SECURE_NO_WARNINGS
#  define _CRT_SECURE_NO_DEPRECATE

#  ifndef UNICODE
#    define UNICODE
#  endif

#  define WINDOW_WIDTH  1480
#  define WINDOW_HEIGHT 860

#  define GetlParamX(lp) ((int)(short)LOWORD(lp))
#  define GetlParamY(lp) ((int)(short)HIWORD(lp))

typedef wchar_t wchar;

/*
  Device-Independent Bitmaps (DIB)
  https://learn.microsoft.com/en-us/windows/win32/gdi/device-independent-bitmaps
*/

typedef struct Win32OffscreenBuffer Win32OffscreenBuffer;
struct Win32OffscreenBuffer {
  BITMAPINFO info;
  void* pixels; // pixel array for the bitmap
  u32 width;
  u32 height;
  u32 pitch;
  u32 bytes_per_pixel;
  HBITMAP bitmap_handle;
  HDC frame_device_context;
};

struct Win32OffscreenBuffer win32_offscreen_buffer = {.bytes_per_pixel = 4};
static int client_width;

typedef struct Win32WindowDimensions Win32WindowDimensions;
struct Win32WindowDimensions {
  u32 width;
  u32 height;
};

typedef struct Win32SoundOutput Win32SoundOutput;
struct Win32SoundOutput {
  int samples_per_second;
  int bytes_per_sample;
  int secondary_buffer_size;
  u32 running_sample_index;
  int latency_sample_count;
};

internal void win32_load_xinput(void);
internal void win32_init_directsound(HWND window_handle, s32 samples_per_second, s32 buffer_size);
internal Win32WindowDimensions win32_get_window_dimensions(HWND window_handle);
internal void win32_clear_sound_buffer(Win32SoundOutput* sound_output);
internal void win32_fill_sound_buffer(Win32SoundOutput* sound_output, DWORD byte_to_lock, DWORD bytes_to_write, AudioBuffer* source_buffer);
void draw_pixel(int x, int y, u32 color);
internal void win32_resize_dib_section(Win32OffscreenBuffer* offscreen_buffer, int width, int height);
internal void win32_display_buffer_in_window(Win32OffscreenBuffer* buffer, HDC device_context, u32 width, u32 height);


internal b32 win32_register_window_class(HINSTANCE h_instance);
internal b32 win32_create_window(HINSTANCE h_instance, LPCWSTR window_class_name, LPCWSTR window_name, int window_width, int window_height, HWND* window_handle_out);
internal b32 win32_init_offscreen_buffer(Arena* arena, u32 width, u32 height);

internal void win32_process_xinput_digital_button(
  DWORD xinput_button_state,
  GameButtonState* old_state,
  GameButtonState* new_state,
  DWORD button_bit
);

#endif /* WIN32_HANDMADE_H */
