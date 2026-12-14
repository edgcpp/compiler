//type:fn
//options:--c++20 --modules --gnu_version=130000
//remark:A module declaration in a file entered by a line marker is diagnosed

# 1 "m.h" 1
export module m;
# 7 "line-marker.cpp" 2
export int f();
