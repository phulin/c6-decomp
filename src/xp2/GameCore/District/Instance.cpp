#include "xp2/GameCore/District/Instance.hpp"

namespace xp2::GameCore::District {

// XP2 pending 0x2420e20
xp2::Type<"Data::TypedVariantMap"> & Instance::EditDynamicProperties() {
    /* XP2 assembly
    0x2420e20: add    rdi,0x370
    0x2420e27: jmp    1ee0200 <FAutoVariable<Data::TypedVariantMap, GameCore::District::Instance>::edit()@plt>
    */
    xp2::unimplemented(0x2420e20);
}

// XP2 pending 0x28bcfc0
xp2::Type<"FAutoArchive"> & Instance::GetAutoArchive() {
    /* XP2 assembly
    0x28bcfc0: mov    rax,rdi
    0x28bcfc3: ret
    */
    xp2::unimplemented(0x28bcfc0);
}

// XP2 pending 0x291e300
Instance::~Instance() {
    /* XP2 assembly
    0x291e300: push   r14
    0x291e302: push   rbx
    0x291e303: push   rax
    0x291e304: mov    rbx,rdi
    0x291e307: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x291e30c: mov    rdi,rax
    0x291e30f: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x291e314: test   rax,rax
    0x291e317: je     291e337
    0x291e319: mov    rdi,rsp
    0x291e31c: mov    rsi,rax
    0x291e31f: call   1f891f0 <GameEffects::Validation::Validation(GameEffects::Instance&)@plt>
    0x291e324: mov    rdi,rsp
    0x291e327: mov    rsi,rbx
    0x291e32a: call   1f93210 <GameEffects::Validation::Check_NoDistrictReferences(GameCore::District::Instance*)@plt>
    0x291e32f: mov    rdi,rsp
    0x291e332: call   1e52f60 <GameEffects::Validation::~Validation()@plt>
    0x291e337: lea    rdi,[rbx+0x468]
    0x291e33e: call   1eee100 <GameCore::District::Combat::~Combat()@plt>
    0x291e343: lea    rdi,[rbx+0x450]
    0x291e34a: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e34f: lea    rdi,[rbx+0x438]
    0x291e356: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e35b: lea    rdi,[rbx+0x420]
    0x291e362: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e367: lea    rdi,[rbx+0x408]
    0x291e36e: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e373: lea    rdi,[rbx+0x3f0]
    0x291e37a: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e37f: lea    rdi,[rbx+0x3d8]
    0x291e386: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e38b: lea    rdi,[rbx+0x370]
    0x291e392: call   1f4bb20 <FAutoVariable<Data::TypedVariantMap, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e397: lea    rdi,[rbx+0x358]
    0x291e39e: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3a3: lea    rdi,[rbx+0x340]
    0x291e3aa: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3af: lea    rdi,[rbx+0x328]
    0x291e3b6: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3bb: lea    rdi,[rbx+0x310]
    0x291e3c2: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3c7: lea    rdi,[rbx+0x2e0]
    0x291e3ce: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3d3: lea    rdi,[rbx+0x2b0]
    0x291e3da: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3df: lea    rdi,[rbx+0x298]
    0x291e3e6: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3eb: lea    rdi,[rbx+0x280]
    0x291e3f2: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e3f7: lea    rdi,[rbx+0x268]
    0x291e3fe: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e403: lea    rdi,[rbx+0x250]
    0x291e40a: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e40f: lea    rdi,[rbx+0x238]
    0x291e416: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e41b: lea    rdi,[rbx+0x220]
    0x291e422: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e427: lea    rdi,[rbx+0x1f0]
    0x291e42e: call   1e13230 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e433: lea    rdi,[rbx+0x1c0]
    0x291e43a: call   1f023c0 <FAutoVariable<eastl::vector<GameCore::District::AppealYieldChange, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e43f: lea    rdi,[rbx+0x190]
    0x291e446: call   1eb05b0 <FAutoVariable<eastl::vector<GameCore::District::AdjacencyBonusMirror, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e44b: lea    rdi,[rbx+0x160]
    0x291e452: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e457: lea    rdi,[rbx+0x130]
    0x291e45e: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e463: lea    rdi,[rbx+0x100]
    0x291e46a: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e46f: lea    rdi,[rbx+0xe8]
    0x291e476: call   1f8f960 <FAutoVariable<GameCore::DistrictTypes, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e47b: lea    rdi,[rbx+0xd0]
    0x291e482: call   1e03c00 <FAutoVariable<unsigned int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e487: lea    rdi,[rbx+0xb8]
    0x291e48e: call   1fa8de0 <FAutoVariable<GameCore::PlotCoord, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e493: lea    rdi,[rbx+0x98]
    0x291e49a: call   1e03c00 <FAutoVariable<unsigned int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e49f: mov    rdi,rbx
    0x291e4a2: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x291e4a7: add    rsp,0x8
    0x291e4ab: pop    rbx
    0x291e4ac: pop    r14
    0x291e4ae: ret
    0x291e4af: mov    r14,rax
    0x291e4b2: mov    rdi,rsp
    0x291e4b5: call   1e52f60 <GameEffects::Validation::~Validation()@plt>
    0x291e4ba: jmp    291e4c1
    0x291e4bc: jmp    291e4be
    0x291e4be: mov    r14,rax
    0x291e4c1: lea    rdi,[rbx+0x468]
    0x291e4c8: call   1eee100 <GameCore::District::Combat::~Combat()@plt>
    0x291e4cd: lea    rdi,[rbx+0x450]
    0x291e4d4: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e4d9: lea    rdi,[rbx+0x438]
    0x291e4e0: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e4e5: lea    rdi,[rbx+0x420]
    0x291e4ec: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e4f1: lea    rdi,[rbx+0x408]
    0x291e4f8: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e4fd: lea    rdi,[rbx+0x3f0]
    0x291e504: call   1e2eb10 <FAutoVariable<bool, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e509: lea    rdi,[rbx+0x3d8]
    0x291e510: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e515: lea    rdi,[rbx+0x370]
    0x291e51c: call   1f4bb20 <FAutoVariable<Data::TypedVariantMap, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e521: lea    rdi,[rbx+0x358]
    0x291e528: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e52d: lea    rdi,[rbx+0x340]
    0x291e534: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e539: lea    rdi,[rbx+0x328]
    0x291e540: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e545: lea    rdi,[rbx+0x310]
    0x291e54c: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e551: lea    rdi,[rbx+0x2e0]
    0x291e558: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e55d: lea    rdi,[rbx+0x2b0]
    0x291e564: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e569: lea    rdi,[rbx+0x298]
    0x291e570: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e575: lea    rdi,[rbx+0x280]
    0x291e57c: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e581: lea    rdi,[rbx+0x268]
    0x291e588: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e58d: lea    rdi,[rbx+0x250]
    0x291e594: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e599: lea    rdi,[rbx+0x238]
    0x291e5a0: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5a5: lea    rdi,[rbx+0x220]
    0x291e5ac: call   1eef240 <FAutoVariable<int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5b1: lea    rdi,[rbx+0x1f0]
    0x291e5b8: call   1e13230 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5bd: lea    rdi,[rbx+0x1c0]
    0x291e5c4: call   1f023c0 <FAutoVariable<eastl::vector<GameCore::District::AppealYieldChange, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5c9: lea    rdi,[rbx+0x190]
    0x291e5d0: call   1eb05b0 <FAutoVariable<eastl::vector<GameCore::District::AdjacencyBonusMirror, eastl::allocator>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5d5: lea    rdi,[rbx+0x160]
    0x291e5dc: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5e1: lea    rdi,[rbx+0x130]
    0x291e5e8: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5ed: lea    rdi,[rbx+0x100]
    0x291e5f4: call   1dff220 <FAutoVariable<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e5f9: lea    rdi,[rbx+0xe8]
    0x291e600: call   1f8f960 <FAutoVariable<GameCore::DistrictTypes, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e605: lea    rdi,[rbx+0xd0]
    0x291e60c: call   1e03c00 <FAutoVariable<unsigned int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e611: lea    rdi,[rbx+0xb8]
    0x291e618: call   1fa8de0 <FAutoVariable<GameCore::PlotCoord, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e61d: lea    rdi,[rbx+0x98]
    0x291e624: call   1e03c00 <FAutoVariable<unsigned int, GameCore::District::Instance>::~FAutoVariable()@plt>
    0x291e629: mov    rdi,rbx
    0x291e62c: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x291e631: mov    rdi,r14
    0x291e634: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x291e300);
}

// XP2 pending 0x291e680
bool Instance::IsBarbarian() const {
    /* XP2 assembly
    0x291e680: push   rax
    0x291e681: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x291e686: mov    edi,eax
    0x291e688: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x291e68d: mov    rdi,rax
    0x291e690: pop    rax
    0x291e691: jmp    1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    */
    xp2::unimplemented(0x291e680);
}

// XP2 pending 0x291f2d0
void Instance::SetGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue) {
    /* XP2 assembly
    0x291f2d0: push   rbp
    0x291f2d1: push   r14
    0x291f2d3: push   rbx
    0x291f2d4: mov    r14,rdx
    0x291f2d7: mov    ebp,esi
    0x291f2d9: mov    rbx,rdi
    0x291f2dc: test   ebp,ebp
    0x291f2de: js     291f314
    0x291f2e0: lea    rdi,[rbx+0x200]
    0x291f2e7: call   1f9c750 <eastl::vector<FixedPointT<8u>, eastl::allocator>::size() const@plt>
    0x291f2ec: cmp    eax,ebp
    0x291f2ee: jle    291f314
    0x291f2f0: add    rbx,0x1f0
    0x291f2f7: mov    rdi,rbx
    0x291f2fa: call   1dfec00 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::District::Instance>::edit()@plt>
    0x291f2ff: mov    rdi,rax
    0x291f302: mov    esi,ebp
    0x291f304: call   1ef5f30 <eastl::vector<FixedPointT<8u>, eastl::allocator>::operator[](unsigned int)@plt>
    0x291f309: mov    rdi,rax
    0x291f30c: mov    rsi,r14
    0x291f30f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x291f314: pop    rbx
    0x291f315: pop    r14
    0x291f317: pop    rbp
    0x291f318: ret
    */
    xp2::unimplemented(0x291f2d0);
}

