// 兼容 Windows SDK 26100 + MSVC2015：_mm_loadu_si64 是新 SDK 的函数，MSVC2015 的 intrin.h 里没有
#if defined(_MSC_VER) && (_MSC_VER < 1910)
#include <emmintrin.h>
#define _mm_loadu_si64(p) _mm_loadl_epi64(reinterpret_cast<const __m128i*>(p))
#endif
