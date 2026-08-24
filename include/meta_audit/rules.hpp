#pragma once
#include "traits.hpp"
#include "layout.hpp"
#include <string>
#include <type_traits>
#include <utility>
namespace meta_audit {
struct require_standard_layout { template<class T> static constexpr bool test=std::is_standard_layout_v<T>; static std::string message(){return "requires standard-layout";} };
struct require_trivially_copyable { template<class T> static constexpr bool test=std::is_trivially_copyable_v<T>; static std::string message(){return "requires trivially copyable";} };
struct require_trivially_destructible { template<class T> static constexpr bool test=std::is_trivially_destructible_v<T>; static std::string message(){return "requires trivially destructible";} };
struct require_binary_safe { template<class T> static constexpr bool test=is_binary_copyable_v<T>; static std::string message(){return "requires binary-safe (standard-layout and trivially copyable)";} };
template<std::size_t N> struct max_size {template<class T> static constexpr bool test=sizeof(T)<=N; static std::string message(){return "size <= "+std::to_string(N);}};
template<std::size_t N> struct exact_size {template<class T> static constexpr bool test=sizeof(T)==N; static std::string message(){return "size == "+std::to_string(N);}};
template<std::size_t N> struct max_alignment {template<class T> static constexpr bool test=alignof(T)<=N; static std::string message(){return "alignment <= "+std::to_string(N);}};
template<std::size_t N> struct max_padding { template<class T> static constexpr bool test=true; template<class T,class D> static bool test_with(){ return make_layout<T,D>().total_padding<=N; } static std::string message(){return "padding <= "+std::to_string(N);} };
struct no_description {};
template<class T,class D,class R> concept description_rule = requires { R::template test_with<T,D>(); };
template<class T,class D,class R> constexpr bool eval_rule(){ if constexpr(description_rule<T,D,R>) return R::template test_with<T,D>(); else return R::template test<T>; }
template<class T,class D,class... R> struct described_rules { static constexpr bool value=(eval_rule<T,D,R>()&&...); };
template<class T,class... R> struct rules { static constexpr bool value=(R::template test<T>&&...); };
template<class T,class...R> inline constexpr bool satisfies_v=rules<T,R...>::value;
template<class T,class...R> constexpr bool satisfies(){return satisfies_v<T,R...>;}
template<class T,class D,class...R> inline constexpr bool satisfies_with_description_v=described_rules<T,D,R...>::value;
}