// XP2 pending 0x291f4e0
int Instance::GetAllCalculatedTourismAdjacencyYieldModifier() const {
    /* XP2 assembly
    0x291f4e0: push   rbp
    0x291f4e1: push   r15
    0x291f4e3: push   r14
    0x291f4e5: push   rbx
    0x291f4e6: push   rax
    0x291f4e7: mov    rbx,rdi
    0x291f4ea: mov    r15,QWORD PTR [rip+0x11fc377]        # 3b1b868 <GameCore::NUM_YIELD_TYPES-0xec0a0>
    0x291f4f1: cmp    DWORD PTR [r15],0x0
    0x291f4f5: jle    291f525
    0x291f4f7: xor    ebp,ebp
    0x291f4f9: xor    r14d,r14d
    0x291f4fc: nop    DWORD PTR [rax+0x0]
    0x291f500: mov    rdi,rbx
    0x291f503: mov    esi,ebp
    0x291f505: call   1e26480 <GameCore::District::Instance::CalculateTourismAdjacencyYieldModifier(GameCore::YieldTypes) const@plt>
    0x291f50a: test   eax,eax
    0x291f50c: jle    291f51b
    0x291f50e: mov    rdi,rbx
    0x291f511: mov    esi,ebp
    0x291f513: call   1e26480 <GameCore::District::Instance::CalculateTourismAdjacencyYieldModifier(GameCore::YieldTypes) const@plt>
    0x291f518: add    r14d,eax
    0x291f51b: add    ebp,0x1
    0x291f51e: cmp    ebp,DWORD PTR [r15]
    0x291f521: jl     291f500
    0x291f523: jmp    291f528
    0x291f525: xor    r14d,r14d
    0x291f528: mov    eax,r14d
    0x291f52b: add    rsp,0x8
    0x291f52f: pop    rbx
    0x291f530: pop    r14
    0x291f532: pop    r15
    0x291f534: pop    rbp
    0x291f535: ret
    */
    xp2::unimplemented(0x291f4e0);
}

