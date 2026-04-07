#include "utils/Random/Random.h"
#include <random>
namespace MouSoun {
	namespace LMS
	{
        Random::Random(int d, int m, int y)
        {
            fill_date(d, m, y);
        }
        uint64_t Random::rotl(uint64_t x, int r) {
            return (x << r) | (x >> (64 - r));
        }
        std::vector<uint8_t> Random::GetSalt()
        {
            return salt;
        }

        void Random::fill_date(int d, int m, int y)
        {
            this->d->d = d;
            this->d->m = m;
            this->d->y = y;
        }
        void Random1::generate()
        {
            salt.resize(16);
            uint64_t state1 = ((uint64_t)d->d << 16) | ((uint64_t)d->m << 8) | (uint64_t)d->y;
            uint64_t state2 = state1 ^ 0x9E3779B97F4A7C15ull;

            for (int i = 0; i < 4; i++) {
                state1 = state1 ^ rotl(state2, (i * 7 + 3));
                state1 *= 0xBF58476D1CE4E5B9ull;
                state2 = state2 ^ rotl(state1, (i * 5 + 11));
                state2 *= 0x94D049BB133111EBull;
            }

            for (int i = 0; i < 8; ++i) {
                salt[i] = (state1 >> (i * 8)) & 0xFF;
                salt[i + 8] = (state2 >> (i * 8)) & 0xFF;
            }
        }
        void  Random2::generate()
        {
            salt.resize(16);
            uint64_t a = ((uint64_t)d->d << 16) | ((uint64_t)d->m << 8) | (uint64_t)d->y;
            uint64_t b = a ^ 0xA5A5A5A5A5A5A5A5ull;

            // Run six rounds of mixing.
            for (int i = 0; i < 6; i++) {
                uint64_t temp = a;
                a = b + rotl(a, i + 3) + 0x6a09e667F3BCC908ull;
                b = temp + rotl(b, i + 5) + 0xbb67ae8584caa73Bull;
            }

            for (int i = 0; i < 8; ++i) {
                salt[i] = (a >> (i * 8)) & 0xFF;
                salt[i + 8] = (b >> (i * 8)) & 0xFF;
            }
        }
        void Random3::generate()
        {
            salt.resize(16);
            uint64_t left = ((uint64_t)d->d << 16) | ((uint64_t)d->m << 8) | (uint64_t)d->y;
            uint64_t right = left ^ 0xDEADBEEFDEADBEEFull;

            for (int i = 0; i < 4; i++) {
                uint64_t temp = left;
                left = right;
                right = temp ^ (rotl(right, (i * 7 + 3)) + (i + 1) * 0x9E3779B97F4A7C15ull);
            }

            for (int i = 0; i < 8; ++i) {
                salt[i] = (left >> (i * 8)) & 0xFF;
                salt[i + 8] = (right >> (i * 8)) & 0xFF;
            }
        }
        void  Random4::generate()
        {
            salt.resize(16);
            uint64_t state = ((uint64_t)d->d << 16) | ((uint64_t)d->m << 8) | (uint64_t)d->y;
            uint64_t state2 = state ^ 0xCAFEBABECAFEBABEull;

            for (int i = 0; i < 6; i++) {
                state ^= state << (i + 1);
                state ^= state >> (i + 3);
                state *= 0xBF58476D1CE4E5B9ull;

                state2 ^= state2 << (i + 2);
                state2 ^= state2 >> (i + 4);
                state2 *= 0x94D049BB133111EBull;

                state ^= state2;
                state2 ^= state;
            }

            for (int i = 0; i < 8; ++i) {
                salt[i] = (state >> (i * 8)) & 0xFF;
                salt[i + 8] = (state2 >> (i * 8)) & 0xFF;
            }
        }
        void  Random5::generate()
        {
            salt.resize(16);
            uint64_t a = ((uint64_t)d->d << 16) | ((uint64_t)d->m << 8) | (uint64_t)d->y;
            uint64_t b = a ^ 0x0123456789ABCDEFull;
            uint8_t bytes[16];

            // Split a and b into individual bytes.
            for (int i = 0; i < 8; i++) {
                bytes[i] = (a >> (i * 8)) & 0xFF;
                bytes[i + 8] = (b >> (i * 8)) & 0xFF;
            }

            // A simple S-box: non-linear substitution for each byte.
            auto sbox = [](uint8_t x) -> uint8_t {
                return ((x * 0x9D) & 0xFF) ^ (x >> 3);
                };
            for (int i = 0; i < 16; i++) {
                bytes[i] = sbox(bytes[i]);
            }

            // Permutation: recombine bytes into two 64-bit halves, then rotate.
            uint64_t left = 0, right = 0;
            for (int i = 0; i < 8; i++) {
                left |= (uint64_t)bytes[i] << (i * 8);
                right |= (uint64_t)bytes[i + 8] << (i * 8);
            }
            left = rotl(left, 13);
            right = rotl(right, 29);

            for (int i = 0; i < 8; ++i) {
                salt[i] = (left >> (i * 8)) & 0xFF;
                salt[i + 8] = (right >> (i * 8)) & 0xFF;
            }
        }
        void  Random6::generate()
        {
            salt.resize(16);
            // Combine date parts into an initial seed, using prime multipliers for diffusion.
            uint64_t seed = static_cast<uint64_t>(d->d) * 73856093ull
                ^ static_cast<uint64_t>(d->m) * 19349663ull
                ^ static_cast<uint64_t>(d->y) * 83492791ull;

            // Create two parts (64 bits each) using complementary seeds and mixing.
            uint64_t part1 = seed;
            uint64_t part2 = ~seed; // bitwise complement

            // Mix part1
            part1 ^= (part1 << 21);
            part1 ^= (part1 >> 35);
            part1 ^= (part1 << 4);

            // Mix part2 similarly
            part2 ^= (part2 << 21);
            part2 ^= (part2 >> 35);
            part2 ^= (part2 << 4);

            // Fill the salt vector with the two 64-bit parts.
            for (int i = 0; i < 8; ++i) {
                salt[i] = (part1 >> (i * 8)) & 0xFF;
                salt[i + 8] = (part2 >> (i * 8)) & 0xFF;
            }
        }

