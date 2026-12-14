#include "xp2/GameCore/City/Resources.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28b2d10
GameCore::City::Resources & Resources::operator=(const GameCore::City::Resources &) {
    /* XP2 assembly
    0x28b2d10: push   r14
    0x28b2d12: push   rbx
    0x28b2d13: push   rax
    0x28b2d14: mov    rbx,rsi
    0x28b2d17: mov    r14,rdi
    0x28b2d1a: call   1fb69a0 <GameCore::ParentPtr<GameCore::City::Instance>::operator=(GameCore::ParentPtr<GameCore::City::Instance> const&)@plt>
    0x28b2d1f: movups xmm0,XMMWORD PTR [rbx+0x8]
    0x28b2d23: movups XMMWORD PTR [r14+0x8],xmm0
    0x28b2d28: lea    rdi,[r14+0x18]
    0x28b2d2c: lea    rsi,[rbx+0x18]
    0x28b2d30: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x28b2d35: lea    rdi,[r14+0x30]
    0x28b2d39: lea    rsi,[rbx+0x30]
    0x28b2d3d: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x28b2d42: lea    rdi,[r14+0x48]
    0x28b2d46: lea    rsi,[rbx+0x48]
    0x28b2d4a: call   1f989f0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x28b2d4f: lea    rdi,[r14+0x68]
    0x28b2d53: add    rbx,0x68
    0x28b2d57: mov    rsi,rbx
    0x28b2d5a: call   1f989f0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x28b2d5f: mov    rax,r14
    0x28b2d62: add    rsp,0x8
    0x28b2d66: pop    rbx
    0x28b2d67: pop    r14
    0x28b2d69: ret
    */
    xp2::unimplemented(0x28b2d10);
}

// XP2 pending 0x28c6740
Resources::~Resources() {
    /* XP2 assembly
    0x28c6740: push   rbx
    0x28c6741: mov    rbx,rdi
    0x28c6744: lea    rdi,[rbx+0x68]
    0x28c6748: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x28c674d: lea    rdi,[rbx+0x48]
    0x28c6751: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x28c6756: lea    rdi,[rbx+0x30]
    0x28c675a: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28c675f: lea    rdi,[rbx+0x18]
    0x28c6763: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28c6768: mov    rdi,rbx
    0x28c676b: pop    rbx
    0x28c676c: jmp    1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    */
    xp2::unimplemented(0x28c6740);
}

