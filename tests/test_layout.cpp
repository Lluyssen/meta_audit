#include <meta_audit/meta_audit.hpp>
#include <cstdint>
struct P{std::uint8_t a; std::uint32_t b;}; using D=meta_audit::description<P,meta_audit::member<&P::a,"a">,meta_audit::member<&P::b,"b">>; int main(){auto r=meta_audit::inspect<P,D>(); return (r.fields.size()==2&&r.padding_between_fields>0)?0:1;}