        void Random7::generate()
        {
            salt.resize(16);
            std::seed_seq seed{ static_cast<unsigned int>(d->d), static_cast<unsigned int>(d->m), static_cast<unsigned int>(d->y) };
            std::mt19937 rng(seed);
            for (auto& byte : salt) {
                byte = static_cast<uint8_t>(rng() & 0xFF);
            }
        }
        uint64_t Random8::xorshift64(uint64_t& state) {
            state ^= state << 13;
            state ^= state >> 7;
            state ^= state << 17;
            return state;
        }
        void  Random8::generate()
        {
            salt.resize(16);
            // Compose an initial state from the date
            uint64_t state = static_cast<uint64_t>(d->d) * 37ull + static_cast<uint64_t>(d->m) * 101ull + static_cast<uint64_t>(d->y) * 271ull;
            uint64_t value1 = xorshift64(state);
            uint64_t value2 = xorshift64(state);
            for (int i = 0; i < 8; ++i) {
                salt[i] = (value1 >> (i * 8)) & 0xFF;
                salt[i + 8] = (value2 >> (i * 8)) & 0xFF;
            }
        }
        void  Random9::generate()
        {
            salt.resize(16);
            // Create a seed that combines the date components in a simple way.
            uint64_t seed = static_cast<uint64_t>(d->d) + 1000ull * d->m + 100000ull * d->y;
            // Constants: choose multipliers and increments (example values).
            uint64_t a = 6364136223846793005ull;
            uint64_t c = 1442695040888963407ull;

            uint64_t value1 = seed;
            for (int i = 0; i < 8; ++i) {
                value1 = a * value1 + c;
                salt[i] = value1 & 0xFF;
            }
            uint64_t value2 = seed ^ 0x5DEECE66Dull; // perturb seed for second half
            for (int i = 8; i < 16; ++i) {
                value2 = a * value2 + c;
                salt[i] = value2 & 0xFF;
            }
        }
        void  Random10::generate()
        {
            salt.resize(16);
            // Pack parts of the date into a 64-bit number.
            uint64_t seed = ((uint64_t)d->d << 16) | ((uint64_t)d->m << 8) | static_cast<uint64_t>(d->y);
            uint64_t left = seed;
            uint64_t right = ~seed; // use bitwise complement for diversity

            // Perform rotations and mix the two parts
            left = rotl(left, 13) ^ rotl(right, 7);
            right = rotl(right, 29) ^ rotl(left, 17);

            // Store the 128-bit result in the vector
            for (int i = 0; i < 8; ++i) {
                salt[i] = (left >> (i * 8)) & 0xFF;
                salt[i + 8] = (right >> (i * 8)) & 0xFF;
            }
        }
        void  Random11::generate()
        {
            salt.resize(16);
            // Create a seed that combines the date components in a simple way.
            uint64_t seed = static_cast<uint64_t>(d->d) + 1000ull * d->m + 100000ull * d->y;
            // Constants: choose multipliers and increments (example values).
            uint64_t a = 6364136223846793005ull;
            uint64_t c = 1442695040888963407ull;

            uint64_t value1 = seed;
            for (int i = 0; i < 8; ++i) {
                value1 = a * value1 + c;
                salt[i] = value1 & 0xFF;
            }
            uint64_t value2 = seed ^ 0x5DEECE66Dull; // perturb seed for second half
            for (int i = 8; i < 16; ++i) {
                value2 = a * value2 + c;
                salt[i] = value2 & 0xFF;
            }
        }
        void  Random12::generate()
        {
            salt.resize(16);
            uint64_t left = ((uint64_t)d->d << 16) | ((uint64_t)d->m << 8) | (uint64_t)d->y;
            uint64_t right = left ^ 0xDEADBEEFDEADBEEFull;

            for (int i = 0; i < 4; i++) {
                uint64_t temp = left;
                left = right;
                right = temp ^ (rotl(right, (i * 7 + 3)) + (i + 1) * 0x9E3779B97F4A7C15ull);
            }

            for (int i = 0; i < 8; ++i) {
                salt[i] = (left >> (i * 8)) & 0xFF;
                salt[i + 8] = (right >> (i * 8)) & 0xFF;
            }
        }
        std::unique_ptr<Random> GetRandom(int d, int m, int y)
        {
            switch (m)
            {
            case 1:
                return std::make_unique<Random1>(d, m, y);
                break;
            case 2:
                return std::make_unique<Random2>(d, m, y);
                break;
            case 3:
                return std::make_unique<Random3>(d, m, y);
                break;
            case 4:
                return std::make_unique<Random4>(d, m, y);
                break;
            case 5:
                return std::make_unique<Random5>(d, m, y);
                break;
            case 6:
                return std::make_unique<Random6>(d, m, y);
                break;
            case 7:
                return std::make_unique<Random7>(d, m, y);
                break;
            case 8:
                return std::make_unique<Random8>(d, m, y);
                break;
            case 9:
                return std::make_unique<Random9>(d, m, y);
                break;
            case 10:
                return std::make_unique<Random10>(d, m, y);
                break;
            case 11:
                return std::make_unique<Random11>(d, m, y);
                break;
            case 12:
                return std::make_unique<Random12>(d, m, y);
                break;
            default:
                throw std::runtime_error("Unknown month");
                break;
            }
        }
	}
}