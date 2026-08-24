#pragma once
#include "rules.hpp"
#include "type_name.hpp"
#include <sstream>
namespace meta_audit { template<class T,class...R> void require(){static_assert(satisfies_v<T,R...>,"meta_audit rule violation");} template<class T,class...R> std::string rule_report(){std::ostringstream o; o<<"Type "<<type_name<T>()<<" rules: "<<(satisfies_v<T,R...>?"satisfied":"violated"); return o.str();} }