// XP2 pending 0x28c6a40
void Resources::GetLocalResourceTypes(xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & resourceCounts, bool improved) const {
    /* XP2 assembly
    0x28c6a40: push   rbp
    0x28c6a41: push   r15
    0x28c6a43: push   r14
    0x28c6a45: push   r13
    0x28c6a47: push   r12
    0x28c6a49: push   rbx
    0x28c6a4a: sub    rsp,0x28
    0x28c6a4e: mov    DWORD PTR [rsp+0x10],edx
    0x28c6a52: mov    r14,rdi
    0x28c6a55: mov    QWORD PTR [rsp+0x8],rsi
    0x28c6a5a: mov    rdi,rsi
    0x28c6a5d: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x28c6a62: mov    ebx,eax
    0x28c6a64: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x28c6a69: mov    rdi,rax
    0x28c6a6c: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x28c6a71: cmp    ebx,eax
    0x28c6a73: jne    28c6bac
    0x28c6a79: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x28c6a7e: mov    rdi,rax
    0x28c6a81: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x28c6a86: mov    DWORD PTR [rsp+0x14],0x0
    0x28c6a8e: lea    rdx,[rsp+0x14]
    0x28c6a93: mov    rdi,QWORD PTR [rsp+0x8]
    0x28c6a98: mov    esi,eax
    0x28c6a9a: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x28c6a9f: mov    rdi,r14
    0x28c6aa2: call   1e2b310 <GameCore::City::Resources::GetCity() const@plt>
    0x28c6aa7: mov    rdi,rax
    0x28c6aaa: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x28c6aaf: mov    edi,eax
    0x28c6ab1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28c6ab6: mov    QWORD PTR [rsp+0x18],rax
    0x28c6abb: call   1f67cc0 <GameCore::City::CityHexspace::GetNumPlots()@plt>
    0x28c6ac0: mov    r13d,eax
    0x28c6ac3: test   r13d,r13d
    0x28c6ac6: jle    28c6bac
    0x28c6acc: xor    ebx,ebx
    0x28c6ace: xchg   ax,ax
    0x28c6ad0: mov    rdi,r14
    0x28c6ad3: call   1e8da00 <GameCore::ParentPtr<GameCore::City::Instance>::get() const@plt>
    0x28c6ad8: mov    rdi,rax
    0x28c6adb: mov    esi,ebx
    0x28c6add: call   1f0bc30 <GameCore::City::CityHexspace::GetPlotFromCityIndex(GameCore::City::Instance const*, int)@plt>
    0x28c6ae2: mov    r15,rax
    0x28c6ae5: test   r15,r15
    0x28c6ae8: je     28c6ba0
    0x28c6aee: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28c6af3: mov    rdi,rax
    0x28c6af6: call   1eb30d0 <GameCore::Map::Instance::GetCityPlots() const@plt>
    0x28c6afb: mov    rbp,rax
    0x28c6afe: lea    r12,[rsp+0x20]
    0x28c6b03: mov    rdi,r12
    0x28c6b06: mov    rsi,r15
    0x28c6b09: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x28c6b0e: mov    rdi,rbp
    0x28c6b11: mov    rsi,r12
    0x28c6b14: call   1ef1b50 <GameCore::Map::CityPlots::GetWorkingCity(GameCore::PlotCoord) const@plt>
    0x28c6b19: test   rax,rax
    0x28c6b1c: je     28c6ba0
    0x28c6b22: mov    rdi,rax
    0x28c6b25: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x28c6b2a: mov    ebp,eax
    0x28c6b2c: mov    rdi,r14
    0x28c6b2f: call   1e2b310 <GameCore::City::Resources::GetCity() const@plt>
    0x28c6b34: mov    rdi,rax
    0x28c6b37: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x28c6b3c: cmp    ebp,eax
    0x28c6b3e: jne    28c6ba0
    0x28c6b40: mov    rdi,QWORD PTR [rsp+0x18]
    0x28c6b45: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x28c6b4a: mov    rbp,rax
    0x28c6b4d: mov    rdi,r15
    0x28c6b50: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x28c6b55: mov    rdi,rbp
    0x28c6b58: mov    esi,eax
    0x28c6b5a: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x28c6b5f: mov    r12d,eax
    0x28c6b62: cmp    r12d,0xffffffff
    0x28c6b66: je     28c6ba0
    0x28c6b68: cmp    BYTE PTR [rsp+0x10],0x0
    0x28c6b6d: je     28c6b88
    0x28c6b6f: mov    rdi,r15
    0x28c6b72: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x28c6b77: cmp    eax,0xffffffff
    0x28c6b7a: je     28c6ba0
    0x28c6b7c: mov    rdi,r15
    0x28c6b7f: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x28c6b84: test   al,al
    0x28c6b86: jne    28c6ba0
    0x28c6b88: movsxd rsi,r12d
    0x28c6b8b: mov    rdi,QWORD PTR [rsp+0x8]
    0x28c6b90: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x28c6b95: add    DWORD PTR [rax],0x1
    0x28c6b98: nop    DWORD PTR [rax+rax*1+0x0]
    0x28c6ba0: add    ebx,0x1
    0x28c6ba3: cmp    r13d,ebx
    0x28c6ba6: jne    28c6ad0
    0x28c6bac: add    rsp,0x28
    0x28c6bb0: pop    rbx
    0x28c6bb1: pop    r12
    0x28c6bb3: pop    r13
    0x28c6bb5: pop    r14
    0x28c6bb7: pop    r15
    0x28c6bb9: pop    rbp
    0x28c6bba: ret
    */
    xp2::unimplemented(0x28c6a40);
}

// XP2 pending 0x28c6d10
xp2::Type<"AutoVariableString"> Resources::toString() const {
    /* XP2 assembly
    0x28c6d10: push   r14
    0x28c6d12: push   rbx
    0x28c6d13: push   rax
    0x28c6d14: mov    rbx,rdi
    0x28c6d17: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c6d1c: lea    rsi,[rip+0x53602f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x28c6d23: mov    rdi,rbx
    0x28c6d26: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x28c6d2b: mov    rax,rbx
    0x28c6d2e: add    rsp,0x8
    0x28c6d32: pop    rbx
    0x28c6d33: pop    r14
    0x28c6d35: ret
    0x28c6d36: mov    r14,rax
    0x28c6d39: mov    rdi,rbx
    0x28c6d3c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c6d41: mov    rdi,r14
    0x28c6d44: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28c6d10);
}

} // namespace xp2::GameCore::City
