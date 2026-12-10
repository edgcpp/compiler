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

enum class SE: char { x, y };

SE operator+(SE , SE) { return SE::y; }

int main() {
	SE::x+SE::y;
}

