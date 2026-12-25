#pragma once
#include "SRU/error.hpp"
#include <algorithm>
#include <raylib.h>
#include <random>

inline std::mt19937 &getRNG() {
   static thread_local std::mt19937 rng {std::random_device{}()};
   return rng;
}

inline void seedRandom(int seed) {
   getRNG().seed(seed);
}

inline void seedRandomFromTime() {
   getRNG().seed(std::random_device{}());
}

// Returns random index in range [0; size). Throws if size is 0.
inline size_t randomIndex(size_t size) {
   if (size == 0) {
      SRULibError("srulib::randomIndex: Cannot get random index from size %zu.\n", size);
      return 0;
   }
   return std::uniform_int_distribution<size_t>{0, size-1}(getRNG());
}

// Returns a random integer in range [min; max].
inline int randomInt(int min, int max) {
   if (min > max) {
      SRULibError("srulib::randomInt: Min cannot be larger than Max. %d <= %d failed.\n", min, max);
      return 0;
   }
   return std::uniform_int_distribution<int>{min, max}(getRNG());
}

// Returns a random float in range [min; max].
inline float randomFloat(float min, float max) {
   if (min > max) {
      SRULibError("srulib::randomFloat: Min cannot be larger than Max. %f <= %f failed.\n", min, max);
      return 0.0f;
   }
   return std::uniform_real_distribution<float>{min, max}(getRNG());
}

// Returns true roughly with the probability of percent. Expects percent
// to be in range [0; 100].
inline bool chance(int percent) {
   return randomInt(0, 99) < percent;
}

// Returns true roughly with the probability of percent. Expects percent
// to be in range [0; 1].
inline bool chancePrecise(float percent) {
   return randomFloat(0.0f, 1.0f) < percent;
}

inline Vector2 randomV2(Vector2 min, Vector2 max) {
   return {randomFloat(min.x, max.x), randomFloat(min.y, max.y)};
}

inline Vector2 randomV2(float min, float max) {
   return {randomFloat(min, max), randomFloat(min, max)};
}

inline Vector2 randomV2Value(float min, float max) {
   float value = randomFloat(min, max);
   return {value, value};
}

inline Vector3 randomV3(Vector3 min, Vector3 max) {
   return {randomFloat(min.x, max.x), randomFloat(min.y, max.y), randomFloat(min.z, max.z)};
}

inline Vector3 randomV3(float min, float max) {
   return {randomFloat(min, max), randomFloat(min, max), randomFloat(min, max)};
}

inline Vector3 randomV3Value(float min, float max) {
   float value = randomFloat(min, max);
   return {value, value, value};
}

inline Vector4 randomV4(Vector4 min, Vector4 max) {
   return {randomFloat(min.x, max.x), randomFloat(min.y, max.y), randomFloat(min.z, max.z), randomFloat(min.w, max.w)};
}

inline Vector4 randomV4(float min, float max) {
   return {randomFloat(min, max), randomFloat(min, max), randomFloat(min, max), randomFloat(min, max)};
}

inline Vector4 randomV4Value(float min, float max) {
   float value = randomFloat(min, max);
   return {value, value, value, value};
}

// Returns a random element from a container. The container must implement
// size() and operator[size_t] functions, like std::vector. Calling this
// on an empty container will throw an error.
template<class T>
inline auto &randomElement(T &range) {
   return range[randomIndex(range.size())];
}

template<class T>
inline auto randomElement(std::initializer_list<T> list) {
   return *(list.begin() + randomIndex(list.size()));
}

// Perlin noise

struct Noise {
   uint8_t p[512];

   Noise() {
      reseed();
   }

   explicit Noise(unsigned long seed) {
      reseed(seed);
   }

   void reseed() {
      std::iota(p, p + 256, 0);
      for (int i = 255; i > 0; --i) std::swap(p[i], p[getRNG()() % uint32_t(i + 1)]);
      for (int i = 0; i < 256; ++i) p[i + 256] = p[i];
   }

   void reseed(unsigned long seed) {
      std::iota(p, p + 256, 0);
      std::mt19937 rng (seed);
      for (int i = 255; i > 0; --i) std::swap(p[i], p[rng() % uint32_t(i + 1)]);
      for (int i = 0; i < 256; ++i) p[i + 256] = p[i];
   }

   // Helpers

   static constexpr float contrast(float v, float k) {
      return std::clamp((v - 0.5f) * k + 0.5f, 0.0f, 1.0f);
   }

   static constexpr float sharpen(float v) {
      return fade(v);
   }

   // Regular noise. Frequency is the number that all components get
   // multiplied by. The smaller the frequency, the smaller the noise will
   // appear to be. A good value to try is 0.01
   float noise(float freq, float x) const {
      x *= freq;
      float x0 = std::floor(x), fx = x - x0;
      int X = (int)x0 & 255;
      float r = lerp(grad1(p[X], fx), grad1(p[X + 1], fx - 1), fade(fx));
      return std::clamp(r + 0.5f, 0.0f, 1.0f);
   }

   float noise(float freq, float x, float y) const {
      x *= freq; y *= freq;
      float fx0 = std::floor(x), fx = x - fx0, u = fade(fx);
      float fy0 = std::floor(y), fy = y - fy0, v = fade(fy);
      int X = (int)fx0 & 255, Y = (int)fy0 & 255;
      int a = p[X] + Y, b = p[X + 1] + Y;

      float x0 = lerp(grad2(p[a], fx, fy), grad2(p[b], fx - 1, fy), u);
      float x1 = lerp(grad2(p[a + 1], fx, fy - 1), grad2(p[b + 1], fx - 1, fy - 1), u);
      return std::clamp(lerp(x0, x1, v) * 0.5f + 0.5f, 0.0f, 1.0f);
   }

