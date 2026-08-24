#pragma once
#include <concepts>
#include <type_traits>
#include <utility>
namespace meta_audit {
template<class T> concept StandardLayout=std::is_standard_layout_v<T>;
template<class T> concept TriviallyCopyable=std::is_trivially_copyable_v<T>;
template<class T> concept BinarySafe=std::is_trivially_copyable_v<T> && std::is_standard_layout_v<T>;
template<class T> concept DefaultInitializable=std::is_default_constructible_v<T>;
template<class T> concept NothrowMovable=std::is_nothrow_move_constructible_v<T>;
template<class F,class... A> concept InvocableWith=std::invocable<F,A...>;
}
