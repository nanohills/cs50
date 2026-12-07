#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

const int BLOCK_SIZE = 512;

bool header_matches(uint8_t buffer[BLOCK_SIZE]);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage ./recover /path/to/file\n");
        return 1;
    }

    FILE* card;

    card = fopen(argv[1], "r");

    if (card == NULL) {
        fclose(card);
        printf("File could not be read.\n");
        return 1;
    }

    uint8_t *buffer = (uint8_t *)malloc(BLOCK_SIZE * sizeof(uint8_t));

    if (buffer == NULL) {
        return 1;
    }

    int files_found = 0;
    FILE *jpg = NULL;
    char filename[9];

    while (fread(buffer, 1, BLOCK_SIZE, card) == BLOCK_SIZE) {

        if (header_matches(buffer)) {

            // previous file was open
            if (jpg != NULL) {
                fclose(jpg);
                jpg = NULL;
            }

            if (files_found < 10) {
                sprintf(filename, "00%i.jpg", files_found);
            } else if (files_found < 100) {
                sprintf(filename, "0%i.jpg", files_found);
            } else {
                sprintf(filename, "%i.jpg", files_found);
            }

            jpg = fopen(filename, "w");
            if (jpg == NULL) return 1; // check

            files_found++;
        }


        if (jpg != NULL) fwrite(buffer, 1, BLOCK_SIZE, jpg);

    }


    fclose(jpg);
    fclose(card);
    free(buffer);

    // to prevent dangling pointer
    buffer = NULL;
    return 0;
}

bool header_matches(uint8_t buffer[BLOCK_SIZE]) {
    if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && buffer[3] >= 0xe0 && buffer[3] <= 0xef) {
        return true;
    }
    return false;
}
