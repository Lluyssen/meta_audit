#pragma once
#include "member_descriptor.hpp"
#include "traits.hpp"
#include "type_name.hpp"
#include <array>
#include <string>
#include <tuple>
#include <vector>
#include <cstddef>
#include <sstream>
#include <algorithm>
namespace meta_audit {
template<class T,class... D> struct description { using type=T; static constexpr auto members=std::tuple{D{}...}; };
struct layout_report { std::string type_name; std::size_t object_size{},object_alignment{},described_fields_size{},padding_between_fields{},trailing_padding{},total_padding{}; bool standard_layout{},trivially_copyable{}; struct field_record { std::string_view name; std::size_t offset{},size{},alignment{}; }; std::vector<field_record> fields; std::string print() const {std::ostringstream o; o<<"Type: "<<type_name<<"\nSize: "<<object_size<<" bytes\nAlignment: "<<object_alignment<<" bytes\nStandard layout: "<<(standard_layout?"yes":"no")<<"\nTrivially copyable: "<<(trivially_copyable?"yes":"no")<<"\nPadding between fields: "<<padding_between_fields<<" bytes\nTrailing padding: "<<trailing_padding<<" bytes\nTotal padding: "<<total_padding<<" bytes\n\nFields:\n"; for(auto const& f:fields)o<<"- "<<f.name<<": offset="<<f.offset<<", size="<<f.size<<"\n"; return o.str(); }};
template<class T,class Desc> layout_report make_layout(){ layout_report r{std::string(type_name<T>()),sizeof(T),alignof(T),0,0,0,0,is_standard_layout_v<T>,is_trivially_copyable_v<T>,{}}; std::apply([&](auto... d){((r.fields.push_back({d.name,member_offset<T,decltype(d)>(),sizeof(typename member_pointer_traits<decltype(d)::pointer>::member_type),alignof(typename member_pointer_traits<decltype(d)::pointer>::member_type)})),...);},Desc::members); std::sort(r.fields.begin(),r.fields.end(),[](auto&a,auto&b){return a.offset<b.offset;}); for(auto const&f:r.fields)r.described_fields_size+=f.size; for(std::size_t i=1;i<r.fields.size();++i){auto end=r.fields[i-1].offset+r.fields[i-1].size;if(r.fields[i].offset>end)r.padding_between_fields+=r.fields[i].offset-end;} if(!r.fields.empty()){auto end=r.fields.back().offset+r.fields.back().size;if(r.object_size>end)r.trailing_padding=r.object_size-end;} r.total_padding=r.padding_between_fields+r.trailing_padding; return r; }
}
