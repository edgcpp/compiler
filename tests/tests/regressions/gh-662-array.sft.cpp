//type:fp
//options:--c++20 --clang --clang_version=180000:--c++20 --clang --clang_version=70000:--c++20 --g++ --gnu_version=130300:--ms_c++14 --microsoft_version=1910:--ms_c++17 --microsoft_version=1913:--ms_c++14 --microsoft_version=1914:--ms_c++17 --microsoft_version=1914:--ms_c++14 --microsoft_version=1940:--ms_c++17 --microsoft_version=1940:--ms_c++20 --microsoft_version=1940
//remark:Const-safe qualification conversions through array levels

// MSVC supports the conversion in take(p) starting with version 19.14
// in C++17 and later modes (N4261, Core issue 330).  Otherwise, EDG
// accepts it as an extension with a warning in Microsoft mode.

void take(const double *const (*)[3]);
void take2(char *const (*)[2]);

void allow(double *const (*p)[3], char *(*q)[2]) {
  take(p);
  take2(q);
}
