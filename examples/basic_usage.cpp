#include <meta_audit/meta_audit.hpp>
#include <cstdint>
#include <iostream>
struct Packet { std::uint8_t type; std::uint32_t length; std::uint16_t flags; };
using PacketDescription=meta_audit::description<Packet,meta_audit::member<&Packet::type,"type">,meta_audit::member<&Packet::length,"length">,meta_audit::member<&Packet::flags,"flags">>;
template<meta_audit::StandardLayout T> std::size_t safe_size(){return sizeof(T);}
int main(){auto r=meta_audit::inspect<Packet,PacketDescription>(); std::cout<<r.print(); static_assert(meta_audit::satisfies_v<Packet,meta_audit::require_standard_layout,meta_audit::require_trivially_copyable>); std::cout<<"safe size: "<<safe_size<Packet>()<<"\n"; /* static_assert(meta_audit::satisfies_v<Packet,meta_audit::exact_size<1>>); */}
