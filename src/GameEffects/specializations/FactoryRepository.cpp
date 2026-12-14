// XP2 GameEffects::FactoryRepository
// Original specialization sites, retained for comparison with the shared template.

// GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >::Register(unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> const&)
// src/c6/modifiers/modifier_system.cpp
// // Linux XP2 RVA 0x241b900
// bool ModifierLibrary::Register(std::uint32_t type, const std::shared_ptr<DynamicModifierFactory>& factory) {
//     return factory && factories.emplace(type, factory).second;
// }

#include "GameEffects/specializations/FactoryRepository.hpp"

namespace GameEffects {

// XP2 pending 0x241b8a0
FactoryRepository<xp2::Type<"unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory>">>::FactoryRepository() {
    /* XP2 assembly
    0x241b8a0: jmp    1e83c00 <std::MSVC2012::unordered_map<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory>, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, std::__1::shared_ptr<GameEffects::IModifierFactory> > > >::unordered_map()@plt>
    */
    xp2::unimplemented(0x241b8a0);
}

// XP2 pending 0x241b8b0
FactoryRepository<xp2::Type<"unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory>">>::~FactoryRepository() {
    /* XP2 assembly
    0x241b8b0: jmp    1e0c170 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory>, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, std::__1::shared_ptr<GameEffects::IModifierFactory> > >, false> >::~_Hash()@plt>
    */
    xp2::unimplemented(0x241b8b0);
}

// XP2 pending 0x24399c0
xp2::Type<"std::__1::shared_ptr<GameEffects::IModifierFactory>"> FactoryRepository<xp2::Type<"unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory>">>::Find(unsigned int typeId) const {
    /* XP2 assembly
    0x24399c0: push   r15
    0x24399c2: push   r14
    0x24399c4: push   rbx
    0x24399c5: sub    rsp,0x10
    0x24399c9: mov    r15,rsi
    0x24399cc: mov    r14,rdi
    0x24399cf: mov    DWORD PTR [rsp+0xc],edx
    0x24399d3: lea    rsi,[rsp+0xc]
    0x24399d8: mov    rdi,r15
    0x24399db: call   1e12650 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory>, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, std::__1::shared_ptr<GameEffects::IModifierFactory> > >, false> >::find(unsigned int const&) const@plt>
    0x24399e0: mov    rbx,rax
    0x24399e3: mov    rdi,r15
    0x24399e6: call   1f88610 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory>, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, std::__1::shared_ptr<GameEffects::IModifierFactory> > >, false> >::end() const@plt>
    0x24399eb: cmp    rbx,rax
    0x24399ee: je     2439a0f
    0x24399f0: mov    rax,QWORD PTR [rbx+0x18]
    0x24399f4: mov    QWORD PTR [r14],rax
    0x24399f7: mov    rax,QWORD PTR [rbx+0x20]
    0x24399fb: mov    QWORD PTR [r14+0x8],rax
    0x24399ff: test   rax,rax
    0x2439a02: je     2439a16
    0x2439a04: lock add QWORD PTR [rax+0x8],0x1
    0x2439a0d: jmp    2439a16
    0x2439a0f: xorps  xmm0,xmm0
    0x2439a12: movups XMMWORD PTR [r14],xmm0
    0x2439a16: mov    rax,r14
    0x2439a19: add    rsp,0x10
    0x2439a1d: pop    rbx
    0x2439a1e: pop    r14
    0x2439a20: pop    r15
    0x2439a22: ret
    */
    xp2::unimplemented(0x24399c0);
}

} // namespace GameEffects
