#include "chunk.h"

enum {
    TEMP_SHELL = 5,
    TEMP_FILL = 6,
    TEMP_FILL_XZ = 7
};

static int is_in_bounds(int x, int y, int z, int w, int h, int d) {
    return (x >= 0 && x < w && y >= 0 && y < h && z >= 0 && z < d);
}

static int my_abs(int n) {
    return (n < 0) ? -n : n;
}

char ***chunk_shell(char ***chunk, int width, int height, int depth,
                    char target_block, char shell_block) {
    int i = 0, j = 0, k = 0;

    for (i = 0; i < width; i++) {
        for (j = 0; j < height; j++) {
            for (k = 0; k < depth; k++) {
                if (chunk[i][j][k] == target_block) {
                    for (int dx = -1; dx <= 1; dx++) {
                        for (int dy = -1; dy <= 1; dy++) {
                            for (int dz = -1; dz <= 1; dz++) {
                                if (dx == 0 && dy == 0 && dz == 0) continue;
                                if (my_abs(dx) + my_abs(dy) + my_abs(dz) == 3) continue;
                                int neighbour_x = i + dx;
                                int neighbour_y = j + dy;
                                int neighbour_z = k + dz;

                                if (is_in_bounds(neighbour_x, neighbour_y, neighbour_z,
                                    width, height, depth) &&
                                    chunk[neighbour_x][neighbour_y][neighbour_z] != target_block) {
                                    chunk[neighbour_x][neighbour_y][neighbour_z] = TEMP_SHELL;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    for (i = 0; i < width; i++)
        for (j = 0; j < height; j++)
            for (k = 0; k < depth; k++)
                if (chunk[i][j][k] == TEMP_SHELL)
                    chunk[i][j][k] = shell_block;
    return chunk;
}

char ***chunk_fill_xz(
    char ***chunk, int width, int height, int depth,
    int x, int y, int z, char block) {
    char reference_block = chunk[x][y][z];
    chunk[x][y][z] = TEMP_FILL_XZ;
    int changed = 1, i = 0, k = 0;
    while (changed) {
        changed = 0;
        for (i = 0; i < width; i++)
            for (k = 0; k < depth; k++) {
                if (chunk[i][y][k] == TEMP_FILL_XZ) {
                    for (int dx = -1; dx <= 1; dx++)
                        for (int dz = -1; dz <= 1; dz++) {
                            if (dx == 0 && dz == 0) continue;
                            if (my_abs(dx) + my_abs(dz) != 1) continue;
                            int neighbour_x = i + dx;
                            int neighbour_z = k + dz;
                            if (is_in_bounds(neighbour_x, y, neighbour_z, width, height, depth)
                            && chunk[neighbour_x][y][neighbour_z] == reference_block) {
                                chunk[neighbour_x][y][neighbour_z] = TEMP_FILL_XZ;
                                changed = 1;
                            }
                        }
                }
            }
    }
    for (i = 0; i < width; i++)
        for (k = 0; k < depth; k++)
            if (chunk[i][y][k] == TEMP_FILL_XZ)
                chunk[i][y][k] = block;
    return chunk;
}

char ***chunk_fill(
    char ***chunk, int width, int height, int depth,
    int x, int y, int z, char block) {
    char reference_block = chunk[x][y][z];
    int i = 0, j = 0, k = 0, changed = 1;
    chunk[x][y][z] = TEMP_FILL;
    while (changed == 1) {
        changed = 0;
        for (i = 0; i < width; i++)
            for (j = 0; j < height; j++)
                for (k = 0; k < depth; k++) {
                    if (chunk[i][j][k] == TEMP_FILL) {
                        if (i >= 1 && chunk[i - 1][j][k] == reference_block) {
                            changed = 1;
                            chunk[i - 1][j][k] = TEMP_FILL;
                        }
                        if (k >= 1 && chunk[i][j][k - 1] == reference_block) {
                            changed = 1;
                            chunk[i][j][k - 1] = TEMP_FILL;
                        }
                        if (i < width - 1 && chunk[i + 1][j][k] == reference_block) {
                            changed = 1;
                            chunk[i + 1][j][k] = TEMP_FILL;
                        }
                        if (k < depth - 1 && chunk[i][j][k + 1] == reference_block) {
                            changed = 1;
                            chunk[i][j][k + 1] = TEMP_FILL;
                        }
                        if (j < height - 1 && chunk[i][j + 1][k] == reference_block) {
                            changed = 1;
                            chunk[i][j + 1][k] = TEMP_FILL;
                        }
                        if (j >= 1 && chunk[i][j - 1][k] == reference_block) {
                            changed = 1;
                            chunk[i][j - 1][k] = TEMP_FILL;
                        }
                    }
                }
    }
    for (i = 0; i < width; i++)
        for (j = 0; j < height; j++)
            for (k = 0; k < depth; k++)
                if (chunk[i][j][k] == TEMP_FILL)
                    chunk[i][j][k] = block;
    return chunk;
}
