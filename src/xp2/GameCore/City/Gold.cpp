#include "xp2/GameCore/City/Gold.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28882b0
bool Gold::IsBuildingFaithPurchaseEnabled(GameCore::HashID itemHash) const {
    /* XP2 assembly
    0x28882b0: push   r15
    0x28882b2: push   r14
    0x28882b4: push   r13
    0x28882b6: push   r12
    0x28882b8: push   rbx
    0x28882b9: sub    rsp,0x10
    0x28882bd: mov    r14,rdi
    0x28882c0: mov    DWORD PTR [rsp],esi
    0x28882c3: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x28882c8: mov    r15,rax
    0x28882cb: mov    rdi,r15
    0x28882ce: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x28882d3: mov    rbx,rax
    0x28882d6: mov    rdi,r15
    0x28882d9: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x28882de: mov    r12,rax
    0x28882e1: mov    rax,rsp
    0x28882e4: mov    QWORD PTR [rsp+0x8],rax
    0x28882e9: cmp    rbx,r12
    0x28882ec: je     2888318
    0x28882ee: lea    r13,[rsp+0x8]
    0x28882f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2888300: mov    rsi,QWORD PTR [rbx]
    0x2888303: mov    rdi,r13
    0x2888306: call   2889170 <GameCore::City::Gold::IsBuildingFaithPurchaseEnabled(GameCore::HashID) const::$_0::operator()(GameCore::Definition::Building const*) const>
    0x288830b: test   al,al
    0x288830d: jne    2888318
    0x288830f: add    rbx,0x8
    0x2888313: cmp    r12,rbx
    0x2888316: jne    2888300
    0x2888318: mov    rdi,r15
    0x288831b: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x2888320: cmp    rbx,rax
    0x2888323: je     2888343
    0x2888325: add    r14,0x50
    0x2888329: mov    rdi,QWORD PTR [rbx]
    0x288832c: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x2888331: mov    esi,eax
    0x2888333: mov    rdi,r14
    0x2888336: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x288833b: cmp    DWORD PTR [rax],0x0
    0x288833e: setg   al
    0x2888341: jmp    2888345
    0x2888343: xor    eax,eax
    0x2888345: add    rsp,0x10
    0x2888349: pop    rbx
    0x288834a: pop    r12
    0x288834c: pop    r13
    0x288834e: pop    r14
    0x2888350: pop    r15
    0x2888352: ret
    */
    xp2::unimplemented(0x28882b0);
}

// XP2 pending 0x2888360
bool Gold::IsUnitFaithPurchaseEnabled(GameCore::HashID itemHash) const {
    /* XP2 assembly
    0x2888360: push   r15
    0x2888362: push   r14
    0x2888364: push   r13
    0x2888366: push   r12
    0x2888368: push   rbx
    0x2888369: sub    rsp,0x10
    0x288836d: mov    r14,rdi
    0x2888370: mov    DWORD PTR [rsp],esi
    0x2888373: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2888378: mov    r15,rax
    0x288837b: mov    rdi,r15
    0x288837e: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x2888383: mov    rbx,rax
    0x2888386: mov    rdi,r15
    0x2888389: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x288838e: mov    r12,rax
    0x2888391: mov    rax,rsp
    0x2888394: mov    QWORD PTR [rsp+0x8],rax
    0x2888399: cmp    rbx,r12
    0x288839c: je     28883c8
    0x288839e: lea    r13,[rsp+0x8]
    0x28883a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28883b0: mov    rsi,QWORD PTR [rbx]
    0x28883b3: mov    rdi,r13
    0x28883b6: call   28891a0 <GameCore::City::Gold::IsUnitFaithPurchaseEnabled(GameCore::HashID) const::$_1::operator()(GameCore::Definition::Unit const*) const>
    0x28883bb: test   al,al
    0x28883bd: jne    28883c8
    0x28883bf: add    rbx,0x8
    0x28883c3: cmp    r12,rbx
    0x28883c6: jne    28883b0
    0x28883c8: mov    rdi,r15
    0x28883cb: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x28883d0: cmp    rbx,rax
    0x28883d3: je     28883f3
    0x28883d5: add    r14,0x38
    0x28883d9: mov    rdi,QWORD PTR [rbx]
    0x28883dc: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x28883e1: mov    esi,eax
    0x28883e3: mov    rdi,r14
    0x28883e6: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x28883eb: cmp    DWORD PTR [rax],0x0
    0x28883ee: setg   al
    0x28883f1: jmp    28883f5
    0x28883f3: xor    eax,eax
    0x28883f5: add    rsp,0x10
    0x28883f9: pop    rbx
    0x28883fa: pop    r12
    0x28883fc: pop    r13
    0x28883fe: pop    r14
    0x2888400: pop    r15
    0x2888402: ret
    */
    xp2::unimplemented(0x2888360);
}

