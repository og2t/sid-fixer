// sid-data.h
// Data structures and constants for SID FX Editor/Player
// Target: Commodore 64, KickC

#ifndef SID_DATA_H
#define SID_DATA_H

// ============================================================================
// SID CHIP REGISTERS
// ============================================================================

#define SID_BASE        0xD400

// Voice 1
#define SID_V1_FREQ_LO  0xD400
#define SID_V1_FREQ_HI  0xD401
#define SID_V1_PW_LO    0xD402
#define SID_V1_PW_HI    0xD403
#define SID_V1_CTRL     0xD404
#define SID_V1_AD       0xD405
#define SID_V1_SR       0xD406

// Voice 2
#define SID_V2_FREQ_LO  0xD407
#define SID_V2_FREQ_HI  0xD408
#define SID_V2_PW_LO    0xD409
#define SID_V2_PW_HI    0xD40A
#define SID_V2_CTRL     0xD40B
#define SID_V2_AD       0xD40C
#define SID_V2_SR       0xD40D

// Voice 3
#define SID_V3_FREQ_LO  0xD40E
#define SID_V3_FREQ_HI  0xD40F
#define SID_V3_PW_LO    0xD410
#define SID_V3_PW_HI    0xD411
#define SID_V3_CTRL     0xD412
#define SID_V3_AD       0xD413
#define SID_V3_SR       0xD414

// Filter and Volume
#define SID_FILT_FC_LO  0xD415
#define SID_FILT_FC_HI  0xD416
#define SID_FILT_RES    0xD417
#define SID_FILT_MODE   0xD418

// ============================================================================
// WAVEFORM CONSTANTS
// ============================================================================

#define WAVE_NONE       0x00
#define WAVE_TRIANGLE   0x10
#define WAVE_SAWTOOTH   0x20
#define WAVE_PULSE      0x40
#define WAVE_NOISE      0x80
#define WAVE_GATE       0x01
#define WAVE_TEST       0x08
#define WAVE_RING       0x04
#define WAVE_SYNC       0x02

// ============================================================================
// FILTER MODE CONSTANTS
// ============================================================================

#define FILT_OFF        0x00
#define FILT_LP         0x10  // Low Pass
#define FILT_BP         0x20  // Band Pass
#define FILT_HP         0x40  // High Pass
#define FILT_3OFF       0x80  // Voice 3 off

// Filter routing bits (for resonance/routing register)
#define FILT_V1         0x01
#define FILT_V2         0x02
#define FILT_V3         0x04

// ============================================================================
// MEMORY LOCATIONS
// ============================================================================

#define FX_DATA_BASE    0x3000
#define FX_SLOT_SIZE    48
#define NUM_FX_SLOTS    16
#define FX_STATE_BASE   0x3300

// Screen memory
#define SCREEN_RAM      0x0400
#define COLOR_RAM       0xD800

// VIC-II registers
#define VIC_BORDER      0xD020
#define VIC_BACKGROUND  0xD021
#define VIC_RASTER      0xD012

// IRQ vectors
#define IRQ_VECTOR_LO   0xFFFE
#define IRQ_VECTOR_HI   0xFFFF

// CIA interrupt control
#define CIA1_ICR        0xDC0D

// ============================================================================
// DATA STRUCTURES
// ============================================================================

// Single voice data (14 bytes)
struct VoiceData {
    byte waveform;              // $00: Waveform flags
    byte attack_decay;          // $01: Attack/Decay (hi/lo nibble)
    byte sustain_release;       // $02: Sustain/Release (hi/lo nibble)
    word freq_start;            // $03-04: Start frequency
    word freq_end;              // $05-06: End frequency (for sweep)
    word pulse_width;           // $07-08: Pulse width (12-bit)
    byte enabled;               // $09: Voice enable flag ($00=OFF, $01=ON)
};

