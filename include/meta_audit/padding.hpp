#pragma once
#include "layout.hpp"
namespace meta_audit { template<class T,class Description> std::size_t total_padding(){return make_layout<T,Description>().total_padding;} }
