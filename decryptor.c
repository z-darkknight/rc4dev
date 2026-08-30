#include <stdio.h>
#include <stdlib.h>

#define FILENAME "file.txt"

const unsigned char KEY[] = "Odinson";
#define KEY_LENGTH (sizeof(KEY) - 1)

void rc4(unsigned char *data, size_t length,
         const unsigned char *key, size_t key_length)
{
    unsigned char S[256];
    unsigned int i, j = 0;
    unsigned char temp;
    size_t n;

    for (i = 0; i < 256; i++)
        S[i] = (unsigned char)i;

    for (i = 0; i < 256; i++) {
        j = (j + S[i] + key[i % key_length]) % 256;

        temp = S[i];
        S[i] = S[j];
        S[j] = temp;
    }

    i = 0;
    j = 0;

    for (n = 0; n < length; n++) {
        i = (i + 1) % 256;
        j = (j + S[i]) % 256;

        temp = S[i];
        S[i] = S[j];
        S[j] = temp;

        data[n] ^= S[(S[i] + S[j]) % 256];
    }
}

int main(void)
{
    FILE *file;
    unsigned char *data;
    long file_size;

    file = fopen(FILENAME, "rb");

    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    rewind(file);

    data = malloc((size_t)file_size);

    fread(data, 1, (size_t)file_size, file);
    fclose(file);

    rc4(data, (size_t)file_size, KEY, KEY_LENGTH);

    file = fopen(FILENAME, "wb");
    fwrite(data, 1, (size_t)file_size, file);
    fclose(file);

    free(data);

    printf("Decryption successful!\n");

    return 0;
}
