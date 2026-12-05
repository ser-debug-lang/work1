// 纯宏替换，无 include guard（/FI 每个 .cpp 只触发一次）
#if defined(_MSC_VER) && _MSC_VER < 1930
#include <intrin.h>
#define _mm_loadu_si64(p) _mm_loadl_epi64(reinterpret_cast<const __m128i *>(p))
#endif
