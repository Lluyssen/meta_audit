#include <meta_audit/meta_audit.hpp>
int f(int) noexcept{return 0;} struct F{long operator()(int) const noexcept{return 0;}}; int main(){static_assert(meta_audit::function_traits<decltype(f)>::arity==1); static_assert(meta_audit::function_traits<F>::is_noexcept); static_assert(meta_audit::is_invocable_with_v<F,int>); return 0;}
