# SID Game FX Editor/Player - Complete Project Plan

## Project Overview

A complete SID sound effects editor and player routine for Commodore 64, written in KickC. Features 3-voice synchronized playback, filter control, and a full-featured editor interface.

-----

## Technical Specifications

### System Requirements

- **Target**: Commodore 64
- **Language**: KickC (C compiler for 6502)
- **Timing**: PAL (50Hz) / NTSC (60Hz) compatible
- **Memory**: ~8KB for program + 768 bytes for FX data

### Key Features

- **3-voice synchronized playback** - Rich, layered sound effects
- **Raster interrupt-based player** - Precise timing, game-ready
- **Real-time editing** - Immediate audio feedback
- **Filter control** - Full SID filter support (LP/BP/HP)
- **16 FX slots** - Store multiple effects
- **Hex-based interface** - Direct register value editing
- **File I/O** - Save/load effect banks to disk

-----

## Data Structure

### FX Slot Format (48 bytes per effect)

```
VOICE 1: (14 bytes)
  $00: Waveform ($10=TRI $20=SAW $40=PUL $80=NOI, OR together)
  $01: Attack/Decay (hi-nibble=Attack, lo-nibble=Decay)
  $02: Sustain/Release (hi-nibble=Sustain, lo-nibble=Release)
  $03: Start Frequency Lo
  $04: Start Frequency Hi
  $05: End Frequency Lo (for sweep)
  $06: End Frequency Hi
  $07: Pulse Width Lo
  $08: Pulse Width Hi
  $09: Voice Enable Flag ($00=OFF, $01=ON)

VOICE 2: (14 bytes)
  $0A-$17: Same structure as Voice 1

VOICE 3: (14 bytes)
  $18-$25: Same structure as Voice 1

GLOBAL SETTINGS: (6 bytes)
  $26: Duration in frames
  $27: Filter Cutoff Lo
  $28: Filter Cutoff Hi
  $29: Filter Resonance/Routing
       Bits 0-2: Voice routing (bit 0=V1, bit 1=V2, bit 2=V3)
       Bits 4-7: Resonance (0-F)
  $2A: Filter Mode
       $10=LP (Low Pass)
       $20=BP (Band Pass)
       $40=HP (High Pass)
       $00=OFF
  $2B: Master Volume (0-F)

PADDING: 4 bytes (for 48-byte alignment)
  $2C-$2F: Reserved/unused
```

### Memory Map

```
$0800-$2FFF: Main program code (~10KB)
$3000-$32FF: FX data bank (16 slots × 48 bytes = 768 bytes)
$3300-$33FF: Working variables & current FX playback state
$0400-$07E7: Screen memory (default)
$D400-$D7FF: SID chip registers
$D012:       Raster line register (for IRQ)
$FFFE-$FFFF: IRQ vector
```

-----

## Player Routine Specification

### Raster IRQ Player (~200-250 bytes)

**Trigger**: Bottom of screen (raster line $FF or configurable)

**Functionality**:

1. Save/restore registers (A, X, Y, Status)
1. Check if FX is active
1. Update frame counter
1. For each enabled voice (1-3):
- Calculate current frequency (interpolate start→end)
- Write frequency to SID ($D400/$D407/$D40E)
- Update pulse width ($D402/$D409/$D410)
- Set waveform + gate ($D404/$D40B/$D412)
1. Update filter settings:
- Cutoff frequency ($D415-$D416)
- Resonance/routing ($D417)
- Filter mode ($D418)
1. Update volume ($D418 lo-nibble)
1. Decrement duration counter
1. If duration == 0: Release all voices, mark FX as inactive
1. Acknowledge IRQ ($D019)
1. Restore registers and RTI

**API Functions**:

```c
void sid_init();              // Initialize IRQ and SID
void sid_play_fx(byte slot);  // Trigger FX from slot 0-15
void sid_stop();              // Stop current FX immediately
byte sid_is_playing();        // Returns 1 if FX active, 0 if idle
```

-----

