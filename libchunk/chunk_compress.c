#include "chunk.h"
#include <stdlib.h>

enum {
    RLE_MAX_RUN = 4095,
    RLE_SHORT_RUN_LIMIT = 32,
    RLE_FLAG_LONG = 1,
    RLE_FLAG_SHORT = 0,
    RLE_BYTE_LEN = 8
};

enum {
    SHIFT_BLOCK_ID = 6,
    SHIFT_RLE_FLAG = 5,
    MASK_LENGTH_5B = 0x1F,
    MASK_LENGTH_8B = 0xFF,
    MASK_BLOCK_ID = 0x03
};

static unsigned char get_block_id(char block) {
    if (block == BLOCK_GRASS) return 1;
    if (block == BLOCK_WOOD)  return 2;
    if (block == BLOCK_STONE) return 3;
    return 0;
}

static int pack_run(unsigned char *buffer, char block, int run_len) {
    unsigned char id = get_block_id(block);
    if (run_len < RLE_SHORT_RUN_LIMIT) {
        buffer[0] = (id << SHIFT_BLOCK_ID) |
                    (RLE_FLAG_SHORT << SHIFT_RLE_FLAG) |
                    (run_len & MASK_LENGTH_5B);
        return 1;
    } else {
        buffer[0] = (id << SHIFT_BLOCK_ID) |
                    (RLE_FLAG_LONG << SHIFT_RLE_FLAG) |
                    ((run_len >> RLE_BYTE_LEN) & MASK_LENGTH_5B);
        buffer[1] = run_len & MASK_LENGTH_8B;
        return 2;
    }
}

unsigned char *chunk_encode(char ***chunk, int width, int height, int depth, int *length) {
    int total_voxels = width * height * depth;
    char *flat = malloc(total_voxels * sizeof(char));
    unsigned char *temp_out = malloc(total_voxels * 2 * sizeof(unsigned char));
    if (!flat || !temp_out) return NULL;
    int n = 0;
    for (int y = 0; y < height; y++)
        for (int z = 0; z < depth; z++)
            for (int x = 0; x < width; x++)
                flat[n++] = chunk[x][y][z];
    int out_idx = 0;
    for (int i = 0; i < total_voxels; ) {
        char current_block = flat[i];
        int run_len = 0;
        while (i < total_voxels && flat[i] == current_block && run_len < RLE_MAX_RUN) {
            run_len++;
            i++;
        }
        out_idx += pack_run(&temp_out[out_idx], current_block, run_len);
    }
    unsigned char *final_out = malloc(out_idx * sizeof(unsigned char));
    if (final_out) {
        for (int i = 0; i < out_idx; i++) final_out[i] = temp_out[i];
    }
    free(flat);
    free(temp_out);
    *length = out_idx;
    return final_out;
}

char ***chunk_decode(unsigned char *code, int width, int height, int depth) {
    int total_voxels = width * height * depth;
    char *flat_vector = malloc(total_voxels * sizeof(char));
    if (!flat_vector) return NULL;
    const char block_types[] = {BLOCK_AIR, BLOCK_GRASS, BLOCK_WOOD, BLOCK_STONE};
    int flat_idx = 0;
    int code_idx = 0;
    while (flat_idx < total_voxels) {
        unsigned char current_byte = code[code_idx++];
        int block_id = (current_byte >> SHIFT_BLOCK_ID) & MASK_BLOCK_ID;
        int is_long = (current_byte >> SHIFT_RLE_FLAG) & 1;
        int run_len = 0;
        if (is_long == RLE_FLAG_LONG) {
            run_len = ((current_byte & MASK_LENGTH_5B) << RLE_BYTE_LEN) | code[code_idx++];
        } else {
            run_len = current_byte & MASK_LENGTH_5B;
        }
        char block_type = block_types[block_id];
        for (int i = 0; i < run_len && flat_idx < total_voxels; i++) {
            flat_vector[flat_idx++] = block_type;
        }
    }
    char ***chunk = malloc(width * sizeof(char **));
    for (int i = 0; i < width; i++) {
        chunk[i] = malloc(height * sizeof(char *));
        for (int j = 0; j < height; j++) {
            chunk[i][j] = malloc(depth * sizeof(char));
        }
    }
    int n = 0;
    for (int y = 0; y < height; y++) {
        for (int z = 0; z < depth; z++) {
            for (int x = 0; x < width; x++) {
                chunk[x][y][z] = flat_vector[n++];
            }
        }
    }
    free(flat_vector);
    return chunk;
}
