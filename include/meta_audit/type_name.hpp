#pragma once
#include <string_view>
namespace meta_audit {
namespace detail { constexpr std::string_view extract(std::string_view s) { auto p=s.find("T = "); if(p!=std::string_view::npos){p+=4; auto e=s.find(';',p); if(e==std::string_view::npos) e=s.find(']',p); return s.substr(p,e-p);} p=s.find("with T = "); if(p!=std::string_view::npos){p+=9; auto e=s.find(';',p); return s.substr(p,e-p);} return s; } }
template<class T> constexpr std::string_view type_name(){
#if defined(_MSC_VER)
 std::string_view s=__FUNCSIG__; auto p=s.find("type_name<")+10; auto e=s.find(">(void)",p); return s.substr(p,e-p);
#elif defined(__clang__) || defined(__GNUC__)
 return detail::extract(__PRETTY_FUNCTION__);
#else
 return "unknown";
#endif
}
}
