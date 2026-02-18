# 🧊 Voxel Engine Library (C)

A high-performance, modular C library designed for generating, processing, and simulating physics within a 3D voxel environment. The project features a custom **bit-packed RLE compression algorithm**, a **solid-body gravity engine**, and a **Python-based 3D visualizer**.

---

## 📊 Simulation Preview: Gravity in Action
The sphere identifies as a solid body and falls until it hits the stone platform.

| Initial Scene (`demo_input.in`) | Physics Result (`demo_output.out`) |
| :---: | :---: |
| ![Initial State](assets/input_preview.png) | ![Final State](assets/output_preview.png) |



---
## 🚀 Key Features

* **Custom Bit-Packed RLE:** Optimized compression that uses bitmasking to minimize storage for 3D grids.
* **Solid-Body Physics:** A gravity engine that identifies connected voxel components and simulates their fall until collision.
* **Geometric Generation:** Native support for rendering spheres, cuboids, and point-based blocks.
* **3D Visualization:** Seamless integration with a Matplotlib-based viewer to inspect chunks in real-time.
* **Memory Efficient:** Triple-pointer 3D array management with strict memory safety (Valgrind-verified).

---

## 💎 Bit-Packed Compression Logic (RLE)

The engine implements a hybrid 1-byte/2-byte Run-Length Encoding (RLE) scheme to maximize efficiency in environments with large empty spaces or solid clusters.



### Encoding Format:
* **Block ID (2 bits):** Supports 4 block types (Air, Grass, Wood, Stone).
* **Flag (1 bit):** `0` for Short Run (1 byte), `1` for Long Run (2 bytes).
* **Length (5 or 13 bits):**
    * **Short Run:** Stores lengths up to 31 blocks in the remaining 5 bits of the first byte.
    * **Long Run:** Combines 5 bits from the first byte and 8 bits from the second byte to store lengths up to 4095 blocks.

---

## 📚 Library API Reference

### 🏗️ Generation (`libchunk/chunk_gen.c`)
| Function | Description |
| :--- | :--- |
| `chunk_place_block` | Places a single block at specific $(x, y, z)$ coordinates. |
| `chunk_fill_cuboid` | Fills a rectangular volume defined by two corner points. |
| `chunk_fill_sphere` | Generates a 3D sphere with a specified radius and center. |

### 🧪 Processing (`libchunk/chunk_process.c`)
| Function | Description |
| :--- | :--- |
| `chunk_shell` | Creates an outer layer (shell) around a specific block type (e.g., adding grass over dirt). |
| `chunk_fill` | A 3D flood-fill algorithm for replacing connected components. |
| `chunk_fill_xz` | A specialized flood-fill restricted to a 2D horizontal plane. |

### 🌎 Physics & Transform (`libchunk/chunk_transform.c`)
| Function | Description |
| :--- | :--- |
| `chunk_rotate_y` | Rotates the entire 3D chunk $90^\circ$ around the Y-axis. |
| `chunk_apply_gravity` | Identifies disconnected bodies and simulates their fall until they hit a solid surface. It also trims empty vertical space. |

### 📦 Serialization (`libchunk/chunk_compress.c`)
| Function | Description |
| :--- | :--- |
| `chunk_encode` | Compresses the 3D grid into a bit-packed byte stream. |
| `chunk_decode` | Restores a compressed stream back into a 3D voxel array. |

---

## 🛠️ Usage & Workflow

### 1. Compilation
The project uses a structured `Makefile`. To compile the demo:
```bash
make
```
### 2. Running the Demo
The included `main.c` serves as a playground which demonstrates the physics engine, by applying the gravity function provided in the library. It generates a stone platform and a floating wooden sphere, then triggers the gravity simulation making the sphere fall on the platform.
```bash
./voxel_demo
```
This will generate two key files in the directory:
* `demo_input.in`: The initial scene with the suspended sphere
* `demo_output.out`: The final result where the sphere has fallend on the stone platform
### 3. 3D Visualization
To view the results in a 3D environment, use the provided helper script.
```bash
#View the initial scene
./view3d.sh demo_input.in

#View the physics simulation result
./view3d.sh demo_output.out
```

## ⚙️ Makefile Commands
The project includes a Makefile with the following rules:
* `make`: Compiles the core library and the demo executable
* `make visualize`: A single command that builds the project, runs the simulation and opens the 3D viewer for the final scenario
* `make clean`: Removes compiled object files, the main binary and any generated simulation data
* `make help`: Displays a menu of available commands and instructions
---
**Author:** [Stan Luis Mihai]  
**Course:** Developed for the **PCLP** (Computer Programming and Programming Languages) course.  

> [!NOTE]  
> The 3D visualization script (`view3d.py`) was provided as a support tool for the course and is not my original work. All library functions and core engine logic are implemented by me.