// Complete FX data structure (48 bytes)
struct FxData {
    // Voice 1 (14 bytes, offset $00-$0D)
    byte v1_waveform;
    byte v1_attack_decay;
    byte v1_sustain_release;
    word v1_freq_start;
    word v1_freq_end;
    word v1_pulse_width;
    byte v1_enabled;

    // Voice 2 (14 bytes, offset $0E-$1B)
    byte v2_waveform;
    byte v2_attack_decay;
    byte v2_sustain_release;
    word v2_freq_start;
    word v2_freq_end;
    word v2_pulse_width;
    byte v2_enabled;

    // Voice 3 (14 bytes, offset $1C-$29)
    byte v3_waveform;
    byte v3_attack_decay;
    byte v3_sustain_release;
    word v3_freq_start;
    word v3_freq_end;
    word v3_pulse_width;
    byte v3_enabled;

    // Global settings (6 bytes, offset $2A-$2F)
    byte duration;              // $2A: Duration in frames
    word filter_cutoff;         // $2B-2C: Filter cutoff frequency
    byte filter_reso_route;     // $2D: Resonance (hi-nibble) + routing (lo-nibble)
    byte filter_mode;           // $2E: Filter mode (LP/BP/HP)
    byte master_volume;         // $2F: Master volume (0-F)

    // Padding (4 bytes, offset $30-$33)
    byte padding[4];
};

// Playback state (runtime variables)
struct PlaybackState {
    byte active;                // Is FX currently playing?
    byte current_slot;          // Which slot is playing (0-15)
    byte frame_counter;         // Current frame in playback
    word v1_freq_current;       // Current interpolated frequency V1
    word v2_freq_current;       // Current interpolated frequency V2
    word v3_freq_current;       // Current interpolated frequency V3
    word filter_cutoff_current; // Current filter cutoff
};

// ============================================================================
// TIMING CONSTANTS
// ============================================================================

#define PAL_FRAMES_PER_SEC   50
#define NTSC_FRAMES_PER_SEC  60

// Raster line for IRQ (bottom of screen)
#define RASTER_IRQ_LINE     0xFF

// ============================================================================
// FILE FORMAT CONSTANTS
// ============================================================================

#define FILE_HEADER_SIZE    8
#define FILE_DATA_SIZE      768  // 16 slots × 48 bytes
#define FILE_TOTAL_SIZE     777  // Header + data + checksum

// File header magic bytes
#define MAGIC_S             'S'
#define MAGIC_I             'I'
#define MAGIC_D             'D'
#define MAGIC_F             'F'
#define MAGIC_X             'X'
#define MAGIC_VER           0x01

// ============================================================================
// EDITOR CONSTANTS
// ============================================================================

#define NUM_PARAMS          27   // Total editable parameters per slot
#define CLIPBOARD_SIZE      48   // Bytes for copy/paste buffer

// Color codes
#define COLOR_BLACK         0
#define COLOR_WHITE         1
#define COLOR_RED           2
#define COLOR_CYAN          3
#define COLOR_PURPLE        4
#define COLOR_GREEN         5
#define COLOR_BLUE          6
#define COLOR_YELLOW        7
#define COLOR_ORANGE        8
#define COLOR_BROWN         9
#define COLOR_LIGHT_RED     10
#define COLOR_DARK_GRAY     11
#define COLOR_GRAY          12
#define COLOR_LIGHT_GREEN   13
#define COLOR_LIGHT_BLUE    14
#define COLOR_LIGHT_GRAY    15

// Keyboard scan codes (PETSCII/C64)
#define KEY_SPACE           32
#define KEY_F1              133
#define KEY_F3              134
#define KEY_F5              135
#define KEY_F7              136
#define KEY_F8              140
#define KEY_UP              145
#define KEY_DOWN            17
#define KEY_LEFT            157
#define KEY_RIGHT           29
#define KEY_PLUS            43
#define KEY_MINUS           45
#define KEY_RUNSTOP         3

#endif // SID_DATA_H