## Development Phases

### Phase 1: Raster IRQ Player (3-voice) ✅

**Goal**: Core playback engine that can trigger and play 3-voice FX

**Deliverables**:

- `sid-player.kc` - IRQ handler and playback code
- `sid-data.h` - Data structure definitions
- Hardcoded test effect (explosion sound)
- Functional raster interrupt setup

**Testing**: Simple main loop that triggers test FX with spacebar

**Status**: ✅ COMPLETE

-----

### Phase 2: Data Structure & Test FX ✅

**Goal**: Finalize FX data format and create diverse test sounds

**Deliverables**:

- Complete 48-byte FX structure
- 8 hardcoded test effects:
1. Laser zap (saw + sweep)
1. Explosion (noise + pulse + filter)
1. Coin pickup (triangle + quick attack)
1. Jump sound (pulse + pitch bend)
1. Power-up (3-voice chord + filter sweep)
1. Hit/Damage (noise + thud)
1. Menu beep (short pulse)
1. Door (mechanical noise)

**Testing**: Verify all test FX sound good and play correctly

**Status**: ✅ COMPLETE

-----

### Phase 3: Editor UI - Screen Layout

**Goal**: Draw complete interface with all parameter displays

**Deliverables**:

- `editor-ui.kc` - Screen rendering functions
- Petscii border graphics
- Hex number formatting functions
- Parameter label printing

**Testing**: Static display showing all 18 parameters

**Status**: ⏳ PLANNED

-----

### Phase 4: Editor Input System

**Goal**: Keyboard navigation and parameter editing

**Deliverables**:

- `editor-input.kc` - Keyboard handling
- Cursor navigation (18 parameter fields)
- Hex increment/decrement
- Direct hex entry
- Voice enable toggle

**Testing**: Navigate all fields, edit values (no sound yet)

**Status**: ⏳ PLANNED

-----

### Phase 5: Real-time Editing

**Goal**: Connect UI to player for immediate audio feedback

**Deliverables**:

- Live parameter updates to SID (when not playing)
- F1 test key integration
- Visual playback indicator
- Duration countdown display

**Testing**: Edit parameters and hear changes immediately

**Status**: ⏳ PLANNED

-----

### Phase 6: Multi-slot & File I/O

**Goal**: Full 16-slot bank management and disk operations

**Deliverables**:

- `fileio.kc` - Save/load functions
- Slot switching (←/→ keys)
- Copy/paste buffer
- Clear/reset function
- Modified slot indicator

**Testing**: Save bank to disk, load it back, verify integrity

**Status**: ⏳ PLANNED

-----

## File Format

### Disk File Structure (.SFX extension)

```
Offset  Size  Description
------  ----  -----------
$0000   6     Header: "SIDFX" (ASCII)
$0006   1     Version byte ($01)
$0007   1     Number of slots ($10 = 16)
$0008   768   FX data (16 × 48 bytes)
$0308   1     Checksum (XOR of all data bytes $0008-$0307)
------
Total: 777 bytes
```

-----

## Future Enhancements (Post-MVP)

1. **Ring modulation** - V3 modulate V1 option
1. **Hard sync** - V3 sync V1 option
1. **Visualizer** - Waveform/spectrum display
1. **Undo/Redo** - Edit history
1. **MIDI input** - Trigger from keyboard
1. **Pattern sequencer** - Chain multiple FX
1. **Export to ASM** - Generate player code for other assemblers
1. **Preset library** - Built-in FX collection

-----

## Build Instructions

### Compilation

```bash
# Using KickC command line
kickc -t c64basic src/main.kc -o build/sidfx.prg

# Or with Makefile
make all
```

### Testing in VICE

```bash
# Start VICE emulator with auto-load
x64 build/sidfx.prg

# Or load manually in VICE
LOAD"SIDFX.PRG",8,1
RUN
```

-----

**Document Version**: 1.0
**Last Updated**: 2026-01-12
**Status**: Phase 1-2 Complete, Phase 3-6 Planned
