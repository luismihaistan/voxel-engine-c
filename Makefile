CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -I./libchunk
LDFLAGS = -lm

SRCS    = $(wildcard libchunk/*.c) src/main.c
TARGET  = voxel_demo

.PHONY: all clean visualize help

all: $(TARGET)

$(TARGET): $(SRCS)
	@echo "[Build] Compiling voxel engine..."
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)
	@echo "[Build] Done! Executable created: $(TARGET)"

visualize: $(TARGET)
	@echo "[Running] Generating demo data..."
	./$(TARGET)
	@echo "[Visualize] Opening 3D viewer with demo_output.out..."
	./view3d.sh demo_output.out

clean:
	@echo "[Clean] Removing binaries and data files..."
	rm -f $(TARGET) *.in *.out
	@echo "[Clean] Workspace is tidy."

help:
	@echo "Voxel Engine Build System"
	@echo "-------------------------"
	@echo "Usage:"
	@echo "  make           - Build the voxel demo executable"
	@echo "  make visualize - Run simulation and open 3D viewer"
	@echo "  make clean     - Remove compiled files and .in/.out data"
	@echo "  make help      - Show this help message"