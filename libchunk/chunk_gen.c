#include "chunk.h"
#include <math.h>

static int is_in_bounds(int x, int y, int z, int width,
    int height, int depth) {
    return (0 <= x && x <= width - 1 &&
            0 <= y && y <= height - 1 &&
            0 <= z && z <= depth - 1);
    }
char ***chunk_place_block(
    char ***chunk, int width, int height, int depth,
    int x, int y, int z, char block) {
    if (is_in_bounds(x, y, z, width, height, depth))
        chunk[x][y][z] = block;
    return chunk;
}

char ***chunk_fill_cuboid(
    char ***chunk, int width, int height, int depth,
    int x0, int y0, int z0, int x1, int y1, int z1, char block) {
    int i = 1, j = 1, k = 1;
    int start_x = (x0 < x1 ? x0 : x1);
    int end_x = (x0 < x1 ? x1 : x0);
    int start_y = (y0 < y1 ? y0 : y1);
    int end_y = (y0 < y1 ? y1 : y0);
    int start_z = (z0 < z1 ? z0 : z1);
    int end_z = (z0 < z1 ? z1 : z0);
    for (i = start_x; i <= end_x; i++)
        for (j = start_y; j <= end_y; j++)
            for (k = start_z; k <= end_z; k++)
                if (is_in_bounds(i, j, k, width, height, depth))
                    chunk[i][j][k] = block;
    return chunk;
}

char ***chunk_fill_sphere(
    char ***chunk, int width, int height, int depth,
    int x, int y, int z, double radius, char block) {
    int i = 0, j = 0, k = 0;
    double distance_sq = 1;
    double radius_sq = radius * radius;
    for (i = 0; i < width; i++)
        for (j = 0; j < height; j++)
            for (k = 0; k < depth; k++) {
                distance_sq =
                (x - i) * (x - i)
                + (y - j) * (y - j)
                + (z - k) * (z - k);
                if (distance_sq < radius_sq)
                    chunk[i][j][k] = block;
            }
    return chunk;
}
