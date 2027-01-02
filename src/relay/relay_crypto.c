#include "relay_crypto.h"

#ifdef _WIN32
#include <windows.h>
#include <bcrypt.h>
#else
#include <stdio.h>
#endif

#define WORD_SIZE 8U
#define BYTE_BITS 8U
#define WORD_BITS 64U
#define ROUNDS 2U
#define FINAL_ROUNDS 4U

int relay_random(void *bytes, size_t size)
{
#ifdef _WIN32
	return BCryptGenRandom(NULL, (PUCHAR)bytes, (ULONG)size, BCRYPT_USE_SYSTEM_PREFERRED_RNG) == 0;
#else
	FILE *file = fopen("/dev/urandom", "rb");
	if (file == NULL) {
		return 0;
	}
	size_t count = fread(bytes, 1U, size, file);
	fclose(file);
	return count == size;
#endif
}

static uint64_t rotate(uint64_t value, unsigned bits)
{
	return value << bits | value >> (WORD_BITS - bits);
}

static uint64_t read_word(const uint8_t *data, size_t size)
{
	uint64_t word = 0;
	for (size_t index = 0; index < size; ++index) {
		word |= (uint64_t)data[index] << (index * BYTE_BITS);
	}
	return word;
}

static void mix(uint64_t *v, unsigned rounds)
{
	for (unsigned round = 0; round < rounds; ++round) {
		v[0] += v[1];
		v[1] = rotate(v[1], 13U) ^ v[0];
		v[0] = rotate(v[0], 32U);
		v[2] += v[3];
		v[3] = rotate(v[3], 16U) ^ v[2];
		v[0] += v[3];
		v[3] = rotate(v[3], 21U) ^ v[0];
		v[2] += v[1];
		v[1] = rotate(v[1], 17U) ^ v[2];
		v[2] = rotate(v[2], 32U);
	}
}

uint64_t relay_hash(const uint8_t *secret, const uint8_t *data, size_t size)
{
	uint64_t first = read_word(secret, WORD_SIZE);
	uint64_t second = read_word(secret + WORD_SIZE, WORD_SIZE);
	uint64_t v[] = {first ^ 0x736F6D6570736575U, second ^ 0x646F72616E646F6DU,
					first ^ 0x6C7967656E657261U, second ^ 0x7465646279746573U};
	size_t whole = size / WORD_SIZE * WORD_SIZE;
	for (size_t position = 0; position <= whole; position += WORD_SIZE) {
		/* The last word has the rest and the size. */
		uint64_t word = position < whole ? read_word(data + position, WORD_SIZE)
										 : read_word(data + position, size - whole) |
											   (uint64_t)size << (WORD_BITS - BYTE_BITS);
		v[3] ^= word;
		mix(v, ROUNDS);
		v[0] ^= word;
	}
	v[2] ^= 0xFFU;
	mix(v, FINAL_ROUNDS);
	return v[0] ^ v[1] ^ v[2] ^ v[3];
}
