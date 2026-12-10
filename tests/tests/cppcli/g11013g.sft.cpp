//remark:C++/CLI scoped enums
//type:fp
//name:
//options:
//options_all:--cppcli
//cases:
//source_files:
//input_files:
//output_files:
//ulimit:
//linker_options:
//execution_args:
//script:

template<class T> void f(T e) {}

enum class E { x, y };

int main() {
	f(E::x);
}

