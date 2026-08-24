#pragma once
#include <cstddef>
#include <type_traits>
#include <tuple>
namespace meta_audit {
template<class... Ts> struct type_list { static constexpr std::size_t size=sizeof...(Ts); template<class T> static constexpr bool contains= (std::is_same_v<T,Ts>||...); template<class T> static consteval std::size_t index_of(){ constexpr bool x[]={std::is_same_v<T,Ts>...}; for(std::size_t i=0;i<size;++i) if(x[i]) return i; return size; } template<std::size_t I> using type_at=std::tuple_element_t<I,std::tuple<Ts...>>; };
template<class A,class B> struct concat_impl; template<class...A,class...B> struct concat_impl<type_list<A...>,type_list<B...>>{using type=type_list<A...,B...>;}; template<class A,class B> using concat=typename concat_impl<A,B>::type;
template<template<class>class F,class L> struct transform_impl; template<template<class>class F,class...Ts> struct transform_impl<F,type_list<Ts...>>{using type=type_list<typename F<Ts>::type...>;}; template<template<class>class F,class L> using transform=typename transform_impl<F,L>::type;
template<template<class>class P,class L> struct filter_impl; template<template<class>class P> struct filter_impl<P,type_list<>>{using type=type_list<>;}; template<template<class>class P,class T,class...Ts> struct filter_impl<P,type_list<T,Ts...>>{using tail=typename filter_impl<P,type_list<Ts...>>::type; using type=std::conditional_t<P<T>::value,concat<type_list<T>,tail>,tail>;}; template<template<class>class P,class L> using filter=typename filter_impl<P,L>::type;
}
