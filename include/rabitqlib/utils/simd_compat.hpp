#pragma once

#if defined(__x86_64__) || defined(__i386__) || defined(_M_X64) || defined(_M_IX86)
#include <emmintrin.h>
#include <immintrin.h>
#define RABITQ_X86_SIMD 1
#define RABITQ_ARM_NEON 0
#elif defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#define RABITQ_X86_SIMD 0
#define RABITQ_ARM_NEON 1
#else
#define RABITQ_X86_SIMD 0
#define RABITQ_ARM_NEON 0
#endif
