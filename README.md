# meta_audit

`meta_audit` est une bibliothèque C++20 header-only pour inspecter les propriétés de types, fonctions et layouts.

## Fonctionnalités
Traits et concepts de sûreté, `type_list`, traits de fonctions, règles composables, rapports de layout et description explicite des champs par pointeurs-membres.

## Construction et installation
```sh
cmake -S . -B build -DMETA_AUDIT_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
cmake --install build --prefix /usr/local
```

## Usage
```cpp
struct Packet { std::uint8_t type; std::uint32_t length; };
using D=meta_audit::description<Packet,
 meta_audit::member<&Packet::type,"type">,
 meta_audit::member<&Packet::length,"length">>;
auto report=meta_audit::inspect<Packet,D>(); std::cout<<report.print();
```
C++20 accepte les `fixed_string` structurels comme NTTP : c'est le choix portable utilisé ici pour les noms. Il n'existe pas de réflexion statique native en C++20; les membres doivent donc être déclarés explicitement.

Les offsets sont calculés sur un objet concret par arithmétique d'adresses. Pour les types standard-layout cela correspond aux règles usuelles du langage; pour les types non standard-layout, l'information est indicative et ne doit pas être utilisée comme contrat ABI. Le padding dépend du compilateur, de l'architecture et des options. Trivially-copyable ne garantit pas une sérialisation réseau : endianness, alignement et représentation peuvent différer.

Les règles disponibles incluent standard-layout, trivially-copyable/destructible, taille, alignement et binary-safe. Les concepts s'utilisent avec `requires`. Une roadmap possible est l'ajout de diagnostics par règle plus détaillés et de descriptions de bases.
