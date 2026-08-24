#pragma once
#include <type_traits>
namespace meta_audit {
template<class T> inline constexpr bool is_standard_layout_v=std::is_standard_layout_v<T>;
template<class T> inline constexpr bool is_trivially_copyable_v=std::is_trivially_copyable_v<T>;
template<class T> inline constexpr bool is_trivially_destructible_v=std::is_trivially_destructible_v<T>;
template<class T> inline constexpr bool is_default_initializable_v=std::is_default_constructible_v<T>;
template<class T> inline constexpr bool is_nothrow_move_constructible_v=std::is_nothrow_move_constructible_v<T>;
template<class T> inline constexpr bool is_binary_copyable_v=std::is_trivially_copyable_v<T> && std::is_standard_layout_v<T>;
}
