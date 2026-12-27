#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BMP_HEADER_SIZE 14

#define R5_MASK 0x0000f800
#define G6_MASK 0x000007e0
#define B5_MASK 0x0000001f

#define IS_LIT_END 1



typedef struct {
	unsigned int red : 5;
	unsigned int green : 6;
	unsigned int blue : 5;
} r5g6b5_t;



unsigned long big_to_little_endian(unsigned long number);

int main(int argc, char* argv[]) {
	if (argc < 4) {
		fprintf(stderr, "ERROR: args count.\n");
		return 1;
	}

	const char* path = argv[1];
	FILE* fd = fopen(path, "wb");
	if (!fd) {
		fprintf(stderr, "ERROR: opening %s.\n", path);
		return 2;
	}

	const unsigned long width = atol(argv[2]);
	const unsigned long height = atol(argv[3]);
	const unsigned long pixel_num = width * height;
	unsigned long r5g6b5_size = sizeof(r5g6b5_t);
	const unsigned long file_size = BMP_HEADER_SIZE + pixel_num * r5g6b5_size + 1;

	unsigned char* buffer = (unsigned char*)calloc(file_size, 1);
	if (!buffer) {	
		fprintf(stderr, "ERROR: allocation.\n");
		if (fclose(fd) < 0) {	
			fprintf(stderr, "ERROR: closing %s.\n", path);
			return 2;
		}
		return 3;
	}

	buffer[0] = 'B';
	buffer[1] = 'M';

	printf("buffer size is %lu bytes\n", sizeof(buffer));
	printf("file size is %lu bytes\n", file_size);

	if (IS_LIT_END) {
		buffer[2] = (file_size & 0x000000ff);
		buffer[3] = (file_size & 0x0000ff00) >> 8;
		buffer[4] = (file_size & 0x00ff0000) >> 16;
		buffer[5] = (file_size & 0xff000000) >> 24;
	} else {
		buffer[2] = (file_size & 0xff000000) >> 24;
		buffer[3] = (file_size & 0x00ff0000) >> 16;
		buffer[4] = (file_size & 0x0000ff00) >> 8;
		buffer[5] = (file_size & 0x000000ff);
	}

	printf("file size is 0x%lx bytes\n", file_size);
	printf("file size is 0x%lx             0x%lx              0x%lx              0x%lx bytes\n", (file_size & 0x000000ff), (file_size & 0x0000ff00) >> 8, (file_size & 0x00ff0000) >> 16, (file_size & 0xff000000) >> 24);
	printf("buffer[2] = 0x%lx, buffer[3] = 0x%lx, buffer[4] = 0x%lx, buffer[5] = 0x%lx\n\n", buffer[2], buffer[3], buffer[4], buffer[5]);

	// calloc set [6], [7], [8], [9] as 0

	unsigned long start_idx = 14;

	if (IS_LIT_END) {
		buffer[10] = (start_idx & 0x000000ff);
		buffer[11] = (start_idx & 0x0000ff00) >> 8;
		buffer[12] = (start_idx & 0x00ff0000) >> 16;
		buffer[13] = (start_idx & 0xff000000) >> 24;
	} else {
		buffer[10] = (file_size & 0xff000000) >> 24;
		buffer[11] = (file_size & 0x00ff0000) >> 16;
		buffer[12] = (file_size & 0x0000ff00) >> 8;
		buffer[13] = (file_size & 0x000000ff);
	}
	


	// RANDOM
	srand(time(NULL));

	for (unsigned long i = start_idx; i < file_size; i += r5g6b5_size) {
		unsigned long random_color = rand();
		printf("i = %lu\n", i);
		printf("random color is %lu\n", random_color);
		printf("random color is 0x%x\n", random_color);
		printf("SHOULD BE: buffer[%lu] = 0x%x\nbuffer[%lu] = 0x%x\nbuffer[%lu] = 0x%x\n\n", i, ((random_color & R5_MASK) >> 0), i + 5, ((random_color & G6_MASK) >> 0), i + 11, ((random_color & B5_MASK) >> 0));

		buffer[i] = ((random_color & R5_MASK) >> 0); // 5 bytes
		buffer[i + 5] = ((random_color & G6_MASK) >> 0); // 6 bytes
		buffer[i + 11] = ((random_color & B5_MASK) >> 0); // 5 bytes

		// buffer[i] = big_to_little_endian(random_color);
		printf("ACTUALLY:  buffer[%lu] = 0x%x\nbuffer[%lu] = 0x%x\nbuffer[%lu] = 0x%x\n\n", i, buffer[i], i + 5, buffer[i + 5], i + 11, buffer[i + 11]);
	}

	buffer[file_size] = '\0';

//	for (unsigned long i = 0; i < file_size; i += 2) {
//		printf("%u\n", buffer[i]);
//		printf("0x%x \n\n", buffer[i]);
//	}

	fprintf(fd, buffer);

	if (fclose(fd) < 0) {	
		fprintf(stderr, "ERROR: closing %s.\n", path);
		if (buffer) free(buffer);
		return 2;
	}

	if (buffer) free(buffer);
	return 0;
}

unsigned long big_to_little_endian(unsigned long number) {
	return ((number & 0x000000ff) << 24) | ((number & 0x0000ff00) << 8) | ((number & 0x00ff0000) >> 8) | ((number & 0xff000000) >> 24);
}