// XP2 pending 0x28887b0
int Gold::GetPurchaseCostByHash(GameCore::YieldTypes ePurchaseYield, GameCore::HashID itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    /* XP2 assembly
    0x28887b0: push   rbp
    0x28887b1: push   r15
    0x28887b3: push   r14
    0x28887b5: push   r13
    0x28887b7: push   r12
    0x28887b9: push   rbx
    0x28887ba: sub    rsp,0x18
    0x28887be: mov    DWORD PTR [rsp+0x14],ecx
    0x28887c2: mov    DWORD PTR [rsp+0x4],esi
    0x28887c6: mov    r12,rdi
    0x28887c9: mov    DWORD PTR [rsp+0x10],edx
    0x28887cd: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x28887d2: mov    r13,rax
    0x28887d5: mov    rdi,r13
    0x28887d8: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x28887dd: mov    rbp,rax
    0x28887e0: mov    rdi,r13
    0x28887e3: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x28887e8: mov    rbx,rax
    0x28887eb: lea    r15,[rsp+0x10]
    0x28887f0: mov    QWORD PTR [rsp+0x8],r15
    0x28887f5: cmp    rbp,rbx
    0x28887f8: je     2888819
    0x28887fa: lea    r14,[rsp+0x8]
    0x28887ff: nop
    0x2888800: mov    rsi,QWORD PTR [rbp+0x0]
    0x2888804: mov    rdi,r14
    0x2888807: call   28891d0 <GameCore::City::Gold::GetPurchaseCostByHash(GameCore::YieldTypes, GameCore::HashID, GameCore::MilitaryFormationTypes) const::$_2::operator()(GameCore::Definition::Building const*) const>
    0x288880c: test   al,al
    0x288880e: jne    2888819
    0x2888810: add    rbp,0x8
    0x2888814: cmp    rbx,rbp
    0x2888817: jne    2888800
    0x2888819: mov    rdi,r13
    0x288881c: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x2888821: cmp    rbp,rax
    0x2888824: je     2888842
    0x2888826: mov    rdi,QWORD PTR [rbp+0x0]
    0x288882a: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x288882f: mov    rdi,r12
    0x2888832: mov    esi,DWORD PTR [rsp+0x4]
    0x2888836: mov    edx,eax
    0x2888838: call   1ebc680 <GameCore::City::Gold::GetBuildingPurchaseCost(GameCore::YieldTypes, GameCore::BuildingTypes) const@plt>
    0x288883d: jmp    288891f
    0x2888842: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2888847: mov    r13,rax
    0x288884a: mov    rdi,r13
    0x288884d: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x2888852: mov    rbp,rax
    0x2888855: mov    rdi,r13
    0x2888858: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x288885d: mov    rbx,rax
    0x2888860: mov    QWORD PTR [rsp+0x8],r15
    0x2888865: cmp    rbp,rbx
    0x2888868: je     2888889
    0x288886a: lea    r14,[rsp+0x8]
    0x288886f: nop
    0x2888870: mov    rsi,QWORD PTR [rbp+0x0]
    0x2888874: mov    rdi,r14
    0x2888877: call   2889200 <GameCore::City::Gold::GetPurchaseCostByHash(GameCore::YieldTypes, GameCore::HashID, GameCore::MilitaryFormationTypes) const::$_3::operator()(GameCore::Definition::Unit const*) const>
    0x288887c: test   al,al
    0x288887e: jne    2888889
    0x2888880: add    rbp,0x8
    0x2888884: cmp    rbx,rbp
    0x2888887: jne    2888870
    0x2888889: mov    rdi,r13
    0x288888c: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x2888891: cmp    rbp,rax
    0x2888894: je     28888b3
    0x2888896: mov    rdi,QWORD PTR [rbp+0x0]
    0x288889a: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x288889f: mov    rdi,r12
    0x28888a2: mov    esi,DWORD PTR [rsp+0x4]
    0x28888a6: mov    edx,eax
    0x28888a8: mov    ecx,DWORD PTR [rsp+0x14]
    0x28888ac: call   1ea3550 <GameCore::City::Gold::GetUnitPurchaseCost(GameCore::YieldTypes, GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x28888b1: jmp    288891f
    0x28888b3: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x28888b8: mov    r14,rax
    0x28888bb: mov    rdi,r14
    0x28888be: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x28888c3: mov    rbx,rax
    0x28888c6: mov    rdi,r14
    0x28888c9: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x28888ce: mov    rbp,rax
    0x28888d1: mov    QWORD PTR [rsp+0x8],r15
    0x28888d6: cmp    rbx,rbp
    0x28888d9: je     28888f8
    0x28888db: lea    r13,[rsp+0x8]
    0x28888e0: mov    rsi,QWORD PTR [rbx]
    0x28888e3: mov    rdi,r13
    0x28888e6: call   2889230 <GameCore::City::Gold::GetPurchaseCostByHash(GameCore::YieldTypes, GameCore::HashID, GameCore::MilitaryFormationTypes) const::$_4::operator()(GameCore::Definition::District const*) const>
    0x28888eb: test   al,al
    0x28888ed: jne    28888f8
    0x28888ef: add    rbx,0x8
    0x28888f3: cmp    rbp,rbx
    0x28888f6: jne    28888e0
    0x28888f8: mov    rdi,r14
    0x28888fb: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x2888900: cmp    rbx,rax
    0x2888903: je     288891d
    0x2888905: mov    rdi,QWORD PTR [rbx]
    0x2888908: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x288890d: mov    rdi,r12
    0x2888910: mov    esi,DWORD PTR [rsp+0x4]
    0x2888914: mov    edx,eax
    0x2888916: call   1ed9af0 <GameCore::City::Gold::GetDistrictPurchaseCost(GameCore::YieldTypes, GameCore::DistrictTypes) const@plt>
    0x288891b: jmp    288891f
    0x288891d: xor    eax,eax
    0x288891f: add    rsp,0x18
    0x2888923: pop    rbx
    0x2888924: pop    r12
    0x2888926: pop    r13
    0x2888928: pop    r14
    0x288892a: pop    r15
    0x288892c: pop    rbp
    0x288892d: ret
    */
    xp2::unimplemented(0x28887b0);
}

