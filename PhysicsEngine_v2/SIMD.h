#pragma once

#if defined(AVX)
#include <immintrin.h>
using ps = __m256; // packaged single
inline __m256 setzero_ps() { return _mm256_setzero_ps(); }
inline __m256 set1_ps(float f) { return _mm256_set1_ps(f); }
inline __m256 set_ps(float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8) { return _mm256_set_ps(f1, f2, f3, f4, f5, f6, f7, f8); }
inline __m256 setr_ps(float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8) { return _mm256_setr_ps(f1, f2, f3, f4, f5, f6, f7, f8); }
inline __m256 load_ps(const float* f) { return _mm256_load_ps(f); }
inline __m256 loadu_ps(const float* f) { return _mm256_loadu_ps(f); }
inline __m256 add_ps(const __m256& a, const __m256& b) { return _mm256_add_ps(a, b); }
inline __m256 sub_ps(const __m256& a, const __m256& b) { return _mm256_sub_ps(a, b); }
inline __m256 mul_ps(const __m256& a, const __m256& b) { return _mm256_mul_ps(a, b); }
inline __m256 div_ps(const __m256& a, const __m256& b) { return _mm256_div_ps(a, b); }
inline __m256 fmadd_ps(const __m256& a, const __m256& b, const __m256& c) { return _mm256_fmadd_ps(a, b, c); }
inline __m256 fmsub_ps(const __m256& a, const __m256& b, const __m256& c) { return _mm256_fmsub_ps(a, b, c); }
inline __m256 min_ps(const __m256& a, const __m256& b) { return _mm256_min_ps(a, b); }
inline __m256 max_ps(const __m256& a, const __m256& b) { return _mm256_max_ps(a, b); }
inline __m256 clamp_ps(const __m256& a, const __m256& minVal, const __m256& maxVal) { return min_ps(max_ps(a, minVal), maxVal); }
inline __m256 sqrt_ps(const __m256& a) { return _mm256_sqrt_ps(a); }
inline __m256 cos_ps(const __m256& radian) { return _mm256_cos_ps(radian); }
inline __m256 sin_ps(const __m256& radian) { return _mm256_sin_ps(radian); }
template<int CMP>
inline __m256 cmp_ps(const __m256& a, const __m256& b) { return _mm256_cmp_ps(a, b, CMP); }
inline __m256 and_ps(const __m256& a, const __m256& b) { return _mm256_and_ps(a, b); }
inline __m256 or_ps(const __m256& a, const __m256& b) { return _mm256_or_ps(a, b); }
inline __m256 blendv_ps(const __m256& falseVal, const __m256& trueVal, const __m256& mask) { return _mm256_blendv_ps(falseVal, trueVal, mask); }
inline __m256 unpacklo_ps(const __m256& a, const __m256& b) { return _mm256_unpacklo_ps(a, b); }
inline __m256 unpackhi_ps(const __m256& a, const __m256& b) { return _mm256_unpackhi_ps(a, b); }
#elif defined(SSE)
#include <immintrin.h>
using ps = __m128;
inline __m128 setzero_ps() { return _mm_setzero_ps(); }
inline __m128 set1_ps(float f) { return _mm_set1_ps(f); }
inline __m128 set_ps(float f1, float f2, float f3, float f4) { return _mm_set_ps(f1, f2, f3, f4); }
inline __m128 setr_ps(float f1, float f2, float f3, float f4) { return _mm_setr_ps(f1, f2, f3, f4); }
inline __m128 load_ps(const float* f) { return _mm_load_ps(f); }
inline __m128 loadu_ps(const float* f) { return _mm_loadu_ps(f); }
inline __m128 add_ps(const __m128& a, const __m128& b) { return _mm_add_ps(a, b); }
inline __m128 sub_ps(const __m128& a, const __m128& b) { return _mm_sub_ps(a, b); }
inline __m128 mul_ps(const __m128& a, const __m128& b) { return _mm_mul_ps(a, b); }
inline __m128 div_ps(const __m128& a, const __m128& b) { return _mm_div_ps(a, b); }
inline __m128 fmadd_ps(const __m128& a, const __m128& b, const __m128& c) { return _mm_fmadd_ps(a, b, c); }
inline __m128 fmsub_ps(const __m128& a, const __m128& b, const __m128& c) { return _mm_fmsub_ps(a, b, c); }
inline __m128 min_ps(const __m128& a, const __m128& b) { return _mm_min_ps(a, b); }
inline __m128 max_ps(const __m128& a, const __m128& b) { return _mm_max_ps(a, b); }
inline __m128 clamp_ps(const __m128& a, const __m128& minVal, const __m128& maxVal) { return min_ps(max_ps(a, minVal), maxVal); }
inline __m128 sqrt_ps(const __m128& a) { return _mm_sqrt_ps(a); }
inline __m128 cos_ps(const __m128& radian) { return _mm_cos_ps(radian); }
inline __m128 sin_ps(const __m128& radian) { return _mm_sin_ps(radian); }
template<int CMP>
inline __m128 cmp_ps(const __m128& a, const __m128& b) { return _mm_cmp_ps(a, b, CMP); }
inline __m128 and_ps(const __m128& a, const __m128& b) { return _mm_and_ps(a, b); }
inline __m128 or_ps(const __m128& a, const __m128& b) { return _mm_or_ps(a, b); }
inline __m128 blendv_ps(const __m128& falseVal, const __m128& trueVal, const __m128& mask) { return _mm_blendv_ps(falseVal, trueVal, mask); }
inline __m128 unpacklo_ps(const __m128& a, const __m128& b) { return _mm_unpacklo_ps(a, b); }
inline __m128 unpackhi_ps(const __m128& a, const __m128& b) { return _mm_unpackhi_ps(a, b); }
#endif

/*
* cmp_ps의 cmp값 (Ordered : NaN이면 false, Unoredered : NaN이면 true, Signaling : NaN이 있으면 시스템에 따라 예외를 발생시킬 수 있음)
* _CMP_EQ_OQ : Equal, Ordered, Quiet
* _CMP_GT_OS : Greater Than, Ordered, Signaling
* _CMP_LT_OQ : Less Than, Ordered, Quiet
* _CMP_UNORD_Q : Unordered, Quiet
* _CMP_NEQ_UQ : Not Equal, Unordered, Quiet
* 
* 
* cmp_ps의 결과값 mask값은 0xFFFFFFFF => true, 0x00000000 => false
* mask값은 최상위 비트값만 확인해서 해당 비트가 set(1)돼 있으면 true, reset(0)돼 있으면 false로 간주한다.
* 이건 __m256이든 __m256i이든 똑같다.
* 
* blendv_ps(a, b, mask) => true ? b : a;
*/