#ifndef HANDMADE_H
#define HANDMADE_H

#include <assert.h>
#include <stdio.h>
#include <math.h>

#include "base.h"
#include "os.h"
#include "arena.h"
#include "wav.h"

// max resolution: 3840 * 2160 * 4 bytes = ~33 MB
#define MAX_WIDTH 3840
#define MAX_HEIGHT 2160

#if defined(_WIN32)
#  include <windows.h>
#  include <dsound.h>
#  include <xinput.h>
#elif defined(__linux__)
#  include <sys/mman.h>
#  include <sys/syscall.h>
#  include <unistd.h>
#  include <time.h>
#  include <x86intrin.h>

#  include <X11/Xlib.h>
#  include <X11/Xutil.h>
#  include <X11/keysym.h>

#  include <alsa/asoundlib.h>
#else
#  warning "Unknown platform!"
#endif

typedef struct AudioBuffer AudioBuffer;
struct AudioBuffer
{
  s32 samples_per_second;
  s32 sample_count;
  s32 tone_hz;
  s32 tone_volume;
  s16* samples;
};

typedef struct OffscreenBuffer OffscreenBuffer;
struct OffscreenBuffer
{
  void* memory;
  u32 width;
  u32 height;
  u32 bytes_per_pixel;
};

typedef struct GameButtonState GameButtonState;
struct GameButtonState
{
  s32 half_transition_count;
  b32 ended_down;
};

typedef struct GameControllerInput GameControllerInput;
struct GameControllerInput
{
  b32 is_analog;

  f32 start_x;
  f32 start_y;

  f32 min_x;
  f32 min_y;

  f32 max_x;
  f32 max_y;

  f32 end_x;
  f32 end_y;

  union
  {
    GameButtonState buttons[6];
    struct
    {
      GameButtonState up;
      GameButtonState down;
      GameButtonState left;
      GameButtonState right;
      GameButtonState left_shoulder;
      GameButtonState right_shoulder;
    };
  };
};

typedef struct GameInput GameInput;
struct GameInput
{
  GameControllerInput controllers[4];
};


u32 xorshift32(void);
internal void fill_audio_buffer(AudioBuffer* audio_buffer);
internal void draw_random_gradient(OffscreenBuffer* offscreen_buffer, u32 x_offset, u32 y_offset);
internal void draw_snow(u32* bitmap_memory, u32 bitmap_width, u32 bitmap_height);
internal void game_update_and_render(GameInput *input, AudioBuffer* audio_buffer, OffscreenBuffer* offscreen_buffer);

/* Cursed Debug Print Macro for win32 and linux
 * Usage:
 *   DEBUG_LOG("Cursor positions - Play: %lu, Write: %lu", play_cursor, write_cursor);
 *   DEBUG_LOG("Sine wave phase: %f", sound_output.t_sine);
*/
#ifdef DEBUG
#  if defined(_WIN32)
   __declspec(dllimport) void __stdcall OutputDebugStringA(const char* lpOutputString);
    // Windows Debug Logger
#    define DEBUG_LOG(format, ...)                                        \
      do                                                                  \
      {                                                                   \
        char dbg_msg[512] = {0};                                          \
        snprintf(dbg_msg, sizeof(dbg_msg), format "\n", ##__VA_ARGS__);   \
        OutputDebugStringA(dbg_msg);                                      \
      } while (0)
#  elif defined(__linux__)
    // Linux Debug Logger
#    define DEBUG_LOG(format, ...)                                        \
      do                                                                  \
      {                                                                   \
        fprintf(stderr, "[DEBUG] " format "\n", ##__VA_ARGS__);           \
      } while (0)
#  else
    // Unknown OS Fallback
#    define DEBUG_LOG(format, ...)
#  endif
#else
  // If we are in Release mode, DEBUG_LOG does nothing.
  // The compiler will should erase these lines from the final build.
#  define DEBUG_LOG(format, ...)
#endif

#endif // HANDMADE_H
