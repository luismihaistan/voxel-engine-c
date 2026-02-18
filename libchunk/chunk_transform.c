#include "chunk.h"
#include <stdlib.h>
#include <stdio.h>

enum {
    MARKER_ACTIVE = 10,
    MARKER_TEMP = 11
};

char ***chunk_rotate_y(
    char ***chunk, int width, int height, int depth) {
    char ***new_chunk = NULL;
    int i = 0, j = 0, k = 0;
    new_chunk = malloc(depth * sizeof(char **));
    for (i = 0; i < depth; i++)
        new_chunk[i] = malloc(height * sizeof(char *));
    for (i = 0; i < depth; i++)
        for (j = 0; j < height; j++)
            new_chunk[i][j] = malloc(width * sizeof(char));
    for (j = 0; j < height; j++) {
        for (i = 0; i < depth; i++)
            for (k = 0; k < width; k++)
                new_chunk[i][j][k] = chunk[k][j][depth - 1 - i];
    }
    for (i = 0; i < width; i++)
        for (j = 0; j < height; j++)
            free(chunk[i][j]);
    for (i = 0; i < width; i++)
        free(chunk[i]);
    free(chunk);
    return new_chunk;
}

char ***chunk_apply_gravity(
    char ***chunk, int width, int height, int depth, int *new_height) {
    int i = 0, j = height - 1, k = 0, x_scan = 0, y_scan = 0, z_scan = 0, found_top = 0;
    int changed = 1, can_fall = 0, height_original = height;
    int is_expanding = 1;
    char block = 0;
    char ***new_chunk = NULL;
    char ***chunk_aux = NULL;
    while (found_top == 0 && j >= 0) {
        for (i = 0; i < width; i++)
            for (k = 0; k < depth; k++)
                if (chunk[i][j][k] != BLOCK_AIR)
                    found_top = 1;
        j--;
    }
    height = j + 2;
    while (changed == 1) {
        changed = 0;
        for (j = height - 1; j >= 1; j--)
            for (i = 0; i < width; i++)
                for (k = 0; k < depth; k++)
                    if (chunk[i][j][k] != BLOCK_AIR) {
                        block = chunk[i][j][k];
                        chunk_fill(chunk, width, height, depth, i, j, k, MARKER_ACTIVE);
                        can_fall = 1;
                        for (x_scan = 0; x_scan < width && can_fall == 1; x_scan++)
                            for (y_scan = 0; y_scan < height && can_fall == 1; y_scan++)
                                for (z_scan = 0; z_scan < depth && can_fall == 1; z_scan++)
                                    if ((y_scan >= 1 && chunk[x_scan][y_scan][z_scan] == MARKER_ACTIVE
                                        && chunk[x_scan][y_scan - 1][z_scan] != BLOCK_AIR
                                    && chunk[x_scan][y_scan - 1][z_scan] != MARKER_ACTIVE)
                                    || (chunk[x_scan][y_scan][z_scan] == MARKER_ACTIVE && y_scan == 0))
                                        can_fall = 0;
                        if (can_fall == 1) {
                            for (x_scan = 0; x_scan < width; x_scan++)
                                for (y_scan = 0; y_scan <= height - 2; y_scan++)
                                    for (z_scan = 0; z_scan < depth; z_scan++)
                                        if (chunk[x_scan][y_scan + 1][z_scan] == MARKER_ACTIVE) {
                                            chunk[x_scan][y_scan][z_scan] = chunk[x_scan][y_scan + 1][z_scan];
                                            if (y_scan + 1 == height - 1
                                            || ((y_scan + 2) < height
                                            && chunk[x_scan][y_scan + 2][z_scan] != MARKER_ACTIVE))
                                                chunk[x_scan][y_scan + 1][z_scan] = BLOCK_AIR;
                                        }
                            changed = 1;
                            for (x_scan = 0; x_scan < width; x_scan++)
                                for (y_scan = 0; y_scan < height; y_scan++)
                                    for (z_scan = 0; z_scan < depth; z_scan++)
                                        if (chunk[x_scan][y_scan][z_scan] == MARKER_ACTIVE)
                                            chunk[x_scan][y_scan][z_scan] = block;
                        } else {
                            for (x_scan = 0; x_scan < width; x_scan++)
                                for (y_scan = 0; y_scan < height; y_scan++)
                                    for (z_scan = 0; z_scan < depth; z_scan++)
                                        if (chunk[x_scan][y_scan][z_scan] == MARKER_ACTIVE)
                                            chunk[x_scan][y_scan][z_scan] = block;
                        }
                    }
    }
    changed = 1;
    chunk_aux = malloc(width * sizeof(char **));
    for (i = 0; i < width; i++)
        chunk_aux[i] = malloc(height * sizeof(char *));
    for (i = 0; i < width; i++)
        for (j = 0; j < height; j++)
            chunk_aux[i][j] = malloc(depth * sizeof(char));
    for (i = 0; i < width; i++)
        for (j = 0; j < height; j++)
            for (k = 0; k < depth; k++)
                chunk_aux[i][j][k] = chunk[i][j][k];
    while (changed == 1) {
        changed = 0;
        for (j = height - 1; j >= 1; j--)
            for (i = 0; i < width; i++)
                for (k = 0; k < depth; k++)
                    if (chunk[i][j][k] != BLOCK_AIR) {
                        chunk[i][j][k] = MARKER_TEMP;
                        is_expanding = 1;
                        while (is_expanding == 1) {
                            is_expanding = 0;
                            for (x_scan = 0; x_scan < width; x_scan++)
                                for (y_scan = 0; y_scan < height; y_scan++)
                                    for (z_scan = 0; z_scan < depth; z_scan++) {
                                        if (chunk[x_scan][y_scan][z_scan] == MARKER_TEMP) {
                                            if (x_scan >= 1 && chunk[x_scan - 1][y_scan][z_scan] != BLOCK_AIR
                                            && chunk[x_scan - 1][y_scan][z_scan] != MARKER_TEMP) {
                                                is_expanding = 1;
                                                chunk[x_scan - 1][y_scan][z_scan] = MARKER_TEMP;
                                            }
                                            if (z_scan >= 1 && chunk[x_scan][y_scan][z_scan - 1] != BLOCK_AIR
                                            && chunk[x_scan][y_scan][z_scan - 1] != MARKER_TEMP) {
                                                is_expanding = 1;
                                                chunk[x_scan][y_scan][z_scan - 1] = MARKER_TEMP;
                                            }
                                            if (x_scan < width - 1 && chunk[x_scan + 1][y_scan][z_scan] != BLOCK_AIR
                                            && chunk[x_scan + 1][y_scan][z_scan] != MARKER_TEMP) {
                                                is_expanding = 1;
                                                chunk[x_scan + 1][y_scan][z_scan] = MARKER_TEMP;
                                            }
                                            if (z_scan < depth - 1 && chunk[x_scan][y_scan][z_scan + 1] != BLOCK_AIR
                                            && chunk[x_scan][y_scan][z_scan + 1] != MARKER_TEMP) {
                                                is_expanding = 1;
                                                chunk[x_scan][y_scan][z_scan + 1] = MARKER_TEMP;
                                            }
                                            if (y_scan < height - 1 && chunk[x_scan][y_scan + 1][z_scan] != BLOCK_AIR
                                            && chunk[x_scan][y_scan + 1][z_scan] != MARKER_TEMP) {
                                                is_expanding = 1;
                                                chunk[x_scan][y_scan + 1][z_scan] = MARKER_TEMP;
                                            }
                                            if (y_scan >= 1 && chunk[x_scan][y_scan - 1][z_scan] != BLOCK_AIR
                                            && chunk[x_scan][y_scan - 1][z_scan] != MARKER_TEMP) {
                                                is_expanding = 1;
                                                chunk[x_scan][y_scan - 1][z_scan] = MARKER_TEMP;
                                            }
                                        }
                                    }
                        }
                        for (x_scan = 0; x_scan < width; x_scan++)
                            for (y_scan = 0; y_scan < height; y_scan++)
                                for (z_scan = 0; z_scan < depth; z_scan++)
                                    if (chunk[x_scan][y_scan][z_scan] == MARKER_TEMP)
                                        chunk[x_scan][y_scan][z_scan] = MARKER_ACTIVE;
                        can_fall = 1;
                        for (x_scan = 0; x_scan < width && can_fall == 1; x_scan++)
                            for (y_scan = 0; y_scan < height && can_fall == 1; y_scan++)
                                for (z_scan = 0; z_scan < depth && can_fall == 1; z_scan++)
                                    if (chunk[x_scan][y_scan][z_scan] == MARKER_ACTIVE && y_scan == 0)
                                        can_fall = 0;
                        if (can_fall == 1) {
                            for (x_scan = 0; x_scan < width; x_scan++)
                                for (y_scan = 0; y_scan <= height - 2; y_scan++)
                                    for (z_scan = 0; z_scan < depth; z_scan++)
                                        if (chunk[x_scan][y_scan + 1][z_scan] == MARKER_ACTIVE) {
                                            chunk[x_scan][y_scan][z_scan] = chunk[x_scan][y_scan + 1][z_scan];
                                            chunk_aux[x_scan][y_scan][z_scan] = chunk_aux[x_scan][y_scan + 1][z_scan];
                                            if (y_scan + 1 == height - 1
                                            || ((y_scan + 2) < height
                                            && chunk[x_scan][y_scan + 2][z_scan] == BLOCK_AIR)) {
                                                chunk[x_scan][y_scan + 1][z_scan] = BLOCK_AIR;
                                                chunk_aux[x_scan][y_scan + 1][z_scan] = BLOCK_AIR;
                                            }
                                        }
                            changed = 1;
                            for (x_scan = 0; x_scan < width; x_scan++)
                                for (y_scan = 0; y_scan < height; y_scan++)
                                    for (z_scan = 0; z_scan < depth; z_scan++)
                                        if (chunk[x_scan][y_scan][z_scan] == MARKER_ACTIVE)
                                            chunk[x_scan][y_scan][z_scan] = chunk_aux[x_scan][y_scan][z_scan];
                        } else {
                            for (x_scan = 0; x_scan < width; x_scan++)
                                for (y_scan = 0; y_scan < height; y_scan++)
                                    for (z_scan = 0; z_scan < depth; z_scan++)
                                        if (chunk[x_scan][y_scan][z_scan] == MARKER_ACTIVE)
                                            chunk[x_scan][y_scan][z_scan] = chunk_aux[x_scan][y_scan][z_scan];
                        }
                    }
    }
    for (i = 0; i < width; i++)
        for (j = 0; j < height; j++)
            free(chunk_aux[i][j]);
    for (i = 0; i < width; i++)
        free(chunk_aux[i]);
    free(chunk_aux);
    found_top = 0;
    j = height - 1;
    while (found_top == 0) {
        for (i = 0; i < width; i++)
            for (k = 0; k < depth; k++)
                if (chunk[i][j][k] != BLOCK_AIR)
                    found_top = 1;
        j--;
    }
    height = j + 2;
    new_chunk = malloc(width * sizeof(char **));
    for (i = 0; i < width; i++)
        new_chunk[i] = malloc(height * sizeof(char *));
    for (i = 0; i < width; i++)
        for (j = 0; j < height; j++)
            new_chunk[i][j] = malloc(depth * sizeof(char));
    for (i = 0; i < width; i++)
        for (j = 0; j < height; j++)
            for (k = 0; k < depth; k++)
                new_chunk[i][j][k] = chunk[i][j][k];
    for (i = 0; i < width; i++)
        for (j = 0; j < height_original; j++)
            free(chunk[i][j]);
    for (i = 0; i < width; i++)
        free(chunk[i]);
    free(chunk);
    *new_height = height;
    return new_chunk;
}
