#include "xp2/GameCore/Formation/Instance.hpp"

namespace xp2::GameCore::Formation {

// XP2 pending 0x293bdf0
Instance::~Instance() {
    /* XP2 assembly
    0x293bdf0: push   r15
    0x293bdf2: push   r14
    0x293bdf4: push   r12
    0x293bdf6: push   rbx
    0x293bdf7: push   rax
    0x293bdf8: mov    r12,rdi
    0x293bdfb: lea    r15,[r12+0x230]
    0x293be03: mov    rdi,r15
    0x293be06: call   1fad490 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >, GameCore::Formation::Instance>::edit()@plt>
    0x293be0b: mov    rdi,rax
    0x293be0e: call   1ec16f0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::begin()@plt>
    0x293be13: mov    rbx,rax
    0x293be16: mov    rdi,r15
    0x293be19: call   1fad490 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >, GameCore::Formation::Instance>::edit()@plt>
    0x293be1e: mov    rdi,rax
    0x293be21: call   1e4fc40 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::end()@plt>
    0x293be26: mov    r14,rax
    0x293be29: cmp    rbx,r14
    0x293be2c: je     293be5f
    0x293be2e: xchg   ax,ax
    0x293be30: mov    rdi,QWORD PTR [r12+0x98]
    0x293be38: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x293be3d: mov    esi,DWORD PTR [rbx]
    0x293be3f: mov    rdi,rax
    0x293be42: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x293be47: test   rax,rax
    0x293be4a: je     293be56
    0x293be4c: xor    esi,esi
    0x293be4e: mov    rdi,rax
    0x293be51: call   1f362e0 <GameCore::Unit::Instance::SetFormation(GameCore::Formation::Instance*)@plt>
    0x293be56: add    rbx,0x4
    0x293be5a: cmp    r14,rbx
    0x293be5d: jne    293be30
    0x293be5f: mov    rdi,r15
    0x293be62: call   1fa5c30 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293be67: lea    rdi,[r12+0x218]
    0x293be6f: call   1f8c5c0 <FAutoVariable<GameCore::PlotCoord, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293be74: lea    rdi,[r12+0x1f0]
    0x293be7c: call   1f1b020 <FAutoVariable<GameCore::Pathfinder::ResultNodeArray, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293be81: lea    rdi,[r12+0x1d8]
    0x293be89: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293be8e: lea    rdi,[r12+0x1c0]
    0x293be96: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293be9b: lea    rdi,[r12+0x1a8]
    0x293bea3: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bea8: lea    rdi,[r12+0x190]
    0x293beb0: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293beb5: lea    rdi,[r12+0x178]
    0x293bebd: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bec2: lea    rdi,[r12+0x160]
    0x293beca: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293becf: lea    rdi,[r12+0x148]
    0x293bed7: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bedc: lea    rdi,[r12+0x130]
    0x293bee4: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bee9: lea    rdi,[r12+0x118]
    0x293bef1: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bef6: lea    rdi,[r12+0x100]
    0x293befe: call   1f18a30 <FAutoVariable<GameCore::DomainTypes, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bf03: lea    rdi,[r12+0xe8]
    0x293bf0b: call   1eb5310 <FAutoVariable<FixedPointT<8u>, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bf10: lea    rdi,[r12+0xd0]
    0x293bf18: call   1f38e90 <FAutoVariable<GameCore::PlayerTypes, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bf1d: lea    rdi,[r12+0xb8]
    0x293bf25: call   1f8c5c0 <FAutoVariable<GameCore::PlotCoord, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bf2a: lea    rdi,[r12+0xa0]
    0x293bf32: call   1ecee70 <FAutoVariable<unsigned int, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bf37: mov    rdi,r12
    0x293bf3a: add    rsp,0x8
    0x293bf3e: pop    rbx
    0x293bf3f: pop    r12
    0x293bf41: pop    r14
    0x293bf43: pop    r15
    0x293bf45: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x293bf4a: jmp    293bf4e
    0x293bf4c: jmp    293bf4e
    0x293bf4e: mov    r14,rax
    0x293bf51: mov    rdi,r15
    0x293bf54: call   1fa5c30 <FAutoVariable<Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bf59: lea    rdi,[r12+0x218]
    0x293bf61: call   1f8c5c0 <FAutoVariable<GameCore::PlotCoord, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bf66: lea    rdi,[r12+0x1f0]
    0x293bf6e: call   1f1b020 <FAutoVariable<GameCore::Pathfinder::ResultNodeArray, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bf73: lea    rdi,[r12+0x1d8]
    0x293bf7b: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bf80: lea    rdi,[r12+0x1c0]
    0x293bf88: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bf8d: lea    rdi,[r12+0x1a8]
    0x293bf95: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bf9a: lea    rdi,[r12+0x190]
    0x293bfa2: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bfa7: lea    rdi,[r12+0x178]
    0x293bfaf: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bfb4: lea    rdi,[r12+0x160]
    0x293bfbc: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bfc1: lea    rdi,[r12+0x148]
    0x293bfc9: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bfce: lea    rdi,[r12+0x130]
    0x293bfd6: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bfdb: lea    rdi,[r12+0x118]
    0x293bfe3: call   1e096a0 <FAutoVariable<bool, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bfe8: lea    rdi,[r12+0x100]
    0x293bff0: call   1f18a30 <FAutoVariable<GameCore::DomainTypes, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293bff5: lea    rdi,[r12+0xe8]
    0x293bffd: call   1eb5310 <FAutoVariable<FixedPointT<8u>, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293c002: lea    rdi,[r12+0xd0]
    0x293c00a: call   1f38e90 <FAutoVariable<GameCore::PlayerTypes, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293c00f: lea    rdi,[r12+0xb8]
    0x293c017: call   1f8c5c0 <FAutoVariable<GameCore::PlotCoord, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293c01c: lea    rdi,[r12+0xa0]
    0x293c024: call   1ecee70 <FAutoVariable<unsigned int, GameCore::Formation::Instance>::~FAutoVariable()@plt>
    0x293c029: mov    rdi,r12
    0x293c02c: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x293c031: mov    rdi,r14
    0x293c034: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x293bdf0);
}

} // namespace xp2::GameCore::Formation