// XP2 pending 0x2888fc0
bool Gold::CanPlaceUnitByHash(GameCore::HashID hID) const {
    /* XP2 assembly
    0x2888fc0: push   r15
    0x2888fc2: push   r14
    0x2888fc4: push   r13
    0x2888fc6: push   r12
    0x2888fc8: push   rbx
    0x2888fc9: sub    rsp,0x10
    0x2888fcd: mov    r14,rdi
    0x2888fd0: mov    DWORD PTR [rsp],esi
    0x2888fd3: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2888fd8: mov    r15,rax
    0x2888fdb: mov    rdi,r15
    0x2888fde: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x2888fe3: mov    rbx,rax
    0x2888fe6: mov    rdi,r15
    0x2888fe9: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x2888fee: mov    r12,rax
    0x2888ff1: mov    rax,rsp
    0x2888ff4: mov    QWORD PTR [rsp+0x8],rax
    0x2888ff9: cmp    rbx,r12
    0x2888ffc: je     2889028
    0x2888ffe: lea    r13,[rsp+0x8]
    0x2889003: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2889010: mov    rsi,QWORD PTR [rbx]
    0x2889013: mov    rdi,r13
    0x2889016: call   2889380 <GameCore::City::Gold::CanPlaceUnitByHash(GameCore::HashID) const::$_6::operator()(GameCore::Definition::Unit const*) const>
    0x288901b: test   al,al
    0x288901d: jne    2889028
    0x288901f: add    rbx,0x8
    0x2889023: cmp    r12,rbx
    0x2889026: jne    2889010
    0x2889028: mov    rdi,r15
    0x288902b: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x2889030: cmp    rbx,rax
    0x2889033: je     2889049
    0x2889035: mov    rdi,QWORD PTR [rbx]
    0x2889038: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x288903d: mov    rdi,r14
    0x2889040: mov    esi,eax
    0x2889042: call   1e16760 <GameCore::City::Gold::CanPlaceUnit(GameCore::UnitTypes) const@plt>
    0x2889047: jmp    288904b
    0x2889049: xor    eax,eax
    0x288904b: add    rsp,0x10
    0x288904f: pop    rbx
    0x2889050: pop    r12
    0x2889052: pop    r13
    0x2889054: pop    r14
    0x2889056: pop    r15
    0x2889058: ret
    */
    xp2::unimplemented(0x2888fc0);
}

// XP2 pending 0x28890c0
xp2::Type<"AutoVariableString"> Gold::toString() const {
    /* XP2 assembly
    0x28890c0: push   r14
    0x28890c2: push   rbx
    0x28890c3: push   rax
    0x28890c4: mov    r14,rsi
    0x28890c7: mov    rbx,rdi
    0x28890ca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28890cf: mov    esi,0x20
    0x28890d4: mov    rdi,rbx
    0x28890d7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28890dc: mov    edx,DWORD PTR [r14+0x98]
    0x28890e3: lea    rsi,[rip+0x699689]        # 2f22773 <typeinfo name for GameCore::City::Gold::GetPurchasablePlots() const::$_5+0x33>
    0x28890ea: xor    eax,eax
    0x28890ec: mov    rdi,rbx
    0x28890ef: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28890f4: mov    rax,rbx
    0x28890f7: add    rsp,0x8
    0x28890fb: pop    rbx
    0x28890fc: pop    r14
    0x28890fe: ret
    0x28890ff: mov    r14,rax
    0x2889102: mov    rdi,rbx
    0x2889105: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x288910a: mov    rdi,r14
    0x288910d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x28890c0);
}

} // namespace xp2::GameCore::City