// XP2 pending 0x29207a0
int Instance::GetAirUnitCount() const {
    /* XP2 assembly
    0x29207a0: push   rbp
    0x29207a1: push   r15
    0x29207a3: push   r14
    0x29207a5: push   r12
    0x29207a7: push   rbx
    0x29207a8: sub    rsp,0x10
    0x29207ac: mov    r14,rdi
    0x29207af: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x29207b4: mov    rbx,rax
    0x29207b7: lea    rbp,[rsp+0x8]
    0x29207bc: mov    rdi,rbp
    0x29207bf: mov    rsi,r14
    0x29207c2: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x29207c7: mov    rdi,rbx
    0x29207ca: mov    rsi,rbp
    0x29207cd: call   1ef8d50 <GameCore::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const@plt>
    0x29207d2: mov    r15,rax
    0x29207d5: mov    rdi,r15
    0x29207d8: call   1e28ea0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin() const@plt>
    0x29207dd: mov    rbx,rax
    0x29207e0: mov    rdi,r15
    0x29207e3: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x29207e8: xor    r12d,r12d
    0x29207eb: cmp    rbx,rax
    0x29207ee: jne    2920811
    0x29207f0: jmp    2920864
    0x29207f2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2920800: add    rbx,0x8
    0x2920804: mov    rdi,r15
    0x2920807: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x292080c: cmp    rbx,rax
    0x292080f: je     2920864
    0x2920811: mov    rdi,rbx
    0x2920814: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2920819: cmp    eax,0x1
    0x292081c: jne    2920800
    0x292081e: mov    rdi,r14
    0x2920821: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x2920826: mov    edi,eax
    0x2920828: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x292082d: mov    rdi,rax
    0x2920830: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2920835: mov    rbp,rax
    0x2920838: mov    rdi,rbx
    0x292083b: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2920840: mov    rdi,rbp
    0x2920843: mov    esi,eax
    0x2920845: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x292084a: test   rax,rax
    0x292084d: je     2920800
    0x292084f: mov    rdi,rax
    0x2920852: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2920857: xor    ecx,ecx
    0x2920859: cmp    eax,0x1
    0x292085c: sete   cl
    0x292085f: add    r12d,ecx
    0x2920862: jmp    2920800
    0x2920864: mov    eax,r12d
    0x2920867: add    rsp,0x10
    0x292086b: pop    rbx
    0x292086c: pop    r12
    0x292086e: pop    r14
    0x2920870: pop    r15
    0x2920872: pop    rbp
    0x2920873: ret
    */
    xp2::unimplemented(0x29207a0);
}

