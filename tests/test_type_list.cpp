#include <meta_audit/meta_audit.hpp>
#include <type_traits>
using L=meta_audit::type_list<int,double>; int main(){static_assert(L::size==2&&L::contains<int>&&L::index_of<double>()==1); static_assert(std::is_same_v<L::type_at<0>,int>); return 0;}
