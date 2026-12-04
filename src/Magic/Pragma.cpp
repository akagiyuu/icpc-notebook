// Safe default (avoid fast-math on Geometry/double BS; test target flags in practice!)
#pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt") // check CPU support first (else SIGILL)
