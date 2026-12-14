#include "xp2/GameCore/Map/Feature/Manager.hpp"

namespace xp2::GameCore::Map::Feature {

// XP2 pending 0x2dd2a70
const GameCore::Map::Feature::Manager & Manager::Get(const GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2dd2a70: push   rax
    0x2dd2a71: add    rdi,0x8
    0x2dd2a75: mov    rax,QWORD PTR [rip+0xd43924]        # 3b163a0 <GameCore::Map::Feature::Manager::ms_uiComponentIndex-0xea2ec>
    0x2dd2a7c: mov    esi,DWORD PTR [rax]
    0x2dd2a7e: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2dd2a83: pop    rcx
    0x2dd2a84: ret
    */
    xp2::unimplemented(0x2dd2a70);
}

// XP2 pending 0x2dd2a90
const GameCore::Map::Feature::Manager & Manager::Get(const GameCore::Map::IInstance & kParent) {
    /* XP2 assembly
    0x2dd2a90: push   rax
    0x2dd2a91: add    rdi,0x8
    0x2dd2a95: mov    rax,QWORD PTR [rip+0xd43904]        # 3b163a0 <GameCore::Map::Feature::Manager::ms_uiComponentIndex-0xea2ec>
    0x2dd2a9c: mov    esi,DWORD PTR [rax]
    0x2dd2a9e: call   1e438f0 <CoreComponentContainer<GameCore::Map::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2dd2aa3: pop    rcx
    0x2dd2aa4: ret
    */
    xp2::unimplemented(0x2dd2a90);
}

// XP2 pending 0x2dd2ad0
GameCore::Map::Feature::Manager & Manager::Edit(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2dd2ad0: push   rax
    0x2dd2ad1: add    rdi,0x8
    0x2dd2ad5: mov    rax,QWORD PTR [rip+0xd438c4]        # 3b163a0 <GameCore::Map::Feature::Manager::ms_uiComponentIndex-0xea2ec>
    0x2dd2adc: mov    esi,DWORD PTR [rax]
    0x2dd2ade: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x2dd2ae3: pop    rcx
    0x2dd2ae4: ret
    */
    xp2::unimplemented(0x2dd2ad0);
}

// XP2 pending 0x2dd2af0
GameCore::Map::Feature::Manager & Manager::Edit(GameCore::Map::IInstance & kParent) {
    /* XP2 assembly
    0x2dd2af0: push   rax
    0x2dd2af1: add    rdi,0x8
    0x2dd2af5: mov    rax,QWORD PTR [rip+0xd438a4]        # 3b163a0 <GameCore::Map::Feature::Manager::ms_uiComponentIndex-0xea2ec>
    0x2dd2afc: mov    esi,DWORD PTR [rax]
    0x2dd2afe: call   1e5e090 <CoreComponentContainer<GameCore::Map::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x2dd2b03: pop    rcx
    0x2dd2b04: ret
    */
    xp2::unimplemented(0x2dd2af0);
}

// XP2 pending 0x2dd2b80
GameCore::Map::Feature::Manager * Manager::CreateComponent(GameCore::Map::IInstance * pkParent) {
    /* XP2 assembly
    0x2dd2b80: push   rbp
    0x2dd2b81: push   r14
    0x2dd2b83: push   rbx
    0x2dd2b84: mov    rbp,rdi
    0x2dd2b87: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2dd2b8c: mov    r14d,eax
    0x2dd2b8f: lea    rdx,[rip+0x1c97f3]        # 2f9c389 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x39>
    0x2dd2b96: mov    edi,0x258
    0x2dd2b9b: mov    ecx,0x1c9
    0x2dd2ba0: mov    r8d,0x33
    0x2dd2ba6: xor    r9d,r9d
    0x2dd2ba9: mov    esi,r14d
    0x2dd2bac: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2dd2bb1: mov    rbx,rax
    0x2dd2bb4: mov    rdi,rbx
    0x2dd2bb7: mov    rsi,rbp
    0x2dd2bba: call   1f3d150 <GameCore::Map::Feature::Manager::Manager(GameCore::Map::IInstance*)@plt>
    0x2dd2bbf: mov    rax,rbx
    0x2dd2bc2: pop    rbx
    0x2dd2bc3: pop    r14
    0x2dd2bc5: pop    rbp
    0x2dd2bc6: ret
    0x2dd2bc7: mov    rbp,rax
    0x2dd2bca: lea    rdx,[rip+0x1c97b8]        # 2f9c389 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x39>
    0x2dd2bd1: mov    ecx,0x1c9
    0x2dd2bd6: mov    r8d,0x33
    0x2dd2bdc: xor    r9d,r9d
    0x2dd2bdf: mov    rdi,rbx
    0x2dd2be2: mov    esi,r14d
    0x2dd2be5: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2dd2bea: mov    rdi,rbp
    0x2dd2bed: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dd2b80);
}

// XP2 pending 0x2dd2fd0
bool Manager::Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize) {
    /* XP2 assembly
    0x2dd2fd0: push   rbp
    0x2dd2fd1: push   r15
    0x2dd2fd3: push   r14
    0x2dd2fd5: push   r13
    0x2dd2fd7: push   r12
    0x2dd2fd9: push   rbx
    0x2dd2fda: sub    rsp,0x88
    0x2dd2fe1: mov    r12,rsi
    0x2dd2fe4: mov    r14,rdi
    0x2dd2fe7: lea    rsi,[rsp+0xc]
    0x2dd2fec: mov    rdi,r12
    0x2dd2fef: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2dd2ff4: cmp    DWORD PTR [rsp+0xc],0x3
    0x2dd2ff9: jg     2dd313d
    0x2dd2fff: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2dd3004: mov    rdi,rax
    0x2dd3007: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2dd300c: mov    r15d,eax
    0x2dd300f: lea    rbp,[rsp+0x10]
    0x2dd3014: mov    rdi,rbp
    0x2dd3017: call   1f15d20 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList()@plt>
    0x2dd301c: mov    DWORD PTR [rsp+0x48],0x0
    0x2dd3024: lea    rsi,[rsp+0x48]
    0x2dd3029: mov    rdi,rbp
    0x2dd302c: call   1e74050 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Initialize(int const&)@plt>
    0x2dd3031: lea    rbx,[r14+0xb8]
    0x2dd3038: mov    rdi,rbx
    0x2dd303b: call   1f59440 <FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>::edit()@plt>
    0x2dd3040: lea    rdx,[rsp+0x10]
    0x2dd3045: mov    rdi,rax
    0x2dd3048: mov    esi,r15d
    0x2dd304b: call   1eab660 <GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >::Initialize(int, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x2dd3050: lea    rdi,[rsp+0x48]
    0x2dd3055: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2dd305a: lea    rdi,[r14+0x178]
    0x2dd3061: call   1f5a460 <FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager>::edit()@plt>
    0x2dd3066: lea    rdx,[rsp+0x48]
    0x2dd306b: mov    rdi,rax
    0x2dd306e: mov    esi,r15d
    0x2dd3071: call   1ec5140 <GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >::Initialize(int, eastl::vector<int, eastl::allocator> const&)@plt>
    0x2dd3076: lea    rdi,[rsp+0x68]
    0x2dd307b: call   1eeb6b0 <eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>::vector()@plt>
    0x2dd3080: mov    QWORD PTR [rsp+0x30],r14
    0x2dd3085: lea    rsi,[rsp+0x68]
    0x2dd308a: mov    rdi,r12
    0x2dd308d: call   1eec500 <Serialization::IStream& Serialization::operator>><GameCore::Map::Feature::FeatureYields>(Serialization::IStream&, eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>&)@plt>
    0x2dd3092: lea    rbp,[rsp+0x68]
    0x2dd3097: mov    rdi,rbp
    0x2dd309a: call   1effcf0 <eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>::begin()@plt>
    0x2dd309f: mov    r14,rax
    0x2dd30a2: mov    rdi,rbp
    0x2dd30a5: call   1e586d0 <eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>::end()@plt>
    0x2dd30aa: mov    QWORD PTR [rsp+0x40],rax
    0x2dd30af: cmp    r14,rax
    0x2dd30b2: je     2dd311a
    0x2dd30b4: mov    QWORD PTR [rsp+0x38],rbx
    0x2dd30b9: mov    rdi,rbx
    0x2dd30bc: call   1f59440 <FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>::edit()@plt>
    0x2dd30c1: mov    esi,DWORD PTR [r14]
    0x2dd30c4: mov    rdi,rax
    0x2dd30c7: call   1f1f860 <GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >::operator[](int)@plt>
    0x2dd30cc: mov    rbp,rax
    0x2dd30cf: lea    rbx,[r14+0x8]
    0x2dd30d3: mov    rdi,rbx
    0x2dd30d6: call   1f80d30 <eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>::begin() const@plt>
    0x2dd30db: mov    r15,rax
    0x2dd30de: mov    rdi,rbx
    0x2dd30e1: call   1f8cbf0 <eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>::end() const@plt>
    0x2dd30e6: mov    r13,rax
    0x2dd30e9: cmp    r15,r13
    0x2dd30ec: je     2dd310a
    0x2dd30ee: xchg   ax,ax
    0x2dd30f0: mov    esi,DWORD PTR [r15]
    0x2dd30f3: mov    ebx,DWORD PTR [r15+0x4]
    0x2dd30f7: mov    rdi,rbp
    0x2dd30fa: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x2dd30ff: add    DWORD PTR [rax],ebx
    0x2dd3101: add    r15,0x8
    0x2dd3105: cmp    r13,r15
    0x2dd3108: jne    2dd30f0
    0x2dd310a: add    r14,0x28
    0x2dd310e: cmp    r14,QWORD PTR [rsp+0x40]
    0x2dd3113: mov    rbx,QWORD PTR [rsp+0x38]
    0x2dd3118: jne    2dd30b9
    0x2dd311a: lea    rdi,[rsp+0x68]
    0x2dd311f: call   1ee69f0 <eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>::~vector()@plt>
    0x2dd3124: lea    rdi,[rsp+0x48]
    0x2dd3129: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2dd312e: lea    rdi,[rsp+0x10]
    0x2dd3133: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x2dd3138: mov    r14,QWORD PTR [rsp+0x30]
    0x2dd313d: lea    rsi,[r14+0xb8]
    0x2dd3144: mov    edx,DWORD PTR [rsp+0xc]
    0x2dd3148: mov    DWORD PTR [rsp+0x10],0x4
    0x2dd3150: lea    rcx,[rsp+0x10]
    0x2dd3155: mov    rdi,r12
    0x2dd3158: mov    r8,rsi
    0x2dd315b: call   1f91020 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>, FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>&>(Serialization::IStream&, FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>&, int, int&&, FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>&)@plt>
    0x2dd3160: lea    rsi,[r14+0x118]
    0x2dd3167: mov    rdi,r12
    0x2dd316a: call   1e66290 <Serialization::IStream& operator>><eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>, GameCore::Map::Feature::Manager>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>, GameCore::Map::Feature::Manager>&)@plt>
    0x2dd316f: lea    rsi,[r14+0x148]
    0x2dd3176: mov    edx,DWORD PTR [rsp+0xc]
    0x2dd317a: mov    DWORD PTR [rsp+0x10],0x2
    0x2dd3182: lea    rcx,[rsp+0x10]
    0x2dd3187: mov    rdi,r12
    0x2dd318a: mov    r8,rsi
    0x2dd318d: call   1eac870 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager>, FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager>&>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager>&, int, int&&, FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager>&)@plt>
    0x2dd3192: lea    rsi,[r14+0x178]
    0x2dd3199: mov    edx,DWORD PTR [rsp+0xc]
    0x2dd319d: mov    DWORD PTR [rsp+0x10],0x5
    0x2dd31a5: lea    rcx,[rsp+0x10]
    0x2dd31aa: mov    rdi,r12
    0x2dd31ad: mov    r8,rsi
    0x2dd31b0: call   1f69cd0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager>, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager>&>(Serialization::IStream&, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager>&, int, int&&, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager>&)@plt>
    0x2dd31b5: lea    rsi,[r14+0x1d8]
    0x2dd31bc: mov    edx,DWORD PTR [rsp+0xc]
    0x2dd31c0: mov    DWORD PTR [rsp+0x10],0x6
    0x2dd31c8: lea    rcx,[rsp+0x10]
    0x2dd31cd: mov    rdi,r12
    0x2dd31d0: mov    r8,rsi
    0x2dd31d3: call   1f3c7b0 <Serialization::IStream& Serialization::ReadVersioned<FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager>, FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager>&>(Serialization::IStream&, FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager>&, int, int&&, FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager>&)@plt>
    0x2dd31d8: mov    rdi,r14
    0x2dd31db: call   1e6fa30 <GameCore::Map::Feature::Manager::RebuildVolcanoMap()@plt>
    0x2dd31e0: cmp    DWORD PTR [rsp+0xc],0x6
    0x2dd31e5: jg     2dd3241
    0x2dd31e7: lea    rbp,[r14+0x1e8]
    0x2dd31ee: mov    rdi,rbp
    0x2dd31f1: call   1fa9300 <eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>::begin() const@plt>
    0x2dd31f6: mov    rbx,rax
    0x2dd31f9: mov    rdi,rbp
    0x2dd31fc: call   1f6b070 <eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>::end() const@plt>
    0x2dd3201: mov    rbp,rax
    0x2dd3204: cmp    rbx,rbp
    0x2dd3207: je     2dd3241
    0x2dd3209: nop    DWORD PTR [rax+0x0]
    0x2dd3210: cmp    DWORD PTR [rbx+0x4],0xffffffff
    0x2dd3214: je     2dd3238
    0x2dd3216: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2dd321b: mov    rcx,QWORD PTR [rax]
    0x2dd321e: mov    esi,DWORD PTR [rbx]
    0x2dd3220: mov    rdi,rax
    0x2dd3223: call   QWORD PTR [rcx+0x40]
    0x2dd3226: test   rax,rax
    0x2dd3229: je     2dd3238
    0x2dd322b: mov    esi,0x1
    0x2dd3230: mov    rdi,rax
    0x2dd3233: call   1ec58b0 <GameCore::Map::Plot::Instance::SetFeatureAsVolatile(bool)@plt>
    0x2dd3238: add    rbx,0x8
    0x2dd323c: cmp    rbp,rbx
    0x2dd323f: jne    2dd3210
    0x2dd3241: mov    rdi,r14
    0x2dd3244: call   1f36a70 <GameCore::Map::Feature::Manager::CalculateSusceptibleTiles()@plt>
    0x2dd3249: mov    al,0x1
    0x2dd324b: add    rsp,0x88
    0x2dd3252: pop    rbx
    0x2dd3253: pop    r12
    0x2dd3255: pop    r13
    0x2dd3257: pop    r14
    0x2dd3259: pop    r15
    0x2dd325b: pop    rbp
    0x2dd325c: ret
    0x2dd325d: jmp    2dd327a
    0x2dd325f: mov    rbx,rax
    0x2dd3262: jmp    2dd3287
    0x2dd3264: mov    rbx,rax
    0x2dd3267: jmp    2dd3291
    0x2dd3269: mov    rbx,rax
    0x2dd326c: jmp    2dd3291
    0x2dd326e: mov    rbx,rax
    0x2dd3271: jmp    2dd3287
    0x2dd3273: mov    rbx,rax
    0x2dd3276: jmp    2dd3291
    0x2dd3278: jmp    2dd327a
    0x2dd327a: mov    rbx,rax
    0x2dd327d: lea    rdi,[rsp+0x68]
    0x2dd3282: call   1ee69f0 <eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>::~vector()@plt>
    0x2dd3287: lea    rdi,[rsp+0x48]
    0x2dd328c: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2dd3291: lea    rdi,[rsp+0x10]
    0x2dd3296: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x2dd329b: mov    rdi,rbx
    0x2dd329e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dd2fd0);
}

// XP2 pending 0x2dd35a0
bool Manager::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2dd35a0: push   r14
    0x2dd35a2: push   rbx
    0x2dd35a3: push   rax
    0x2dd35a4: mov    rbx,rsi
    0x2dd35a7: mov    r14,rdi
    0x2dd35aa: lea    rsi,[rip+0x1c8c97]        # 2f9c248 <GameCore::Map::Feature::Manager_CurrentVersion>
    0x2dd35b1: mov    rdi,rbx
    0x2dd35b4: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2dd35b9: lea    rsi,[r14+0xb8]
    0x2dd35c0: mov    rdi,rbx
    0x2dd35c3: call   1eb5740 <Serialization::OStream& operator<< <GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>(Serialization::OStream&, FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager> const&)@plt>
    0x2dd35c8: lea    rsi,[r14+0x118]
    0x2dd35cf: mov    rdi,rbx
    0x2dd35d2: call   1f61d20 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>, GameCore::Map::Feature::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>, GameCore::Map::Feature::Manager> const&)@plt>
    0x2dd35d7: lea    rsi,[r14+0x148]
    0x2dd35de: mov    rdi,rbx
    0x2dd35e1: call   1f01920 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager> const&)@plt>
    0x2dd35e6: lea    rsi,[r14+0x178]
    0x2dd35ed: mov    rdi,rbx
    0x2dd35f0: call   1ed58a0 <Serialization::OStream& operator<< <GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager>(Serialization::OStream&, FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager> const&)@plt>
    0x2dd35f5: lea    rsi,[r14+0x1d8]
    0x2dd35fc: mov    rdi,rbx
    0x2dd35ff: call   1e4d380 <Serialization::OStream& operator<< <eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager>(Serialization::OStream&, FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager> const&)@plt>
    0x2dd3604: mov    al,0x1
    0x2dd3606: add    rsp,0x8
    0x2dd360a: pop    rbx
    0x2dd360b: pop    r14
    0x2dd360d: ret
    */
    xp2::unimplemented(0x2dd35a0);
}

// XP2 pending 0x2dd54e0
void Manager::SendNotification(GameCore::NamedVolcanoTypes eVolcano, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded) {
    /* XP2 assembly
    0x2dd54e0: push   rbp
    0x2dd54e1: push   r15
    0x2dd54e3: push   r14
    0x2dd54e5: push   r13
    0x2dd54e7: push   r12
    0x2dd54e9: push   rbx
    0x2dd54ea: sub    rsp,0x358
    0x2dd54f1: mov    r12d,r9d
    0x2dd54f4: mov    QWORD PTR [rsp+0x10],r8
    0x2dd54f9: mov    QWORD PTR [rsp+0x18],rcx
    0x2dd54fe: mov    ebx,edx
    0x2dd5500: mov    r14d,esi
    0x2dd5503: mov    rbp,rdi
    0x2dd5506: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2dd550b: call   1f9baa0 <GameCore::Definitions::GetRandomEventDefinitions()@plt>
    0x2dd5510: mov    rdi,rax
    0x2dd5513: mov    esi,ebx
    0x2dd5515: call   1e46530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::Find(unsigned int) const@plt>
    0x2dd551a: mov    r15,rax
    0x2dd551d: mov    rdi,rbp
    0x2dd5520: mov    esi,r14d
    0x2dd5523: call   1e193f0 <GameCore::Map::Feature::Manager::GetVolcano(GameCore::NamedVolcanoTypes) const@plt>
    0x2dd5528: mov    rbx,rax
    0x2dd552b: mov    rax,QWORD PTR [rbp+0x0]
    0x2dd552f: lea    rdi,[rsp+0x8]
    0x2dd5534: mov    QWORD PTR [rsp+0x20],rbp
    0x2dd5539: mov    rsi,rbp
    0x2dd553c: mov    r13d,r14d
    0x2dd553f: mov    edx,r14d
    0x2dd5542: call   QWORD PTR [rax+0x90]
    0x2dd5548: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2dd554d: mov    rdi,rax
    0x2dd5550: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2dd5555: mov    QWORD PTR [rsp+0x38],r15
    0x2dd555a: test   r15,r15
    0x2dd555d: je     2dd5b53
    0x2dd5563: test   rbx,rbx
    0x2dd5566: je     2dd5b53
    0x2dd556c: mov    DWORD PTR [rsp+0x2c],eax
    0x2dd5570: lea    rdi,[rsp+0x158]
    0x2dd5578: call   1eeb740 <Localization::String::String()@plt>
    0x2dd557d: lea    rdi,[rsp+0xd8]
    0x2dd5585: call   1eeb740 <Localization::String::String()@plt>
    0x2dd558a: mov    rbx,QWORD PTR [rsp+0x38]
    0x2dd558f: mov    rdi,rbx
    0x2dd5592: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x2dd5597: test   eax,eax
    0x2dd5599: mov    r15d,r13d
    0x2dd559c: mov    r14,r12
    0x2dd559f: mov    QWORD PTR [rsp+0x30],r14
    0x2dd55a4: je     2dd5744
    0x2dd55aa: mov    rdi,rbx
    0x2dd55ad: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x2dd55b2: cmp    eax,0x1
    0x2dd55b5: jne    2dd58c6
    0x2dd55bb: lea    rsi,[rip+0x1c70c5]        # 2f9c687 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x337>
    0x2dd55c2: lea    rdi,[rsp+0x58]
    0x2dd55c7: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd55cc: lea    rdi,[rsp+0x158]
    0x2dd55d4: lea    rsi,[rsp+0x58]
    0x2dd55d9: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd55de: mov    rbx,QWORD PTR [rsp+0x18]
    0x2dd55e3: lea    rdi,[rsp+0x58]
    0x2dd55e8: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd55ed: lea    rsi,[rip+0x1c70c0]        # 2f9c6b4 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x364>
    0x2dd55f4: lea    rdi,[rsp+0x58]
    0x2dd55f9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd55fe: mov    rbp,QWORD PTR [rsp+0x10]
    0x2dd5603: lea    rdi,[rsp+0xd8]
    0x2dd560b: lea    rsi,[rsp+0x58]
    0x2dd5610: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd5615: mov    r12,QWORD PTR [rsp+0x20]
    0x2dd561a: lea    rdi,[rsp+0x58]
    0x2dd561f: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5624: mov    rax,QWORD PTR [r12]
    0x2dd5628: lea    rdi,[rsp+0x258]
    0x2dd5630: mov    rsi,r12
    0x2dd5633: mov    edx,r15d
    0x2dd5636: call   QWORD PTR [rax+0x88]
    0x2dd563c: lea    rdi,[rsp+0xd8]
    0x2dd5644: lea    rsi,[rsp+0x258]
    0x2dd564c: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2dd5651: lea    rdi,[rsp+0x258]
    0x2dd5659: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd565e: lea    rdi,[rsp+0xd8]
    0x2dd5666: mov    esi,ebx
    0x2dd5668: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd566d: lea    rdi,[rsp+0xd8]
    0x2dd5675: mov    esi,ebp
    0x2dd5677: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd567c: lea    rdi,[rsp+0xd8]
    0x2dd5684: mov    esi,r14d
    0x2dd5687: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd568c: lea    rdi,[rsp+0xd8]
    0x2dd5694: mov    esi,DWORD PTR [rsp+0x390]
    0x2dd569b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd56a0: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2dd56a5: mov    rdi,rax
    0x2dd56a8: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2dd56ad: mov    rbx,rax
    0x2dd56b0: mov    rdi,rbx
    0x2dd56b3: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2dd56b8: mov    rbp,rax
    0x2dd56bb: mov    rdi,rbx
    0x2dd56be: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2dd56c3: mov    r13,rax
    0x2dd56c6: cmp    rbp,r13
    0x2dd56c9: je     2dd5a5f
    0x2dd56cf: lea    r14,[rsp+0x8]
    0x2dd56d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2dd56e0: mov    rdi,QWORD PTR [rbp+0x0]
    0x2dd56e4: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2dd56e9: mov    rdi,rax
    0x2dd56ec: mov    rsi,r14
    0x2dd56ef: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2dd56f4: test   al,al
    0x2dd56f6: je     2dd5736
    0x2dd56f8: mov    rdi,QWORD PTR [rbp+0x0]
    0x2dd56fc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2dd5701: mov    ebx,eax
    0x2dd5703: mov    esi,0xdc849c3b
    0x2dd5708: lea    rdi,[rsp+0x48]
    0x2dd570d: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2dd5712: mov    rdx,QWORD PTR [rsp+0x48]
    0x2dd5717: lea    rdi,[rsp+0x58]
    0x2dd571c: mov    esi,ebx
    0x2dd571e: mov    rcx,r14
    0x2dd5721: lea    r8,[rsp+0x158]
    0x2dd5729: lea    r9,[rsp+0xd8]
    0x2dd5731: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2dd5736: add    rbp,0x8
    0x2dd573a: cmp    r13,rbp
    0x2dd573d: jne    2dd56e0
    0x2dd573f: jmp    2dd5a5f
    0x2dd5744: lea    rsi,[rip+0x1c6ee2]        # 2f9c62d <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x2dd>
    0x2dd574b: lea    rdi,[rsp+0x58]
    0x2dd5750: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd5755: lea    rdi,[rsp+0x158]
    0x2dd575d: lea    rsi,[rsp+0x58]
    0x2dd5762: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd5767: mov    rbx,QWORD PTR [rsp+0x18]
    0x2dd576c: lea    rdi,[rsp+0x58]
    0x2dd5771: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5776: lea    rsi,[rip+0x1c6edd]        # 2f9c65a <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x30a>
    0x2dd577d: lea    rdi,[rsp+0x58]
    0x2dd5782: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd5787: mov    rbp,QWORD PTR [rsp+0x10]
    0x2dd578c: lea    rdi,[rsp+0xd8]
    0x2dd5794: lea    rsi,[rsp+0x58]
    0x2dd5799: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd579e: mov    r12,QWORD PTR [rsp+0x20]
    0x2dd57a3: lea    rdi,[rsp+0x58]
    0x2dd57a8: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd57ad: mov    rax,QWORD PTR [r12]
    0x2dd57b1: lea    rdi,[rsp+0x2d8]
    0x2dd57b9: mov    rsi,r12
    0x2dd57bc: mov    edx,r15d
    0x2dd57bf: call   QWORD PTR [rax+0x88]
    0x2dd57c5: lea    rdi,[rsp+0xd8]
    0x2dd57cd: lea    rsi,[rsp+0x2d8]
    0x2dd57d5: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2dd57da: lea    rdi,[rsp+0x2d8]
    0x2dd57e2: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd57e7: lea    rdi,[rsp+0xd8]
    0x2dd57ef: mov    esi,ebx
    0x2dd57f1: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd57f6: lea    rdi,[rsp+0xd8]
    0x2dd57fe: mov    esi,ebp
    0x2dd5800: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd5805: lea    rdi,[rsp+0xd8]
    0x2dd580d: mov    esi,r14d
    0x2dd5810: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd5815: lea    rdi,[rsp+0xd8]
    0x2dd581d: mov    esi,DWORD PTR [rsp+0x390]
    0x2dd5824: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd5829: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2dd582e: mov    rdi,rax
    0x2dd5831: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2dd5836: mov    rbx,rax
    0x2dd5839: mov    rdi,rbx
    0x2dd583c: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2dd5841: mov    rbp,rax
    0x2dd5844: mov    rdi,rbx
    0x2dd5847: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2dd584c: mov    rbx,rax
    0x2dd584f: cmp    rbp,rbx
    0x2dd5852: je     2dd5a5f
    0x2dd5858: lea    r14,[rsp+0x8]
    0x2dd585d: nop    DWORD PTR [rax]
    0x2dd5860: mov    rdi,QWORD PTR [rbp+0x0]
    0x2dd5864: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2dd5869: mov    rdi,rax
    0x2dd586c: mov    rsi,r14
    0x2dd586f: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2dd5874: test   al,al
    0x2dd5876: je     2dd58b8
    0x2dd5878: mov    rdi,QWORD PTR [rbp+0x0]
    0x2dd587c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2dd5881: mov    r13d,eax
    0x2dd5884: mov    esi,0xab83acad
    0x2dd5889: lea    rdi,[rsp+0x50]
    0x2dd588e: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2dd5893: mov    rdx,QWORD PTR [rsp+0x50]
    0x2dd5898: lea    rdi,[rsp+0x58]
    0x2dd589d: mov    esi,r13d
    0x2dd58a0: mov    rcx,r14
    0x2dd58a3: lea    r8,[rsp+0x158]
    0x2dd58ab: lea    r9,[rsp+0xd8]
    0x2dd58b3: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2dd58b8: add    rbp,0x8
    0x2dd58bc: cmp    rbx,rbp
    0x2dd58bf: jne    2dd5860
    0x2dd58c1: jmp    2dd5a5f
    0x2dd58c6: mov    rdi,rbx
    0x2dd58c9: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x2dd58ce: cmp    eax,0x2
    0x2dd58d1: mov    r12,QWORD PTR [rsp+0x20]
    0x2dd58d6: jne    2dd5a5f
    0x2dd58dc: lea    rsi,[rip+0x1c6dfe]        # 2f9c6e1 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x391>
    0x2dd58e3: lea    rdi,[rsp+0x58]
    0x2dd58e8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd58ed: lea    rdi,[rsp+0x158]
    0x2dd58f5: lea    rsi,[rsp+0x58]
    0x2dd58fa: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd58ff: mov    rbx,QWORD PTR [rsp+0x18]
    0x2dd5904: mov    rbp,QWORD PTR [rsp+0x10]
    0x2dd5909: mov    r14,QWORD PTR [rsp+0x30]
    0x2dd590e: lea    rdi,[rsp+0x58]
    0x2dd5913: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5918: lea    rsi,[rip+0x1c6def]        # 2f9c70e <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x3be>
    0x2dd591f: lea    rdi,[rsp+0x58]
    0x2dd5924: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd5929: lea    rdi,[rsp+0xd8]
    0x2dd5931: lea    rsi,[rsp+0x58]
    0x2dd5936: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd593b: lea    rdi,[rsp+0x58]
    0x2dd5940: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5945: mov    rax,QWORD PTR [r12]
    0x2dd5949: lea    rdi,[rsp+0x1d8]
    0x2dd5951: mov    rsi,r12
    0x2dd5954: mov    edx,r15d
    0x2dd5957: call   QWORD PTR [rax+0x88]
    0x2dd595d: lea    rdi,[rsp+0xd8]
    0x2dd5965: lea    rsi,[rsp+0x1d8]
    0x2dd596d: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2dd5972: lea    rdi,[rsp+0x1d8]
    0x2dd597a: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd597f: lea    rdi,[rsp+0xd8]
    0x2dd5987: mov    esi,ebx
    0x2dd5989: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd598e: lea    rdi,[rsp+0xd8]
    0x2dd5996: mov    esi,ebp
    0x2dd5998: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd599d: lea    rdi,[rsp+0xd8]
    0x2dd59a5: mov    esi,r14d
    0x2dd59a8: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd59ad: lea    rdi,[rsp+0xd8]
    0x2dd59b5: mov    esi,DWORD PTR [rsp+0x390]
    0x2dd59bc: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2dd59c1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2dd59c6: mov    rdi,rax
    0x2dd59c9: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2dd59ce: mov    rbx,rax
    0x2dd59d1: mov    rdi,rbx
    0x2dd59d4: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2dd59d9: mov    rbp,rax
    0x2dd59dc: mov    rdi,rbx
    0x2dd59df: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2dd59e4: mov    r14,rax
    0x2dd59e7: cmp    rbp,r14
    0x2dd59ea: je     2dd5a5f
    0x2dd59ec: lea    r13,[rsp+0x8]
    0x2dd59f1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2dd5a00: mov    rdi,QWORD PTR [rbp+0x0]
    0x2dd5a04: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2dd5a09: mov    rdi,rax
    0x2dd5a0c: mov    rsi,r13
    0x2dd5a0f: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2dd5a14: test   al,al
    0x2dd5a16: je     2dd5a56
    0x2dd5a18: mov    rdi,QWORD PTR [rbp+0x0]
    0x2dd5a1c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2dd5a21: mov    ebx,eax
    0x2dd5a23: mov    esi,0x458dcd81
    0x2dd5a28: lea    rdi,[rsp+0x40]
    0x2dd5a2d: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2dd5a32: mov    rdx,QWORD PTR [rsp+0x40]
    0x2dd5a37: lea    rdi,[rsp+0x58]
    0x2dd5a3c: mov    esi,ebx
    0x2dd5a3e: mov    rcx,r13
    0x2dd5a41: lea    r8,[rsp+0x158]
    0x2dd5a49: lea    r9,[rsp+0xd8]
    0x2dd5a51: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2dd5a56: add    rbp,0x8
    0x2dd5a5a: cmp    r14,rbp
    0x2dd5a5d: jne    2dd5a00
    0x2dd5a5f: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2dd5a64: mov    rcx,QWORD PTR [rax]
    0x2dd5a67: mov    esi,0x139cb572
    0x2dd5a6c: mov    rdi,rax
    0x2dd5a6f: call   QWORD PTR [rcx+0x48]
    0x2dd5a72: mov    r14,rax
    0x2dd5a75: test   r14,r14
    0x2dd5a78: je     2dd5b39
    0x2dd5a7e: mov    rdi,rsp
    0x2dd5a81: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2dd5a86: mov    rbx,QWORD PTR [rsp+0x38]
    0x2dd5a8b: mov    rdi,rsp
    0x2dd5a8e: mov    esi,0x80
    0x2dd5a93: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x2dd5a98: mov    rdi,rbx
    0x2dd5a9b: call   1e98870 <GameCore::Definition::RandomEvent::GetSeverity() const@plt>
    0x2dd5aa0: mov    r13d,eax
    0x2dd5aa3: mov    rax,QWORD PTR [r12]
    0x2dd5aa7: lea    rdi,[rsp+0x58]
    0x2dd5aac: mov    rsi,r12
    0x2dd5aaf: mov    edx,r15d
    0x2dd5ab2: call   QWORD PTR [rax+0x88]
    0x2dd5ab8: lea    rdi,[rsp+0x58]
    0x2dd5abd: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2dd5ac2: mov    rbp,rax
    0x2dd5ac5: mov    r9d,DWORD PTR [rsp+0x8]
    0x2dd5aca: mov    ebx,DWORD PTR [rsp+0xc]
    0x2dd5ace: sub    rsp,0x8
    0x2dd5ad2: lea    rsi,[rip+0x1c6c62]        # 2f9c73b <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x3eb>
    0x2dd5ad9: lea    rdi,[rsp+0x8]
    0x2dd5ade: mov    eax,0x0
    0x2dd5ae3: mov    edx,DWORD PTR [rsp+0x34]
    0x2dd5ae7: mov    ecx,r13d
    0x2dd5aea: mov    r8,rbp
    0x2dd5aed: mov    ebp,DWORD PTR [rsp+0x398]
    0x2dd5af4: push   rbp
    0x2dd5af5: push   QWORD PTR [rsp+0x40]
    0x2dd5af9: push   QWORD PTR [rsp+0x28]
    0x2dd5afd: push   QWORD PTR [rsp+0x38]
    0x2dd5b01: push   rbx
    0x2dd5b02: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2dd5b07: add    rsp,0x30
    0x2dd5b0b: lea    rdi,[rsp+0x58]
    0x2dd5b10: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5b15: mov    rax,QWORD PTR [r14]
    0x2dd5b18: mov    rbx,QWORD PTR [rax+0x10]
    0x2dd5b1c: mov    rdi,rsp
    0x2dd5b1f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dd5b24: mov    rcx,rax
    0x2dd5b27: xor    eax,eax
    0x2dd5b29: mov    rdi,r14
    0x2dd5b2c: mov    rsi,rcx
    0x2dd5b2f: call   rbx
    0x2dd5b31: mov    rdi,rsp
    0x2dd5b34: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2dd5b39: lea    rdi,[rsp+0xd8]
    0x2dd5b41: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5b46: lea    rdi,[rsp+0x158]
    0x2dd5b4e: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5b53: add    rsp,0x358
    0x2dd5b5a: pop    rbx
    0x2dd5b5b: pop    r12
    0x2dd5b5d: pop    r13
    0x2dd5b5f: pop    r14
    0x2dd5b61: pop    r15
    0x2dd5b63: pop    rbp
    0x2dd5b64: ret
    0x2dd5b65: jmp    2dd5c0b
    0x2dd5b6a: mov    rbx,rax
    0x2dd5b6d: lea    rdi,[rsp+0x1d8]
    0x2dd5b75: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5b7a: jmp    2dd5c0e
    0x2dd5b7f: mov    rbx,rax
    0x2dd5b82: jmp    2dd5bd4
    0x2dd5b84: jmp    2dd5c0b
    0x2dd5b89: mov    rbx,rax
    0x2dd5b8c: jmp    2dd5bd4
    0x2dd5b8e: jmp    2dd5c0b
    0x2dd5b90: jmp    2dd5c0b
    0x2dd5b92: mov    rbx,rax
    0x2dd5b95: lea    rdi,[rsp+0x258]
    0x2dd5b9d: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5ba2: jmp    2dd5c0e
    0x2dd5ba4: mov    rbx,rax
    0x2dd5ba7: jmp    2dd5bd4
    0x2dd5ba9: jmp    2dd5c0b
    0x2dd5bab: mov    rbx,rax
    0x2dd5bae: jmp    2dd5bd4
    0x2dd5bb0: jmp    2dd5c0b
    0x2dd5bb2: jmp    2dd5bf8
    0x2dd5bb4: jmp    2dd5c0b
    0x2dd5bb6: jmp    2dd5c0b
    0x2dd5bb8: mov    rbx,rax
    0x2dd5bbb: lea    rdi,[rsp+0x2d8]
    0x2dd5bc3: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5bc8: jmp    2dd5c0e
    0x2dd5bca: mov    rbx,rax
    0x2dd5bcd: jmp    2dd5bd4
    0x2dd5bcf: jmp    2dd5c0b
    0x2dd5bd1: mov    rbx,rax
    0x2dd5bd4: lea    rdi,[rsp+0x58]
    0x2dd5bd9: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5bde: jmp    2dd5c0e
    0x2dd5be0: jmp    2dd5c0b
    0x2dd5be2: jmp    2dd5c0b
    0x2dd5be4: mov    rbx,rax
    0x2dd5be7: lea    rdi,[rsp+0x58]
    0x2dd5bec: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5bf1: jmp    2dd5bfb
    0x2dd5bf3: mov    rbx,rax
    0x2dd5bf6: jmp    2dd5c1b
    0x2dd5bf8: mov    rbx,rax
    0x2dd5bfb: mov    rdi,rsp
    0x2dd5bfe: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2dd5c03: jmp    2dd5c0e
    0x2dd5c05: jmp    2dd5c0b
    0x2dd5c07: jmp    2dd5c0b
    0x2dd5c09: jmp    2dd5c0b
    0x2dd5c0b: mov    rbx,rax
    0x2dd5c0e: lea    rdi,[rsp+0xd8]
    0x2dd5c16: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5c1b: lea    rdi,[rsp+0x158]
    0x2dd5c23: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd5c28: mov    rdi,rbx
    0x2dd5c2b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dd54e0);
}

// XP2 pending 0x2dd6060
xp2::Type<"Localization::String"> Manager::GetVolcanoName(int iPlotIndex) const {
    /* XP2 assembly
    0x2dd6060: push   rbp
    0x2dd6061: push   r15
    0x2dd6063: push   r14
    0x2dd6065: push   rbx
    0x2dd6066: sub    rsp,0x88
    0x2dd606d: mov    ebp,edx
    0x2dd606f: mov    rbx,rsi
    0x2dd6072: mov    r14,rdi
    0x2dd6075: call   1eeb740 <Localization::String::String()@plt>
    0x2dd607a: mov    rax,QWORD PTR [rbx]
    0x2dd607d: mov    rdi,rbx
    0x2dd6080: mov    esi,ebp
    0x2dd6082: call   QWORD PTR [rax+0x98]
    0x2dd6088: mov    rbx,rax
    0x2dd608b: test   rbx,rbx
    0x2dd608e: je     2dd610d
    0x2dd6090: mov    rax,QWORD PTR [rbx]
    0x2dd6093: mov    rdi,rbx
    0x2dd6096: call   QWORD PTR [rax+0x10]
    0x2dd6099: test   al,al
    0x2dd609b: je     2dd60e0
    0x2dd609d: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2dd60a2: mov    esi,DWORD PTR [rbx+0x8]
    0x2dd60a5: mov    rdi,rax
    0x2dd60a8: call   1e6f930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::Find(unsigned int) const@plt>
    0x2dd60ad: test   rax,rax
    0x2dd60b0: je     2dd610d
    0x2dd60b2: mov    rdi,rax
    0x2dd60b5: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x2dd60ba: lea    rdi,[rsp+0x8]
    0x2dd60bf: mov    rsi,rax
    0x2dd60c2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd60c7: lea    rsi,[rsp+0x8]
    0x2dd60cc: mov    rdi,r14
    0x2dd60cf: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd60d4: lea    rdi,[rsp+0x8]
    0x2dd60d9: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd60de: jmp    2dd610d
    0x2dd60e0: cmp    DWORD PTR [rbx+0x8],0xffffffff
    0x2dd60e4: je     2dd610d
    0x2dd60e6: mov    r15,rbx
    0x2dd60e9: add    r15,0x18
    0x2dd60ed: mov    rdi,r15
    0x2dd60f0: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x2dd60f5: test   rax,rax
    0x2dd60f8: je     2dd611e
    0x2dd60fa: mov    rdi,r15
    0x2dd60fd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dd6102: mov    rdi,r14
    0x2dd6105: mov    rsi,rax
    0x2dd6108: call   1f507a0 <Localization::String::operator=(char const*)@plt>
    0x2dd610d: mov    rax,r14
    0x2dd6110: add    rsp,0x88
    0x2dd6117: pop    rbx
    0x2dd6118: pop    r14
    0x2dd611a: pop    r15
    0x2dd611c: pop    rbp
    0x2dd611d: ret
    0x2dd611e: call   1efdeb0 <GameCore::Definitions::GetNamedVolcanoDefinitions()@plt>
    0x2dd6123: mov    esi,DWORD PTR [rbx+0x8]
    0x2dd6126: mov    rdi,rax
    0x2dd6129: call   1f56fe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::Find(unsigned int) const@plt>
    0x2dd612e: test   rax,rax
    0x2dd6131: je     2dd610d
    0x2dd6133: mov    rdi,rax
    0x2dd6136: call   1e9dde0 <GameCore::Definition::NamedVolcano::GetName() const@plt>
    0x2dd613b: lea    rdi,[rsp+0x8]
    0x2dd6140: mov    rsi,rax
    0x2dd6143: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd6148: lea    rsi,[rsp+0x8]
    0x2dd614d: mov    rdi,r14
    0x2dd6150: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd6155: jmp    2dd60d4
    0x2dd615a: jmp    2dd6162
    0x2dd615c: jmp    2dd6177
    0x2dd615e: jmp    2dd6177
    0x2dd6160: jmp    2dd6177
    0x2dd6162: mov    rbx,rax
    0x2dd6165: lea    rdi,[rsp+0x8]
    0x2dd616a: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd616f: jmp    2dd617a
    0x2dd6171: jmp    2dd6177
    0x2dd6173: jmp    2dd6177
    0x2dd6175: jmp    2dd6177
    0x2dd6177: mov    rbx,rax
    0x2dd617a: mov    rdi,r14
    0x2dd617d: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd6182: mov    rdi,rbx
    0x2dd6185: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dd6060);
}

// XP2 pending 0x2dd61b0
xp2::Type<"Localization::String"> Manager::GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const {
    /* XP2 assembly
    0x2dd61b0: push   rbp
    0x2dd61b1: push   r15
    0x2dd61b3: push   r14
    0x2dd61b5: push   r13
    0x2dd61b7: push   r12
    0x2dd61b9: push   rbx
    0x2dd61ba: sub    rsp,0x88
    0x2dd61c1: mov    r15d,edx
    0x2dd61c4: mov    r13,rsi
    0x2dd61c7: mov    r14,rdi
    0x2dd61ca: call   1eeb740 <Localization::String::String()@plt>
    0x2dd61cf: cmp    r15d,0xffffffff
    0x2dd61d3: je     2dd6298
    0x2dd61d9: add    r13,0x128
    0x2dd61e0: mov    rdi,r13
    0x2dd61e3: call   1e15150 <eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>::begin() const@plt>
    0x2dd61e8: mov    rbp,rax
    0x2dd61eb: mov    rdi,r13
    0x2dd61ee: call   1e3d1a0 <eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>::end() const@plt>
    0x2dd61f3: cmp    rbp,rax
    0x2dd61f6: je     2dd6298
    0x2dd61fc: lea    r12,[rsp+0x8]
    0x2dd6201: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2dd6210: cmp    DWORD PTR [rbp+0x8],r15d
    0x2dd6214: jne    2dd6280
    0x2dd6216: lea    rbx,[rbp+0x18]
    0x2dd621a: mov    rdi,rbx
    0x2dd621d: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x2dd6222: test   rax,rax
    0x2dd6225: je     2dd623c
    0x2dd6227: mov    rdi,rbx
    0x2dd622a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2dd622f: mov    rdi,r14
    0x2dd6232: mov    rsi,rax
    0x2dd6235: call   1f507a0 <Localization::String::operator=(char const*)@plt>
    0x2dd623a: jmp    2dd6280
    0x2dd623c: call   1efdeb0 <GameCore::Definitions::GetNamedVolcanoDefinitions()@plt>
    0x2dd6241: mov    esi,DWORD PTR [rbp+0x8]
    0x2dd6244: mov    rdi,rax
    0x2dd6247: call   1f56fe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::Find(unsigned int) const@plt>
    0x2dd624c: mov    rdi,rax
    0x2dd624f: call   1e9dde0 <GameCore::Definition::NamedVolcano::GetName() const@plt>
    0x2dd6254: mov    rdi,r12
    0x2dd6257: mov    rsi,rax
    0x2dd625a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2dd625f: mov    rdi,r14
    0x2dd6262: mov    rsi,r12
    0x2dd6265: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2dd626a: mov    rdi,r12
    0x2dd626d: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd6272: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2dd6280: add    rbp,0xa0
    0x2dd6287: mov    rdi,r13
    0x2dd628a: call   1e3d1a0 <eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>::end() const@plt>
    0x2dd628f: cmp    rbp,rax
    0x2dd6292: jne    2dd6210
    0x2dd6298: mov    rax,r14
    0x2dd629b: add    rsp,0x88
    0x2dd62a2: pop    rbx
    0x2dd62a3: pop    r12
    0x2dd62a5: pop    r13
    0x2dd62a7: pop    r14
    0x2dd62a9: pop    r15
    0x2dd62ab: pop    rbp
    0x2dd62ac: ret
    0x2dd62ad: mov    rbx,rax
    0x2dd62b0: lea    rdi,[rsp+0x8]
    0x2dd62b5: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd62ba: jmp    2dd62c3
    0x2dd62bc: jmp    2dd62c0
    0x2dd62be: jmp    2dd62c0
    0x2dd62c0: mov    rbx,rax
    0x2dd62c3: mov    rdi,r14
    0x2dd62c6: call   1e2f960 <Localization::String::~String()@plt>
    0x2dd62cb: mov    rdi,rbx
    0x2dd62ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dd61b0);
}

// XP2 pending 0x2dd91a0
const GameCore::XP2::Map::Instance & Manager::GetParent() const {
    /* XP2 assembly
    0x2dd91a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2dd91a4: ret
    */
    xp2::unimplemented(0x2dd91a0);
}

// XP2 pending 0x2dd9aa0
// XP2 pending 0x2dd9b30
Manager::~Manager() {
    /* XP2 assembly
    0x2dd9aa0: push   rbx
    0x2dd9aa1: mov    rbx,rdi
    0x2dd9aa4: mov    rax,QWORD PTR [rip+0xd35a75]        # 3b0f520 <vtable for GameCore::Map::Feature::Manager+0xaac0>
    0x2dd9aab: lea    rcx,[rax+0x10]
    0x2dd9aaf: mov    QWORD PTR [rbx],rcx
    0x2dd9ab2: add    rax,0x118
    0x2dd9ab8: mov    QWORD PTR [rbx+0x18],rax
    0x2dd9abc: lea    rdi,[rbx+0x240]
    0x2dd9ac3: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2dd9ac8: lea    rdi,[rbx+0x210]
    0x2dd9acf: call   1eb7a90 <eastl::rbtree<int, eastl::pair<int const, unsigned int>, eastl::less<int>, eastl::allocator, eastl::use_first<eastl::pair<int const, unsigned int> >, true, true>::~rbtree()@plt>
    0x2dd9ad4: lea    rdi,[rbx+0x1d8]
    0x2dd9adb: call   1fb0c60 <FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager>::~FAutoVariable()@plt>
    0x2dd9ae0: lea    rdi,[rbx+0x178]
    0x2dd9ae7: call   1f92660 <FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager>::~FAutoVariable()@plt>
    0x2dd9aec: lea    rdi,[rbx+0x148]
    0x2dd9af3: call   1f54b40 <FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager>::~FAutoVariable()@plt>
    0x2dd9af8: lea    rdi,[rbx+0x118]
    0x2dd9aff: call   1f35db0 <FAutoVariable<eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>, GameCore::Map::Feature::Manager>::~FAutoVariable()@plt>
    0x2dd9b04: lea    rdi,[rbx+0xb8]
    0x2dd9b0b: call   1e39500 <FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager>::~FAutoVariable()@plt>
    0x2dd9b10: lea    rdi,[rbx+0x20]
    0x2dd9b14: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2dd9b19: mov    rdi,rbx
    0x2dd9b1c: pop    rbx
    0x2dd9b1d: jmp    1ed5570 <GameCore::Map::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2dd9b30: push   rbx
    0x2dd9b31: mov    rbx,rdi
    0x2dd9b34: call   1e34fa0 <GameCore::Map::Feature::Manager::~Manager()@plt>
    0x2dd9b39: mov    rdi,rbx
    0x2dd9b3c: pop    rbx
    0x2dd9b3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dd9aa0);
}

} // namespace xp2::GameCore::Map::Feature
