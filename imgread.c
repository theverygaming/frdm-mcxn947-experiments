// gcc imgread.c -o imgread && ./imgread flashdump.bin
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <inttypes.h>

void read_bytes(FILE *f, void *buf, size_t bytes) {
    size_t n_read = fread(buf, 1, bytes, f);
    if (n_read != bytes) {
        fprintf(stderr, "error: tried reading %zu bytes but got %zu\n", bytes, n_read);
        exit(1);
    }
}

void read_image(FILE *f) {
    uint32_t init_sp;
    uint32_t init_pc;
    read_bytes(f, &init_sp, sizeof(init_sp));
    read_bytes(f, &init_pc, sizeof(init_pc));
    printf("initial sp: 0x%" PRIx32 "\ninitial pc: 0x%" PRIx32 "\n", init_sp, init_pc);

    for (int i = 0; i < (24/4); i++) {
        uint32_t v;
        read_bytes(f, &v, sizeof(v));
        printf("vector %d: 0x%" PRIx32 "\n", i, v);
    }

    uint32_t image_len;
    read_bytes(f, &image_len, sizeof(image_len));
    printf("image length: %" PRIu32 "\n", image_len);

    uint32_t image_type;
    read_bytes(f, &image_type, sizeof(image_type));
    printf("image type: 0x%" PRIx32 "\n", image_type);
    switch (image_type & 0xFF) {
        case 0x0:
            printf("image type: plain (0x0)\n");
            break;
        case 0x2:
            printf("image type: plain with CRC (0x2)\n");
            break;
        case 0x4:
            printf("image type: signed (0x4)\n");
            break;
        case 0x5:
            printf("image type: plain with CRC (0x5)\n");
            break;
        case 0x6:
            printf("image type: plain with CRC (0x6)\n");
            break;
        default:
            printf("image type: unknown (0x%" PRIx32 ")\n", image_type & 0xFF);
    }
    if (image_type & (1 << 10)) {
        printf("image type includes image version: (0x%" PRIx32 ")\n", image_type >> 16);
    } else {
        printf("image type does not include image version\n");
    }
    if (image_type & (1 << 13)) {
        printf("image includes TZM preset data\n");
    } else {
        printf("image does not include TZM preset data\n");
    }

    uint32_t offset_to_extended_header;
    read_bytes(f, &offset_to_extended_header, sizeof(offset_to_extended_header));
    printf("offsetToExtendedHeader: 0x%" PRIx32 "\n", offset_to_extended_header);

    for (int i = 0; i < (8/4); i++) {
        uint32_t v;
        read_bytes(f, &v, sizeof(v));
        printf("vector %d: 0x%" PRIx32 "\n", i, v);
    }

    uint32_t image_execution_address;
    read_bytes(f, &image_execution_address, sizeof(image_execution_address));
    printf("imageExecutionAddress: 0x%" PRIx32 "\n", image_execution_address);

    for (int i = 0; i < (8/4); i++) {
        uint32_t v;
        read_bytes(f, &v, sizeof(v));
        printf("vector %d: 0x%" PRIx32 "\n", i, v);
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s <input file>\n", argv[0]);
    }
    FILE *fin = fopen(argv[1], "rb");
    printf("image 0:\n");
    read_image(fin);
    return 0;
}