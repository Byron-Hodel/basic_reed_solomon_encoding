#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef size_t usize;
typedef uintptr_t uintptr;

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;
typedef intptr_t intptr;

typedef i8 b8;
typedef i16 b16;
typedef i32 b32;

#define TRUE 1
#define FALSE 0

#define function static
#define global static

#define ASSERT(x) do { if (!(x)) __builtin_trap(); } while(0)

//global const u8 IRREDUCABLE = 0x1D; // NOTE(byron): this is the useful 8 bit version, the complete number is 0x11D
global const u8 GF_LOG2[256] = {
  0,255,1,25,2,50,26,198,3,223,51,238,27,104,199,75,
  4,100,224,14,52,141,239,129,28,193,105,248,200,8,76,113,
  5,138,101,47,225,36,15,33,53,147,142,218,240,18,130,69,
  29,181,194,125,106,39,249,185,201,154,9,120,77,228,114,166,
  6,191,139,98,102,221,48,253,226,152,37,179,16,145,34,136,
  54,208,148,206,143,150,219,189,241,210,19,92,131,56,70,64,
  30,66,182,163,195,72,126,110,107,58,40,84,250,133,186,61,
  202,94,155,159,10,21,121,43,78,212,229,172,115,243,167,87,
  7,112,192,247,140,128,99,13,103,74,222,237,49,197,254,24,
  227,165,153,119,38,184,180,124,17,68,146,217,35,32,137,46,
  55,63,209,91,149,188,207,205,144,135,151,178,220,252,190,97,
  242,86,211,171,20,42,93,158,132,60,57,83,71,109,65,162,
  31,45,67,216,183,123,164,118,196,23,73,236,127,12,111,246,
  108,161,59,82,41,157,85,170,251,96,134,177,187,204,62,90,
  203,89,95,176,156,169,160,81,11,245,22,235,122,117,44,215,
  79,174,213,233,230,231,173,232,116,214,244,234,168,80,88,175
};
global const u8 GF_ANTILOG2[256] = {
  1,2,4,8,16,32,64,128,29,58,116,232,205,135,19,38,
  76,152,45,90,180,117,234,201,143,3,6,12,24,48,96,192,
  157,39,78,156,37,74,148,53,106,212,181,119,238,193,159,35,
  70,140,5,10,20,40,80,160,93,186,105,210,185,111,222,161,
  95,190,97,194,153,47,94,188,101,202,137,15,30,60,120,240,
  253,231,211,187,107,214,177,127,254,225,223,163,91,182,113,226,
  217,175,67,134,17,34,68,136,13,26,52,104,208,189,103,206,
  129,31,62,124,248,237,199,147,59,118,236,197,151,51,102,204,
  133,23,46,92,184,109,218,169,79,158,33,66,132,21,42,84,
  168,77,154,41,82,164,85,170,73,146,57,114,228,213,183,115,
  230,209,191,99,198,145,63,126,252,229,215,179,123,246,241,255,
  227,219,171,75,150,49,98,196,149,55,110,220,165,87,174,65,
  130,25,50,100,200,141,7,14,28,56,112,224,221,167,83,166,
  81,162,89,178,121,242,249,239,195,155,43,86,172,69,138,9,
  18,36,72,144,61,122,244,245,247,243,251,235,203,139,11,22,
  44,88,176,125,250,233,207,131,27,54,108,216,173,71,142,1
};

function u8 gf_mul(u8 a, u8 b) {
	u8 result = 0;
	if (a != 0 && b != 0) {
		u8 log_a = GF_LOG2[a];
		u8 log_b = GF_LOG2[b];
		result = GF_ANTILOG2[((u16)log_a + (u16)log_b) % 255];
	}
	return result;
}

/*
function u8 tmp_gf_mul(u8 a, u8 b) {
	u8 result = 0;
	for (u8 s = b; s != 0; s >>= 1) {
		if ((s & 0x01) != 0) {
			result ^= a;
		}

		b32 reduce = (a & 0x80) != 0;
		a <<= 1;
		if (reduce) {
			a ^= IRREDUCABLE;
		}
	}
	return result;
}

function void print_log_and_antilogs() {
	u8 LOG[256] = {0};
	u8 ANTILOG[256] = {0};
	ANTILOG[0] = 1;

	u8 n = 2;
	for (i32 i = 1; i < 256; i += 1) {
		LOG[n] = i;
		ANTILOG[i] = n;
		n = tmp_gf_mul(n, 2);
	}

	printf("global const u8 GF_LOG2[256] = {\n");
	for (i32 i = 0; i < 256; i += 16) {
		printf("\t");
		for (i32 j = 0; j < 16; j += 1) {
			printf("%d,", LOG[i + j]);
		}
		printf("\n");
	}
	printf("};\n");

	printf("global const u8 GF_ANTILOG2[256] = {\n");
	for (i32 i = 0; i < 256; i += 16) {
		printf("\t");
		for (i32 j = 0; j < 16; j += 1) {
			printf("%d,", ANTILOG[i + j]);
		}
		printf("\n");
	}
	printf("};\n");
}
*/

// NOTE(byron): this encoding matches the first data symbol
// to the leading coefficient of the message polynomial.
// This is the opposite of normal reed solomon encoding, which matches the
// last data symbol to the leading coefficient.
function void rs_encode(u8 *codeword, i32 codeword_len, u8 *data, i32 data_len) {
	ASSERT(codeword_len <= 256 && data_len <= 256);
	ASSERT(codeword_len >= data_len);
	ASSERT(data != 0 || data_len == 0);

	// the generator polynomial has a degree of n - k
	// where n is the codeword length and
	// k is the data length (number of data symbols)

	// given a polynomial p
	// multiplying by (x + a)
	// gives x*p + a*p
	// if p is an array of coefficients,
	// then multiplying by x shifts the coefficients by 1

	// build generator polynomial, (leading coefficient is at index 0)
	u8 generator[256] = {0};
	generator[0] = 1;
	for (i32 i = 0; i < codeword_len - data_len; i += 1) {
		u8 root = GF_ANTILOG2[i + 1];
		for (i32 j = i + 1; j > 0; j -= 1) {
			generator[j] ^= gf_mul(generator[j - 1], root);
		}
	}

	u8 remainder[256] = {0};
	memcpy(remainder, data, data_len);

	// compute remainder
	for (i32 i = 0; i < data_len; i += 1) {
		u8 coefficient = remainder[i];
		for (i32 j = 1; j <= codeword_len - data_len; j += 1) {
			remainder[i + j] ^= gf_mul(generator[j], coefficient);
		}
	}
	
	memcpy(codeword, data, data_len);
	memcpy(codeword+data_len, remainder+data_len, codeword_len - data_len);
}

int main(int num_args, char **args) {
	//print_log_and_antilogs();

	if (num_args != 3) {
    printf("usage: %s <codeword_len> <string>\n", args[0]);
    return 1;
  }

  i32 codeword_len = atoi(args[1]);

  u8 *data = (u8*)args[2];
  i32 data_len = 0;

  while (data[data_len] != '\0') {
    data_len++;
  }

  if (codeword_len > 256 || data_len > 256 || codeword_len < data_len) {
    printf("invalid lengths\n");
    return 1;
  }

  u8 codeword[256] = {0};
  rs_encode(codeword, codeword_len, data, data_len);

  // print result
  for (i32 i = 0; i < codeword_len; i++) {
    printf("%02X", codeword[i]);
    if (i != codeword_len - 1) printf(" ");
  }
  printf("\n");

  return 0;
}