	float noise(float freq, float x, float y, float z) const {
      x *= freq; y *= freq; z *= freq;
      float dx = std::floor(x), fx = (x - dx), u = fade(fx);
      float dy = std::floor(y), fy = (y - dy), v = fade(fy);
      float dz = std::floor(z), fz = (z - dz), w = fade(fz);

      int X = (int)dx & 255, Y = (int)dy & 255, Z = (int)dz & 255;
      int a = p[X] + Y, b = p[X + 1] + Y, aa = p[a] + Z, ab = p[a + 1] + Z, ba = p[b] + Z, bb = p[b + 1] + Z;

      float x0 = lerp(grad(p[aa], fx, fy, fz), grad(p[ba], fx-1, fy, fz), u);
      float x1 = lerp(grad(p[ab], fx, fy-1, fz), grad(p[bb], fx-1, fy-1, fz), u);
      float x2 = lerp(grad(p[aa+1], fx, fy, fz-1), grad(p[ba+1], fx-1, fy, fz-1), u);
      float x3 = lerp(grad(p[ab+1], fx, fy-1, fz-1), grad(p[bb+1], fx-1, fy-1, fz-1), u);
      return std::clamp(lerp(lerp(x0, x1, v), lerp(x2, x3, v), w) * 0.5f + 0.5f, 0.0f, 1.0f);
	}

   // Generate fractal brownian motion noise. Octaves define how detailed
   // noise is at the cost of CPU time, a good value is 4. Frequency is the
   // number that all components get multiplied by. The smaller the frequency,
   // the smaller the noise will appear to be. A good value is 0.01. Pro
   // versions take in lacunarity and persistence. Higher lacunarity spreads
   // detail further apart and lower persistence makes output smoother.
   float fbmPro(int octaves, float freq, float lac, float pers, float x) const {
      return accumulate(octaves, freq, lac, pers, [&](float f) { return noise(f, x); });
   }

   float fbmPro(int octaves, float freq, float lac, float pers, float x, float y) const {
      return accumulate(octaves, freq, lac, pers, [&](float f) { return noise(f, x, y); });
   }

   float fbmPro(int octaves, float freq, float lac, float pers, float x, float y, float z) const {
      return accumulate(octaves, freq, lac, pers, [&](float f) { return noise(f, x, y, z); });
   }

   float fbm(int octaves, float freq, float x) const { return fbmPro(octaves, freq, 2.0f, 0.5f, x); }
   float fbm(int octaves, float freq, float x, float y) const { return fbmPro(octaves, freq, 2.0f, 0.5f, x, y); }
   float fbm(int octaves, float freq, float x, float y, float z) const { return fbmPro(octaves, freq, 2.0f, 0.5f, x, y, z); }

   // Generate ridged multifractal noise. Octaves define how detailed
   // noise is at the cost of CPU time, a good value is 4. Frequency is the
   // number that all components get multiplied by. The smaller the frequency,
   // the smaller the noise will appear to be. A good value is 0.01. Pro
   // versions take in lacunarity and persistence. Higher lacunarity spreads
   // detail further apart and lower persistence makes output smoother.
   float ridgedPro(int octaves, float freq, float lac, float pers, float x) const {
      return accumulate(octaves, freq, lac, pers, [&](float f) { return ridge(noise(f, x)); });
   }

   float ridgedPro(int octaves, float freq, float lac, float pers, float x, float y) const {
      return accumulate(octaves, freq, lac, pers, [&](float f) { return ridge(noise(f, x, y)); });
   }

   float ridgedPro(int octaves, float freq, float lac, float pers, float x, float y, float z) const {
      return accumulate(octaves, freq, lac, pers, [&](float f) { return ridge(noise(f, x, y, z)); });
   }

   float ridged(int octaves, float freq, float x) const { return ridgedPro(octaves, freq, 2.0f, 0.5f, x); }
   float ridged(int octaves, float freq, float x, float y) const { return ridgedPro(octaves, freq, 2.0f, 0.5f, x, y); }
   float ridged(int octaves, float freq, float x, float y, float z) const { return ridgedPro(octaves, freq, 2.0f, 0.5f, x, y, z); }

private:
   // Helpers

	static inline constexpr float fade(float t) {
		return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
	}

	static inline constexpr float lerp(float a, float b, float t) {
		return a + (b - a) * t;
	}

	static inline constexpr float grad(uint8_t h, float x, float y, float z) {
		h &= 15;
		float u = (h < 8 ? x : y);
		float v = (h < 4 ? y : (h == 12 || h == 14 ? x : z));
		return ((h & 1) ? -u : u) + ((h & 2) ? -v : v);
	}
   static constexpr float grad1(int h, float x) {
      return (h & 1) ? -x : x;
   }

   static constexpr float grad2(int h, float x, float y) {
      switch (h & 7) {
      case 0: return x + y;
      case 1: return -x + y;
      case 2: return x - y;
      case 3: return -x - y;
      case 4: return x;
      case 5: return -x;
      case 6: return y;
      default: return -y;
      }
   }

   static float ridge(float n) {
      float r = 1.0f - std::fabs(n * 2.0f - 1.0f);
      return r * r;
   }

   template <class F>
   static float accumulate(int octaves, float freq, float lac, float pers, F &&sample) {
      float sum = 0.0f, amp = 1.0f, total = 0.0f;
      for (int i = 0; i < octaves; ++i) {
         sum += sample(freq) * amp;
         total += amp;
         amp *= pers;
         freq *= lac;
      }
      return sum / total;
   }
};
