# Makefile for SID FX Editor/Player
# Target: Commodore 64
# Compiler: KickC

# ============================================================================
# CONFIGURATION
# ============================================================================

# KickC compiler
KICKC = kickc

# Project directories
SRC_DIR = src
BUILD_DIR = build
DOCS_DIR = docs

# Source files
MAIN_SRC = $(SRC_DIR)/main.kc
OUTPUT_PRG = $(BUILD_DIR)/sidfx.prg

# KickC flags
KICKC_FLAGS = -t c64basic
KICKC_FLAGS += -O2
KICKC_FLAGS += -showmem

# VICE emulator (for testing)
VICE = x64

# ============================================================================
# TARGETS
# ============================================================================

.PHONY: all clean run test help

# Default target
all: $(OUTPUT_PRG)

# Compile the program
$(OUTPUT_PRG): $(MAIN_SRC) $(SRC_DIR)/sid-data.h $(SRC_DIR)/sid-player.kc $(SRC_DIR)/test-effects.kc
	@echo "Compiling SID FX Player..."
	@mkdir -p $(BUILD_DIR)
	$(KICKC) $(KICKC_FLAGS) $(MAIN_SRC) -o $(OUTPUT_PRG)
	@echo "Build complete: $(OUTPUT_PRG)"
	@echo ""
	@ls -lh $(OUTPUT_PRG)

# Clean build artifacts
clean:
	@echo "Cleaning build directory..."
	@rm -rf $(BUILD_DIR)
	@echo "Clean complete."

# Run in VICE emulator
run: $(OUTPUT_PRG)
	@echo "Starting VICE emulator..."
	$(VICE) $(OUTPUT_PRG)

# Run tests
test: $(OUTPUT_PRG)
	@echo "Running automated tests..."
	@echo "Note: Manual testing required for audio verification"
	@echo "Compile successful - manual test in VICE recommended"

# Show help
help:
	@echo "SID FX Editor/Player - Makefile"
	@echo ""
	@echo "Available targets:"
	@echo "  make all      - Build the program (default)"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make run      - Build and run in VICE emulator"
	@echo "  make test     - Run tests (manual verification required)"
	@echo "  make help     - Show this help message"
	@echo ""
	@echo "Requirements:"
	@echo "  - KickC compiler (https://gitlab.com/camelot/kickc)"
	@echo "  - VICE emulator (for testing)"
	@echo ""
	@echo "Output:"
	@echo "  $(OUTPUT_PRG)"
	@echo ""

# ============================================================================
# ADDITIONAL TARGETS
# ============================================================================

# Show compiler version
version:
	@echo "KickC compiler version:"
	@$(KICKC) -version || echo "KickC not found in PATH"

# Create disk image (requires c1541 tool from VICE)
disk: $(OUTPUT_PRG)
	@echo "Creating D64 disk image..."
	@mkdir -p $(BUILD_DIR)
	c1541 -format "sidfx,00" d64 $(BUILD_DIR)/sidfx.d64
	c1541 $(BUILD_DIR)/sidfx.d64 -write $(OUTPUT_PRG) sidfx
	@echo "Disk image created: $(BUILD_DIR)/sidfx.d64"

# Generate assembly listing (for debugging)
asm: $(MAIN_SRC)
	@echo "Generating assembly listing..."
	@mkdir -p $(BUILD_DIR)
	$(KICKC) $(KICKC_FLAGS) -Oasm $(MAIN_SRC) -o $(BUILD_DIR)/sidfx.asm
	@echo "Assembly listing: $(BUILD_DIR)/sidfx.asm"
