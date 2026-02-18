#include <stdio.h>
#include <stdlib.h>
#include "../libchunk/chunk.h"

#define LOG(...) fprintf(stderr, __VA_ARGS__)

/**
 * Saves a 3D chunk to a specific text file.
 * Format is compatible with the Python 3D viewer.
 */
void save_chunk_to_file(const char *filename, char ***chunk, int width, int height, int depth)
{
    FILE *file = fopen(filename, "w");
    if (!file)
    {
        LOG("[Error] Failed to open %s for writing.\n", filename);
        return;
    }

    fprintf(file, "%d\n%d\n%d\n", width, height, depth);
    for (int x = 0; x < width; x++)
    {
        for (int y = height - 1; y >= 0; y--)
        {
            for (int z = 0; z < depth; z++)
            {
                fprintf(file, "%d ", chunk[x][y][z]);
            }
            fprintf(file, "\n");
        }
        fprintf(file, "\n");
    }
    fclose(file);
    LOG("[System] Data successfully saved to: %s\n", filename);
}

/**
 * Explicit 3D allocation. Using calloc to ensure all blocks start as BLOCK_AIR (0).
 */
char ***allocate_chunk(int width, int height, int depth)
{
    char ***chunk = malloc(width * sizeof(char **));
    if (!chunk)
        return NULL;

    for (int x = 0; x < width; x++)
    {
        chunk[x] = malloc(height * sizeof(char *));
        for (int y = 0; y < height; y++)
        {
            chunk[x][y] = calloc(depth, sizeof(char));
        }
    }
    return chunk;
}

/**
 * Standard 3D deallocation.
 */
void free_chunk(char ***chunk, int width, int height)
{
    if (!chunk)
        return;
    for (int x = 0; x < width; x++)
    {
        for (int y = 0; y < height; y++)
        {
            free(chunk[x][y]);
        }
        free(chunk[x]);
    }
    free(chunk);
}

/**
 * Demo: Gravity Physics Simulation.
 * * This main function serves as a playground. Users can experiment with different
 * generation scenarios (spheres, cuboids) and apply any processing functions
 * from the library (gravity, rotations, shell, etc.).
 */
int main(void)
{
    int width = 16, height = 20, depth = 16;

    LOG("[Info] Initializing Voxel Engine Demo...\n");

    // 1. Allocation: You have to allocate the chunk first
    char ***chunk = allocate_chunk(width, height, depth);
    if (!chunk)
    {
        LOG("[Fatal] Out of memory!\n");
        return 1;
    }

    // 2. Generation (Input Scene)
    // Create a stone base and a floating wooden sphere for gravity demo
    chunk_fill_cuboid(chunk, width, height, depth, 0, 0, 0, 15, 2, 15, BLOCK_STONE);
    chunk_fill_sphere(chunk, width, height, depth, 8, 15, 8, 5.0, BLOCK_WOOD);

    // 3. Save Input State (The "Before" state)
    // We use .in to mark this as the starting data which we can visualize
    save_chunk_to_file("demo_input.in", chunk, width, height, depth);

    LOG("[Info] Running physics simulation (Gravity)...\n");

    // 4. Processing (The algorithm)
    int final_height;
    char ***processed_chunk = chunk_apply_gravity(chunk, width, height, depth, &final_height);

    // 5. Save Output State (The "After" state)
    // We use .out to mark this as the generated result which we can visualize
    if (processed_chunk)
    {
        save_chunk_to_file("demo_output.out", processed_chunk, width, final_height, depth);

        // Final cleanup
        free_chunk(processed_chunk, width, final_height);
        LOG("[Success] Demo completed. Check demo_input.in and demo_output.out\n");
    }
    else
    {
        LOG("[Error] Gravity simulation failed to return a valid chunk.\n");
    }

    return 0;
}