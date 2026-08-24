#include <meta_audit/meta_audit.hpp>
struct X{int a;}; int main(){static_assert(meta_audit::satisfies_v<X,meta_audit::require_standard_layout,meta_audit::max_size<8>>); return 0;}
