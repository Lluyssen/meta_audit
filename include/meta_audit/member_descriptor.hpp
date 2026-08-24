#pragma once
#include <cstddef>
#include <string_view>
#include <type_traits>
namespace meta_audit {
template<std::size_t N> struct fixed_string { char value[N]{}; constexpr fixed_string(char const(&s)[N]){for(std::size_t i=0;i<N;++i)value[i]=s[i];} constexpr operator std::string_view() const{return {value,N-1};} };
template<auto Ptr,fixed_string Name> struct member { static constexpr auto pointer=Ptr; static constexpr auto name=Name; };
template<auto> struct member_pointer_traits; template<class C,class M,M C::*P> struct member_pointer_traits<P>{using class_type=C; using member_type=M;};
template<auto Ptr,fixed_string Name> using member_type_t=typename member_pointer_traits<Ptr>::member_type;
template<class T,class D> std::size_t member_offset(){ T object{}; auto base=reinterpret_cast<unsigned char const*>(&object); auto field=reinterpret_cast<unsigned char const*>(&(object.*D::pointer)); return static_cast<std::size_t>(field-base); }
template<auto Ptr,fixed_string Name> struct field_layout { std::string_view name=Name; std::size_t offset{}; std::size_t size=sizeof(member_type_t<Ptr,Name>); std::size_t alignment=alignof(member_type_t<Ptr,Name>); };
}