// XP2 pending 0x2920880
bool Instance::GetAirUnits(xp2::Type<"GameCore::District::Instance::ComponentIDArray"> & kUnitList) const {
    /* XP2 assembly
    0x2920880: push   rbp
    0x2920881: push   r15
    0x2920883: push   r14
    0x2920885: push   r13
    0x2920887: push   r12
    0x2920889: push   rbx
    0x292088a: push   rax
    0x292088b: mov    r14,rsi
    0x292088e: mov    r15,rdi
    0x2920891: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x2920896: mov    rbx,rax
    0x2920899: mov    rbp,rsp
    0x292089c: mov    rdi,rbp
    0x292089f: mov    rsi,r15
    0x29208a2: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x29208a7: mov    rdi,rbx
    0x29208aa: mov    rsi,rbp
    0x29208ad: call   1ef8d50 <GameCore::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const@plt>
    0x29208b2: mov    r12,rax
    0x29208b5: mov    rdi,r12
    0x29208b8: call   1e28ea0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin() const@plt>
    0x29208bd: mov    rbx,rax
    0x29208c0: mov    rdi,r12
    0x29208c3: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x29208c8: cmp    rbx,rax
    0x29208cb: je     2920965
    0x29208d1: mov    r13,rsp
    0x29208d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x29208e0: mov    rdi,rbx
    0x29208e3: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x29208e8: cmp    eax,0x1
    0x29208eb: jne    2920950
    0x29208ed: mov    rdi,r15
    0x29208f0: call   1fb8bc8 <GameCore::District::Instance::GetOwner() const@plt>
    0x29208f5: mov    edi,eax
    0x29208f7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29208fc: mov    rdi,rax
    0x29208ff: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2920904: mov    rbp,rax
    0x2920907: mov    rdi,rbx
    0x292090a: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x292090f: mov    rdi,rbp
    0x2920912: mov    esi,eax
    0x2920914: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x2920919: mov    rbp,rax
    0x292091c: test   rbp,rbp
    0x292091f: je     2920950
    0x2920921: mov    rdi,rbp
    0x2920924: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2920929: cmp    eax,0x1
    0x292092c: jne    2920950
    0x292092e: mov    rdi,r13
    0x2920931: mov    rsi,rbp
    0x2920934: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2920939: mov    rdi,r14
    0x292093c: mov    rsi,r13
    0x292093f: call   1e419d0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Player::ComponentID&&)@plt>
    0x2920944: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2920950: add    rbx,0x8
    0x2920954: mov    rdi,r12
    0x2920957: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x292095c: cmp    rbx,rax
    0x292095f: jne    29208e0
    0x2920965: mov    rdi,r14
    0x2920968: call   1ea3d70 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x292096d: test   eax,eax
    0x292096f: setne  al
    0x2920972: add    rsp,0x8
    0x2920976: pop    rbx
    0x2920977: pop    r12
    0x2920979: pop    r13
    0x292097b: pop    r14
    0x292097d: pop    r15
    0x292097f: pop    rbp
    0x2920980: ret
    */
    xp2::unimplemented(0x2920880);
}

