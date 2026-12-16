//remark:Microsoft mode name-qualifiers being ignored
//options:--cppcli;fp
//eccp_command:eccp_cp_gen_be

value struct V;
namespace N {
ref struct R {
static operator N::R::V^(R^ r);
};
}
