#include "GameCore/Map/Feature/Volcano.hpp"

#include "AutoVariableString.hpp"

namespace GameCore::Map::Feature {

// XP2 pending 0x2dd99d0
AutoVariableString NaturalWonderVolcano::toString() const {
    /* XP2 assembly
    0x2dd99d0: push   r14
    0x2dd99d2: push   rbx
    0x2dd99d3: push   rax
    0x2dd99d4: mov    r14,rsi
    0x2dd99d7: mov    rbx,rdi
    0x2dd99da: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dd99df: mov    esi,0x100
    0x2dd99e4: mov    rdi,rbx
    0x2dd99e7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dd99ec: mov    edx,DWORD PTR [r14+0x8]
    0x2dd99f0: lea    rsi,[rip+0x1c2ee0]        # 2f9c8d7 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x587>
    0x2dd99f7: xor    eax,eax
    0x2dd99f9: mov    rdi,rbx
    0x2dd99fc: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dd9a01: mov    rax,rbx
    0x2dd9a04: add    rsp,0x8
    0x2dd9a08: pop    rbx
    0x2dd9a09: pop    r14
    0x2dd9a0b: ret
    0x2dd9a0c: mov    r14,rax
    0x2dd9a0f: mov    rdi,rbx
    0x2dd9a12: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dd9a17: mov    rdi,r14
    0x2dd9a1a: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dd99d0);
}

// XP2 pending 0x2dd9940
AutoVariableString Volcano::toString() const {
    /* XP2 assembly
    0x2dd9940: push   rbp
    0x2dd9941: push   r15
    0x2dd9943: push   r14
    0x2dd9945: push   r13
    0x2dd9947: push   r12
    0x2dd9949: push   rbx
    0x2dd994a: push   rax
    0x2dd994b: mov    rbp,rsi
    0x2dd994e: mov    rbx,rdi
    0x2dd9951: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dd9956: mov    esi,0x100
    0x2dd995b: mov    rdi,rbx
    0x2dd995e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dd9963: mov    r14d,DWORD PTR [rbp+0x8]
    0x2dd9967: mov    r15d,DWORD PTR [rbp+0xc]
    0x2dd996b: mov    r12d,DWORD PTR [rbp+0x10]
    0x2dd996f: mov    r13d,DWORD PTR [rbp+0x14]
    0x2dd9973: add    rbp,0x18
    0x2dd9977: mov    rdi,rbp
    0x2dd997a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dd997f: mov    QWORD PTR [rsp],rax
    0x2dd9983: lea    rsi,[rip+0x1c2eed]        # 2f9c877 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x527>
    0x2dd998a: xor    eax,eax
    0x2dd998c: mov    rdi,rbx
    0x2dd998f: mov    edx,r14d
    0x2dd9992: mov    ecx,r15d
    0x2dd9995: mov    r8d,r12d
    0x2dd9998: mov    r9d,r13d
    0x2dd999b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dd99a0: mov    rax,rbx
    0x2dd99a3: add    rsp,0x8
    0x2dd99a7: pop    rbx
    0x2dd99a8: pop    r12
    0x2dd99aa: pop    r13
    0x2dd99ac: pop    r14
    0x2dd99ae: pop    r15
    0x2dd99b0: pop    rbp
    0x2dd99b1: ret
    0x2dd99b2: mov    rbp,rax
    0x2dd99b5: mov    rdi,rbx
    0x2dd99b8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dd99bd: mov    rdi,rbp
    0x2dd99c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2dd9940);
}

// Linux XP2 RVA 0x2de2e00
Volcano& Volcano::operator=(const Volcano&) = default;

// Linux XP2 RVA 0x2ddd1c0
Volcano& Volcano::operator=(Volcano&&) noexcept = default;

// Linux XP2 RVA 0x2dd9430
// Linux XP2 RVA 0x2dd9a20
Volcano::~Volcano() = default;

// Linux XP2 RVA 0x2de22d0
NaturalWonderVolcano& NaturalWonderVolcano::operator=(const NaturalWonderVolcano&) = default;

// Linux XP2 RVA 0x2dde7a0
NaturalWonderVolcano& NaturalWonderVolcano::operator=(NaturalWonderVolcano&&) noexcept = default;

// Linux XP2 RVA 0x2dd9810
// Linux XP2 RVA 0x2dd9a60
NaturalWonderVolcano::~NaturalWonderVolcano() = default;

Volcano::Volcano(Simulation::World::Id kind, Simulation::World::Id center, Simulation::World::Id active, std::vector<Simulation::World::Id> plots,
        std::vector<Simulation::World::Eruption> history, std::uint32_t civ,
        std::vector<Simulation::World::Id> periods, std::vector<Simulation::World::Id> chances)
    : type{kind}, plot(center), discovering_civ(civ), active_since(active),
      eruptions(history.data(), history.data() + history.size()), affected_plots(plots.data(), plots.data() + plots.size()) {
    for (int raw : periods) periods_q8.push_back(FixedPointT<8>::FromRaw(raw));
    for (int raw : chances) chances_q8.push_back(FixedPointT<8>::FromRaw(raw));
}

NaturalWonderVolcano::NaturalWonderVolcano(Simulation::World::Id kind, std::vector<Simulation::World::Id> tiles,
        std::vector<Simulation::World::Eruption> history)
    : feature{kind}, plots(tiles.data(), tiles.data() + tiles.size()), eruptions(history.data(), history.data() + history.size()) {}

} // namespace GameCore::Map::Feature