// XP2 pending 0x2920990
bool Instance::RestoreVisualState() {
    /* XP2 assembly
    0x2920990: push   rbp
    0x2920991: push   r14
    0x2920993: push   rbx
    0x2920994: sub    rsp,0x10
    0x2920998: mov    rbx,rdi
    0x292099b: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x29209a0: mov    ebp,0x64
    0x29209a5: test   al,al
    0x29209a7: jne    29209d0
    0x29209a9: mov    rdi,rbx
    0x29209ac: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x29209b1: mov    rdi,rax
    0x29209b4: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x29209b9: mov    rbp,rax
    0x29209bc: mov    rdi,rbx
    0x29209bf: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x29209c4: mov    rdi,rbp
    0x29209c7: mov    esi,eax
    0x29209c9: call   1f8a160 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::DistrictTypes) const@plt>
    0x29209ce: mov    ebp,eax
    0x29209d0: mov    rdi,rsp
    0x29209d3: mov    esi,0xc3183902
    0x29209d8: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x29209dd: lea    r14,[rsp+0x8]
    0x29209e2: mov    rdi,r14
    0x29209e5: mov    rsi,rbx
    0x29209e8: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x29209ed: mov    rdi,rbx
    0x29209f0: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x29209f5: mov    rdi,QWORD PTR [rsp]
    0x29209f9: xor    r8d,r8d
    0x29209fc: mov    rsi,r14
    0x29209ff: mov    rdx,rax
    0x2920a02: mov    ecx,ebp
    0x2920a04: call   1f23160 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, int, int)@plt>
    0x2920a09: mov    rdi,rbx
    0x2920a0c: call   1f69450 <GameCore::District::Instance::RestoreVisibility()@plt>
    0x2920a11: mov    al,0x1
    0x2920a13: add    rsp,0x10
    0x2920a17: pop    rbx
    0x2920a18: pop    r14
    0x2920a1a: pop    rbp
    0x2920a1b: ret
    */
    xp2::unimplemented(0x2920990);
}

// XP2 pending 0x2920a20
bool Instance::RestoreVisibility() {
    /* XP2 assembly
    0x2920a20: push   rbp
    0x2920a21: push   r14
    0x2920a23: push   rbx
    0x2920a24: sub    rsp,0x10
    0x2920a28: mov    rbx,rdi
    0x2920a2b: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2920a30: mov    rbp,rax
    0x2920a33: mov    rdi,rbx
    0x2920a36: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2920a3b: mov    rdi,rbp
    0x2920a3e: mov    rsi,rax
    0x2920a41: call   1e1bc70 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(GameCore::PlotCoord const&) const@plt>
    0x2920a46: mov    ebp,eax
    0x2920a48: test   ebp,ebp
    0x2920a4a: je     2920a77
    0x2920a4c: mov    rdi,rsp
    0x2920a4f: mov    esi,0x28d6ebbe
    0x2920a54: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2920a59: lea    r14,[rsp+0x8]
    0x2920a5e: mov    rdi,r14
    0x2920a61: mov    rsi,rbx
    0x2920a64: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x2920a69: mov    rdi,QWORD PTR [rsp]
    0x2920a6d: mov    rsi,r14
    0x2920a70: mov    edx,ebp
    0x2920a72: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2920a77: mov    al,0x1
    0x2920a79: add    rsp,0x10
    0x2920a7d: pop    rbx
    0x2920a7e: pop    r14
    0x2920a80: pop    rbp
    0x2920a81: ret
    */
    xp2::unimplemented(0x2920a20);
}

// XP2 pending 0x2920a90
const char * Instance::GetName() const {
    /* XP2 assembly
    0x2920a90: push   rax
    0x2920a91: call   1f017b0 <GameCore::District::Instance::GetDefinition() const@plt>
    0x2920a96: test   rax,rax
    0x2920a99: je     2920aa4
    0x2920a9b: mov    rdi,rax
    0x2920a9e: pop    rax
    0x2920a9f: jmp    1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2920aa4: lea    rax,[rip+0x584844]        # 2ea52ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbbf>
    0x2920aab: pop    rcx
    0x2920aac: ret
    */
    xp2::unimplemented(0x2920a90);
}

// XP2 pending 0x2cac010
const xp2::Type<"Data::TypedVariantMap"> & Instance::GetDynamicProperties() const {
    /* XP2 assembly
    0x2cac010: lea    rax,[rdi+0x380]
    0x2cac017: ret
    */
    xp2::unimplemented(0x2cac010);
}

} // namespace xp2::GameCore::District
