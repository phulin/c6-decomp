// XP2 GameCore::IndexList
// Original specialization sites, retained for comparison with the shared template.

// GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void>::IsValidIndex(unsigned int) const
// src/c6/unit_operations/unit_operations.cpp
// // Linux XP2 RVA 0x2c2c250
// bool Disabled::IsValidIndex(Hash index) const {
//     return index < values.size();
// }

// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)
// src/c6/city_yield.cpp
// // Linux XP2 RVA 0x212a180
// Index& YieldIndexList::operator[](Index index) {
//     return static_cast<Hash>(index) < values.size() ? values[index] : fallback;
// }

// GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int) const
// src/c6/city_yield.cpp
// // Linux XP2 RVA 0x212a1d0
// const Index& YieldIndexList::operator[](Index index) const {
//     return static_cast<Hash>(index) < values.size() ? values[index] : fallback;
// }

// std::__1::enable_if<((!std::is_arithmetic<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > >::value)&&(!std::is_same<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, FixedPointT<8u> >::value))&&std::is_class<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > >::value, void>::type GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::DoReset<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > >()
// src/c6/quests/quests.cpp
// // Linux XP2 RVA 0x26ab430
// void Manager::ResetLogic() {
//     fallback.reset();
//     logic.clear();
//     logic.resize(GetCount());
// }

#include "GameCore/specializations/IndexList.hpp"

namespace GameCore {

// XP2 pending 0x210fa30
xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void">>::edit() {
    /* XP2 assembly
    0x210fa30: mov    rax,rdi
    0x210fa33: ret
    */
    xp2::unimplemented(0x210fa30);
}

// XP2 pending 0x214df00
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x214df00: push   rbx
    0x214df01: mov    rbx,rdi
    0x214df04: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x214df09: add    rbx,0x18
    0x214df0d: mov    rdi,rbx
    0x214df10: pop    rbx
    0x214df11: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x214df00);
}

// XP2 pending 0x214df70
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x214df70: jmp    1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x214df70);
}

// XP2 pending 0x214f140
const xp2::Type<"FixedPointT<8>"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x214f140: push   rbp
    0x214f141: push   rbx
    0x214f142: push   rax
    0x214f143: mov    ebp,esi
    0x214f145: mov    rbx,rdi
    0x214f148: test   ebp,ebp
    0x214f14a: js     214f169
    0x214f14c: mov    rdi,rbx
    0x214f14f: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x214f154: cmp    eax,ebp
    0x214f156: jle    214f169
    0x214f158: movsxd rsi,ebp
    0x214f15b: mov    rdi,rbx
    0x214f15e: add    rsp,0x8
    0x214f162: pop    rbx
    0x214f163: pop    rbp
    0x214f164: jmp    1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x214f169: add    rbx,0x18
    0x214f16d: mov    rax,rbx
    0x214f170: add    rsp,0x8
    0x214f174: pop    rbx
    0x214f175: pop    rbp
    0x214f176: ret
    */
    xp2::unimplemented(0x214f140);
}

// XP2 pending 0x214f6a0
void IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void">>::Reset(const xp2::Type<"FixedPointT<8>"> & value) {
    /* XP2 assembly
    0x214f6a0: push   r14
    0x214f6a2: push   rbx
    0x214f6a3: push   rax
    0x214f6a4: mov    r14,rsi
    0x214f6a7: mov    rbx,rdi
    0x214f6aa: lea    rdi,[rbx+0x18]
    0x214f6ae: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x214f6b3: call   1f32a70 <GameCore::Definitions::GetAiScoutUseDefinitions()@plt>
    0x214f6b8: mov    rdi,rax
    0x214f6bb: call   1f43ef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::GetCount() const@plt>
    0x214f6c0: mov    rdi,rbx
    0x214f6c3: mov    esi,eax
    0x214f6c5: mov    rdx,r14
    0x214f6c8: add    rsp,0x8
    0x214f6cc: pop    rbx
    0x214f6cd: pop    r14
    0x214f6cf: jmp    1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x214f6a0);
}

// XP2 pending 0x21511c0
void IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x21511c0: jmp    1e49190 <std::__1::enable_if<std::is_arithmetic<FixedPointT<8u> >::value||std::is_same<FixedPointT<8u>, FixedPointT<8u> >::value, void>::type GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>::DoReset<FixedPointT<8u> >()@plt>
    */
    xp2::unimplemented(0x21511c0);
}

// XP2 pending 0x2151270
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void>"> IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void">>::DoReset(xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x2151270: push   rbp
    0x2151271: push   r14
    0x2151273: push   rbx
    0x2151274: sub    rsp,0x10
    0x2151278: mov    rbx,rdi
    0x215127b: lea    rdi,[rbx+0x18]
    0x215127f: xor    esi,esi
    0x2151281: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2151286: call   1f32a70 <GameCore::Definitions::GetAiScoutUseDefinitions()@plt>
    0x215128b: mov    rdi,rax
    0x215128e: call   1f43ef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>::GetCount() const@plt>
    0x2151293: mov    ebp,eax
    0x2151295: lea    r14,[rsp+0x8]
    0x215129a: xor    esi,esi
    0x215129c: mov    rdi,r14
    0x215129f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21512a4: mov    rdi,rbx
    0x21512a7: mov    esi,ebp
    0x21512a9: mov    rdx,r14
    0x21512ac: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x21512b1: add    rsp,0x10
    0x21512b5: pop    rbx
    0x21512b6: pop    r14
    0x21512b8: pop    rbp
    0x21512b9: ret
    */
    xp2::unimplemented(0x2151270);
}

// XP2 pending 0x2156c60
const xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void">>::get() const {
    /* XP2 assembly
    0x2156c60: mov    rax,rdi
    0x2156c63: ret
    */
    xp2::unimplemented(0x2156c60);
}

// XP2 pending 0x2156cc0
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void">> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void">>::operator=(IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void">> &&) {
    /* XP2 assembly
    0x2156cc0: push   r14
    0x2156cc2: push   rbx
    0x2156cc3: push   rax
    0x2156cc4: mov    rbx,rsi
    0x2156cc7: mov    r14,rdi
    0x2156cca: call   1fb4650 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2156ccf: lea    rdi,[r14+0x18]
    0x2156cd3: add    rbx,0x18
    0x2156cd7: mov    rsi,rbx
    0x2156cda: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2156cdf: mov    rax,r14
    0x2156ce2: add    rsp,0x8
    0x2156ce6: pop    rbx
    0x2156ce7: pop    r14
    0x2156ce9: ret
    */
    xp2::unimplemented(0x2156cc0);
}

// XP2 pending 0x206c1a0
void IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::Reset(const xp2::Type<"FixedPointT<8>"> & value) {
    /* XP2 assembly
    0x206c1a0: push   r14
    0x206c1a2: push   rbx
    0x206c1a3: push   rax
    0x206c1a4: mov    r14,rsi
    0x206c1a7: mov    rbx,rdi
    0x206c1aa: lea    rdi,[rbx+0x18]
    0x206c1ae: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x206c1b3: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x206c1b8: mov    rdi,rax
    0x206c1bb: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x206c1c0: mov    rdi,rbx
    0x206c1c3: mov    esi,eax
    0x206c1c5: mov    rdx,r14
    0x206c1c8: add    rsp,0x8
    0x206c1cc: pop    rbx
    0x206c1cd: pop    r14
    0x206c1cf: jmp    1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x206c1a0);
}

// XP2 pending 0x206e0a0
const xp2::Type<"FixedPointT<8>"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x206e0a0: push   rbp
    0x206e0a1: push   rbx
    0x206e0a2: push   rax
    0x206e0a3: mov    ebp,esi
    0x206e0a5: mov    rbx,rdi
    0x206e0a8: test   ebp,ebp
    0x206e0aa: js     206e0c9
    0x206e0ac: mov    rdi,rbx
    0x206e0af: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x206e0b4: cmp    eax,ebp
    0x206e0b6: jle    206e0c9
    0x206e0b8: movsxd rsi,ebp
    0x206e0bb: mov    rdi,rbx
    0x206e0be: add    rsp,0x8
    0x206e0c2: pop    rbx
    0x206e0c3: pop    rbp
    0x206e0c4: jmp    1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x206e0c9: add    rbx,0x18
    0x206e0cd: mov    rax,rbx
    0x206e0d0: add    rsp,0x8
    0x206e0d4: pop    rbx
    0x206e0d5: pop    rbp
    0x206e0d6: ret
    */
    xp2::unimplemented(0x206e0a0);
}

// XP2 pending 0x206e0e0
xp2::Type<"FixedPointT<8>"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x206e0e0: push   rbp
    0x206e0e1: push   rbx
    0x206e0e2: push   rax
    0x206e0e3: mov    ebp,esi
    0x206e0e5: mov    rbx,rdi
    0x206e0e8: test   ebp,ebp
    0x206e0ea: js     206e109
    0x206e0ec: mov    rdi,rbx
    0x206e0ef: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x206e0f4: cmp    eax,ebp
    0x206e0f6: jle    206e109
    0x206e0f8: movsxd rsi,ebp
    0x206e0fb: mov    rdi,rbx
    0x206e0fe: add    rsp,0x8
    0x206e102: pop    rbx
    0x206e103: pop    rbp
    0x206e104: jmp    1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x206e109: add    rbx,0x18
    0x206e10d: mov    rax,rbx
    0x206e110: add    rsp,0x8
    0x206e114: pop    rbx
    0x206e115: pop    rbp
    0x206e116: ret
    */
    xp2::unimplemented(0x206e0e0);
}

// XP2 pending 0x206ff20
const xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::get() const {
    /* XP2 assembly
    0x206ff20: mov    rax,rdi
    0x206ff23: ret
    */
    xp2::unimplemented(0x206ff20);
}

// XP2 pending 0x2070a50
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x2070a50: push   rbx
    0x2070a51: mov    rbx,rdi
    0x2070a54: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2070a59: add    rbx,0x18
    0x2070a5d: mov    rdi,rbx
    0x2070a60: pop    rbx
    0x2070a61: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x2070a50);
}

// XP2 pending 0x2070af0
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::IndexList(IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> &&) {
    /* XP2 assembly
    0x2070af0: push   r14
    0x2070af2: push   rbx
    0x2070af3: push   rax
    0x2070af4: mov    rbx,rsi
    0x2070af7: mov    r14,rdi
    0x2070afa: call   1e332d0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2070aff: lea    rdi,[r14+0x18]
    0x2070b03: add    rbx,0x18
    0x2070b07: mov    rsi,rbx
    0x2070b0a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2070b0f: add    rsp,0x8
    0x2070b13: pop    rbx
    0x2070b14: pop    r14
    0x2070b16: ret
    0x2070b17: mov    rbx,rax
    0x2070b1a: mov    rdi,r14
    0x2070b1d: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2070b22: mov    rdi,rbx
    0x2070b25: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2070af0);
}

// XP2 pending 0x2070c00
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x2070c00: jmp    1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2070c00);
}

// XP2 pending 0x2070c10
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::operator=(const IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> &) {
    /* XP2 assembly
    0x2070c10: push   r14
    0x2070c12: push   rbx
    0x2070c13: push   rax
    0x2070c14: mov    rbx,rsi
    0x2070c17: mov    r14,rdi
    0x2070c1a: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2070c1f: lea    rdi,[r14+0x18]
    0x2070c23: add    rbx,0x18
    0x2070c27: mov    rsi,rbx
    0x2070c2a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2070c2f: mov    rax,r14
    0x2070c32: add    rsp,0x8
    0x2070c36: pop    rbx
    0x2070c37: pop    r14
    0x2070c39: ret
    */
    xp2::unimplemented(0x2070c10);
}

// XP2 pending 0x2070c90
void IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2070c90: jmp    1f1bc10 <std::__1::enable_if<std::is_arithmetic<FixedPointT<8u> >::value||std::is_same<FixedPointT<8u>, FixedPointT<8u> >::value, void>::type GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::DoReset<FixedPointT<8u> >()@plt>
    */
    xp2::unimplemented(0x2070c90);
}

// XP2 pending 0x2070d40
xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2070d40: mov    rax,rdi
    0x2070d43: ret
    */
    xp2::unimplemented(0x2070d40);
}

// XP2 pending 0x2070d50
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void>"> IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::DoReset(xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x2070d50: push   rbp
    0x2070d51: push   r14
    0x2070d53: push   rbx
    0x2070d54: sub    rsp,0x10
    0x2070d58: mov    rbx,rdi
    0x2070d5b: lea    rdi,[rbx+0x18]
    0x2070d5f: xor    esi,esi
    0x2070d61: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2070d66: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2070d6b: mov    rdi,rax
    0x2070d6e: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2070d73: mov    ebp,eax
    0x2070d75: lea    r14,[rsp+0x8]
    0x2070d7a: xor    esi,esi
    0x2070d7c: mov    rdi,r14
    0x2070d7f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2070d84: mov    rdi,rbx
    0x2070d87: mov    esi,ebp
    0x2070d89: mov    rdx,r14
    0x2070d8c: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2070d91: add    rsp,0x10
    0x2070d95: pop    rbx
    0x2070d96: pop    r14
    0x2070d98: pop    rbp
    0x2070d99: ret
    */
    xp2::unimplemented(0x2070d50);
}

// XP2 pending 0x21d57b0
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void">>::IndexList(const xp2::Type<"FixedPointT<8>"> & init) {
    /* XP2 assembly
    0x21d57b0: push   r14
    0x21d57b2: push   rbx
    0x21d57b3: push   rax
    0x21d57b4: mov    r14,rsi
    0x21d57b7: mov    rbx,rdi
    0x21d57ba: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21d57bf: lea    rdi,[rbx+0x18]
    0x21d57c3: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x21d57c8: mov    rdi,rbx
    0x21d57cb: mov    rsi,r14
    0x21d57ce: call   1f29dd0 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::Reset(FixedPointT<8u> const&)@plt>
    0x21d57d3: add    rsp,0x8
    0x21d57d7: pop    rbx
    0x21d57d8: pop    r14
    0x21d57da: ret
    0x21d57db: mov    r14,rax
    0x21d57de: mov    rdi,rbx
    0x21d57e1: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21d57e6: mov    rdi,r14
    0x21d57e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21d57b0);
}

// XP2 pending 0x21d5830
xp2::Type<"FixedPointT<8>"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x21d5830: push   rbp
    0x21d5831: push   rbx
    0x21d5832: push   rax
    0x21d5833: mov    ebp,esi
    0x21d5835: mov    rbx,rdi
    0x21d5838: test   ebp,ebp
    0x21d583a: js     21d5859
    0x21d583c: mov    rdi,rbx
    0x21d583f: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21d5844: cmp    eax,ebp
    0x21d5846: jle    21d5859
    0x21d5848: movsxd rsi,ebp
    0x21d584b: mov    rdi,rbx
    0x21d584e: add    rsp,0x8
    0x21d5852: pop    rbx
    0x21d5853: pop    rbp
    0x21d5854: jmp    1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21d5859: add    rbx,0x18
    0x21d585d: mov    rax,rbx
    0x21d5860: add    rsp,0x8
    0x21d5864: pop    rbx
    0x21d5865: pop    rbp
    0x21d5866: ret
    */
    xp2::unimplemented(0x21d5830);
}

// XP2 pending 0x21d58b0
xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator"> IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void">>::begin() {
    /* XP2 assembly
    0x21d58b0: jmp    1e8fa70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    xp2::unimplemented(0x21d58b0);
}

// XP2 pending 0x21d58c0
xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator"> IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void">>::end() {
    /* XP2 assembly
    0x21d58c0: jmp    1f3c9e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    */
    xp2::unimplemented(0x21d58c0);
}

// XP2 pending 0x21d5a80
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x21d5a80: jmp    1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x21d5a80);
}

// XP2 pending 0x21d6ed0
void IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void">>::Reset(const xp2::Type<"FixedPointT<8>"> & value) {
    /* XP2 assembly
    0x21d6ed0: push   r14
    0x21d6ed2: push   rbx
    0x21d6ed3: push   rax
    0x21d6ed4: mov    r14,rsi
    0x21d6ed7: mov    rbx,rdi
    0x21d6eda: lea    rdi,[rbx+0x18]
    0x21d6ede: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21d6ee3: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x21d6ee8: mov    rdi,rax
    0x21d6eeb: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x21d6ef0: mov    rdi,rbx
    0x21d6ef3: mov    esi,eax
    0x21d6ef5: mov    rdx,r14
    0x21d6ef8: add    rsp,0x8
    0x21d6efc: pop    rbx
    0x21d6efd: pop    r14
    0x21d6eff: jmp    1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x21d6ed0);
}

// XP2 pending 0x1fe3c40
void IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">>::Reset(const xp2::Type<"FixedPointT<8>"> & value) {
    /* XP2 assembly
    0x1fe3c40: push   r14
    0x1fe3c42: push   rbx
    0x1fe3c43: push   rax
    0x1fe3c44: mov    r14,rsi
    0x1fe3c47: mov    rbx,rdi
    0x1fe3c4a: lea    rdi,[rbx+0x18]
    0x1fe3c4e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fe3c53: call   1e3cf10 <GameCore::Definitions::GetPseudoYieldDefinitions()@plt>
    0x1fe3c58: mov    rdi,rax
    0x1fe3c5b: call   1f47810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::GetCount() const@plt>
    0x1fe3c60: mov    rdi,rbx
    0x1fe3c63: mov    esi,eax
    0x1fe3c65: mov    rdx,r14
    0x1fe3c68: add    rsp,0x8
    0x1fe3c6c: pop    rbx
    0x1fe3c6d: pop    r14
    0x1fe3c6f: jmp    1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x1fe3c40);
}

// XP2 pending 0x1ff75c0
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x1ff75c0: push   rbx
    0x1ff75c1: mov    rbx,rdi
    0x1ff75c4: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ff75c9: add    rbx,0x18
    0x1ff75cd: mov    rdi,rbx
    0x1ff75d0: pop    rbx
    0x1ff75d1: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x1ff75c0);
}

// XP2 pending 0x1ff80c0
void IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x1ff80c0: jmp    1e67f50 <std::__1::enable_if<std::is_arithmetic<FixedPointT<8u> >::value||std::is_same<FixedPointT<8u>, FixedPointT<8u> >::value, void>::type GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::DoReset<FixedPointT<8u> >()@plt>
    */
    xp2::unimplemented(0x1ff80c0);
}

// XP2 pending 0x1ff8170
xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">>::edit() {
    /* XP2 assembly
    0x1ff8170: mov    rax,rdi
    0x1ff8173: ret
    */
    xp2::unimplemented(0x1ff8170);
}

// XP2 pending 0x1ff8180
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void>"> IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">>::DoReset(xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x1ff8180: push   rbp
    0x1ff8181: push   r14
    0x1ff8183: push   rbx
    0x1ff8184: sub    rsp,0x10
    0x1ff8188: mov    rbx,rdi
    0x1ff818b: lea    rdi,[rbx+0x18]
    0x1ff818f: xor    esi,esi
    0x1ff8191: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x1ff8196: call   1e3cf10 <GameCore::Definitions::GetPseudoYieldDefinitions()@plt>
    0x1ff819b: mov    rdi,rax
    0x1ff819e: call   1f47810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::GetCount() const@plt>
    0x1ff81a3: mov    ebp,eax
    0x1ff81a5: lea    r14,[rsp+0x8]
    0x1ff81aa: xor    esi,esi
    0x1ff81ac: mov    rdi,r14
    0x1ff81af: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ff81b4: mov    rdi,rbx
    0x1ff81b7: mov    esi,ebp
    0x1ff81b9: mov    rdx,r14
    0x1ff81bc: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x1ff81c1: add    rsp,0x10
    0x1ff81c5: pop    rbx
    0x1ff81c6: pop    r14
    0x1ff81c8: pop    rbp
    0x1ff81c9: ret
    */
    xp2::unimplemented(0x1ff8180);
}

// XP2 pending 0x1ff8400
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x1ff8400: jmp    1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x1ff8400);
}

// XP2 pending 0x1ff84e0
const xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">>::get() const {
    /* XP2 assembly
    0x1ff84e0: mov    rax,rdi
    0x1ff84e3: ret
    */
    xp2::unimplemented(0x1ff84e0);
}

// XP2 pending 0x1ff8540
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">>::operator=(IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">> &&) {
    /* XP2 assembly
    0x1ff8540: push   r14
    0x1ff8542: push   rbx
    0x1ff8543: push   rax
    0x1ff8544: mov    rbx,rsi
    0x1ff8547: mov    r14,rdi
    0x1ff854a: call   1fb4650 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x1ff854f: lea    rdi,[r14+0x18]
    0x1ff8553: add    rbx,0x18
    0x1ff8557: mov    rsi,rbx
    0x1ff855a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1ff855f: mov    rax,r14
    0x1ff8562: add    rsp,0x8
    0x1ff8566: pop    rbx
    0x1ff8567: pop    r14
    0x1ff8569: ret
    */
    xp2::unimplemented(0x1ff8540);
}

// XP2 pending 0x1ffadf0
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">>::operator=(const IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">> &) {
    /* XP2 assembly
    0x1ffadf0: push   r14
    0x1ffadf2: push   rbx
    0x1ffadf3: push   rax
    0x1ffadf4: mov    rbx,rsi
    0x1ffadf7: mov    r14,rdi
    0x1ffadfa: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffadff: lea    rdi,[r14+0x18]
    0x1ffae03: add    rbx,0x18
    0x1ffae07: mov    rsi,rbx
    0x1ffae0a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1ffae0f: mov    rax,r14
    0x1ffae12: add    rsp,0x8
    0x1ffae16: pop    rbx
    0x1ffae17: pop    r14
    0x1ffae19: ret
    */
    xp2::unimplemented(0x1ffadf0);
}

// XP2 pending 0x20e0f90
const xp2::Type<"FixedPointT<8>"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x20e0f90: push   rbp
    0x20e0f91: push   rbx
    0x20e0f92: push   rax
    0x20e0f93: mov    ebp,esi
    0x20e0f95: mov    rbx,rdi
    0x20e0f98: test   ebp,ebp
    0x20e0f9a: js     20e0fb9
    0x20e0f9c: mov    rdi,rbx
    0x20e0f9f: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20e0fa4: cmp    eax,ebp
    0x20e0fa6: jle    20e0fb9
    0x20e0fa8: movsxd rsi,ebp
    0x20e0fab: mov    rdi,rbx
    0x20e0fae: add    rsp,0x8
    0x20e0fb2: pop    rbx
    0x20e0fb3: pop    rbp
    0x20e0fb4: jmp    1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20e0fb9: add    rbx,0x18
    0x20e0fbd: mov    rax,rbx
    0x20e0fc0: add    rsp,0x8
    0x20e0fc4: pop    rbx
    0x20e0fc5: pop    rbp
    0x20e0fc6: ret
    */
    xp2::unimplemented(0x20e0f90);
}

// XP2 pending 0x2127260
void IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">>::Initialize(const xp2::Type<"FixedPointT<8>"> & init) {
    /* XP2 assembly
    0x2127260: jmp    1f3ee20 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void>::Reset(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2127260);
}

// XP2 pending 0x2127bf0
xp2::Type<"FixedPointT<8>"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>, &GameCore::Definitions::GetPseudoYieldDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x2127bf0: push   rbp
    0x2127bf1: push   rbx
    0x2127bf2: push   rax
    0x2127bf3: mov    ebp,esi
    0x2127bf5: mov    rbx,rdi
    0x2127bf8: test   ebp,ebp
    0x2127bfa: js     2127c19
    0x2127bfc: mov    rdi,rbx
    0x2127bff: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2127c04: cmp    eax,ebp
    0x2127c06: jle    2127c19
    0x2127c08: movsxd rsi,ebp
    0x2127c0b: mov    rdi,rbx
    0x2127c0e: add    rsp,0x8
    0x2127c12: pop    rbx
    0x2127c13: pop    rbp
    0x2127c14: jmp    1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2127c19: add    rbx,0x18
    0x2127c1d: mov    rax,rbx
    0x2127c20: add    rsp,0x8
    0x2127c24: pop    rbx
    0x2127c25: pop    rbp
    0x2127c26: ret
    */
    xp2::unimplemented(0x2127bf0);
}

// XP2 pending 0x20a1410
const xp2::Type<"FixedPointT<8>"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x20a1410: push   rbp
    0x20a1411: push   rbx
    0x20a1412: push   rax
    0x20a1413: mov    ebp,esi
    0x20a1415: mov    rbx,rdi
    0x20a1418: test   ebp,ebp
    0x20a141a: js     20a1439
    0x20a141c: mov    rdi,rbx
    0x20a141f: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20a1424: cmp    eax,ebp
    0x20a1426: jle    20a1439
    0x20a1428: movsxd rsi,ebp
    0x20a142b: mov    rdi,rbx
    0x20a142e: add    rsp,0x8
    0x20a1432: pop    rbx
    0x20a1433: pop    rbp
    0x20a1434: jmp    1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20a1439: add    rbx,0x18
    0x20a143d: mov    rax,rbx
    0x20a1440: add    rsp,0x8
    0x20a1444: pop    rbx
    0x20a1445: pop    rbp
    0x20a1446: ret
    */
    xp2::unimplemented(0x20a1410);
}

// XP2 pending 0x2b73dc0
xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::const_iterator"> IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::begin() const {
    /* XP2 assembly
    0x2b73dc0: jmp    1e8d860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x2b73dc0);
}

// XP2 pending 0x2b74010
void IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::Reset(const xp2::Type<"FixedPointT<8>"> & value) {
    /* XP2 assembly
    0x2b74010: push   r14
    0x2b74012: push   rbx
    0x2b74013: push   rax
    0x2b74014: mov    r14,rsi
    0x2b74017: mov    rbx,rdi
    0x2b7401a: lea    rdi,[rbx+0x18]
    0x2b7401e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2b74023: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2b74028: mov    rdi,rax
    0x2b7402b: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x2b74030: mov    rdi,rbx
    0x2b74033: mov    esi,eax
    0x2b74035: mov    rdx,r14
    0x2b74038: add    rsp,0x8
    0x2b7403c: pop    rbx
    0x2b7403d: pop    r14
    0x2b7403f: jmp    1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2b74010);
}

// XP2 pending 0x2b741f0
xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >::iterator"> IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::begin() {
    /* XP2 assembly
    0x2b741f0: jmp    1e8fa70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    xp2::unimplemented(0x2b741f0);
}

// XP2 pending 0x2b74920
xp2::Type<"FixedPointT<8>"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x2b74920: push   rbp
    0x2b74921: push   rbx
    0x2b74922: push   rax
    0x2b74923: mov    ebp,esi
    0x2b74925: mov    rbx,rdi
    0x2b74928: test   ebp,ebp
    0x2b7492a: js     2b74949
    0x2b7492c: mov    rdi,rbx
    0x2b7492f: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2b74934: cmp    eax,ebp
    0x2b74936: jle    2b74949
    0x2b74938: movsxd rsi,ebp
    0x2b7493b: mov    rdi,rbx
    0x2b7493e: add    rsp,0x8
    0x2b74942: pop    rbx
    0x2b74943: pop    rbp
    0x2b74944: jmp    1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2b74949: add    rbx,0x18
    0x2b7494d: mov    rax,rbx
    0x2b74950: add    rsp,0x8
    0x2b74954: pop    rbx
    0x2b74955: pop    rbp
    0x2b74956: ret
    */
    xp2::unimplemented(0x2b74920);
}

// XP2 pending 0x2b74b30
void IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2b74b30: jmp    1e005d0 <std::__1::enable_if<std::is_arithmetic<FixedPointT<8u> >::value||std::is_same<FixedPointT<8u>, FixedPointT<8u> >::value, void>::type GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::DoReset<FixedPointT<8u> >()@plt>
    */
    xp2::unimplemented(0x2b74b30);
}

// XP2 pending 0x2b75120
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::operator=(const IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> &) {
    /* XP2 assembly
    0x2b75120: push   r14
    0x2b75122: push   rbx
    0x2b75123: push   rax
    0x2b75124: mov    rbx,rsi
    0x2b75127: mov    r14,rdi
    0x2b7512a: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2b7512f: lea    rdi,[r14+0x18]
    0x2b75133: add    rbx,0x18
    0x2b75137: mov    rsi,rbx
    0x2b7513a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2b7513f: mov    rax,r14
    0x2b75142: add    rsp,0x8
    0x2b75146: pop    rbx
    0x2b75147: pop    r14
    0x2b75149: ret
    */
    xp2::unimplemented(0x2b75120);
}

// XP2 pending 0x2b78350
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x2b78350: push   rbx
    0x2b78351: mov    rbx,rdi
    0x2b78354: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2b78359: add    rbx,0x18
    0x2b7835d: mov    rdi,rbx
    0x2b78360: pop    rbx
    0x2b78361: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x2b78350);
}

// XP2 pending 0x2b78e50
xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2b78e50: mov    rax,rdi
    0x2b78e53: ret
    */
    xp2::unimplemented(0x2b78e50);
}

// XP2 pending 0x2b78e60
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x2b78e60: jmp    1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2b78e60);
}

// XP2 pending 0x2b78eb0
const xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::get() const {
    /* XP2 assembly
    0x2b78eb0: mov    rax,rdi
    0x2b78eb3: ret
    */
    xp2::unimplemented(0x2b78eb0);
}

// XP2 pending 0x2b78ef0
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::operator=(IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> &&) {
    /* XP2 assembly
    0x2b78ef0: push   r14
    0x2b78ef2: push   rbx
    0x2b78ef3: push   rax
    0x2b78ef4: mov    rbx,rsi
    0x2b78ef7: mov    r14,rdi
    0x2b78efa: call   1fb4650 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2b78eff: lea    rdi,[r14+0x18]
    0x2b78f03: add    rbx,0x18
    0x2b78f07: mov    rsi,rbx
    0x2b78f0a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2b78f0f: mov    rax,r14
    0x2b78f12: add    rsp,0x8
    0x2b78f16: pop    rbx
    0x2b78f17: pop    r14
    0x2b78f19: ret
    */
    xp2::unimplemented(0x2b78ef0);
}

// XP2 pending 0x2b7b720
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void>"> IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::DoReset(xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x2b7b720: push   rbp
    0x2b7b721: push   r14
    0x2b7b723: push   rbx
    0x2b7b724: sub    rsp,0x10
    0x2b7b728: mov    rbx,rdi
    0x2b7b72b: lea    rdi,[rbx+0x18]
    0x2b7b72f: xor    esi,esi
    0x2b7b731: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2b7b736: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2b7b73b: mov    rdi,rax
    0x2b7b73e: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x2b7b743: mov    ebp,eax
    0x2b7b745: lea    r14,[rsp+0x8]
    0x2b7b74a: xor    esi,esi
    0x2b7b74c: mov    rdi,r14
    0x2b7b74f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2b7b754: mov    rdi,rbx
    0x2b7b757: mov    esi,ebp
    0x2b7b759: mov    rdx,r14
    0x2b7b75c: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2b7b761: add    rsp,0x10
    0x2b7b765: pop    rbx
    0x2b7b766: pop    r14
    0x2b7b768: pop    rbp
    0x2b7b769: ret
    */
    xp2::unimplemented(0x2b7b720);
}

// XP2 pending 0x1fe3cc0
void IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::Reset(const xp2::Type<"FixedPointT<8>"> & value) {
    /* XP2 assembly
    0x1fe3cc0: push   r14
    0x1fe3cc2: push   rbx
    0x1fe3cc3: push   rax
    0x1fe3cc4: mov    r14,rsi
    0x1fe3cc7: mov    rbx,rdi
    0x1fe3cca: lea    rdi,[rbx+0x18]
    0x1fe3cce: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1fe3cd3: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1fe3cd8: mov    rdi,rax
    0x1fe3cdb: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1fe3ce0: mov    rdi,rbx
    0x1fe3ce3: mov    esi,eax
    0x1fe3ce5: mov    rdx,r14
    0x1fe3ce8: add    rsp,0x8
    0x1fe3cec: pop    rbx
    0x1fe3ced: pop    r14
    0x1fe3cef: jmp    1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x1fe3cc0);
}

// XP2 pending 0x1fe5420
xp2::Type<"FixedPointT<8>"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x1fe5420: push   rbp
    0x1fe5421: push   rbx
    0x1fe5422: push   rax
    0x1fe5423: mov    ebp,esi
    0x1fe5425: mov    rbx,rdi
    0x1fe5428: test   ebp,ebp
    0x1fe542a: js     1fe5449
    0x1fe542c: mov    rdi,rbx
    0x1fe542f: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x1fe5434: cmp    eax,ebp
    0x1fe5436: jle    1fe5449
    0x1fe5438: movsxd rsi,ebp
    0x1fe543b: mov    rdi,rbx
    0x1fe543e: add    rsp,0x8
    0x1fe5442: pop    rbx
    0x1fe5443: pop    rbp
    0x1fe5444: jmp    1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x1fe5449: add    rbx,0x18
    0x1fe544d: mov    rax,rbx
    0x1fe5450: add    rsp,0x8
    0x1fe5454: pop    rbx
    0x1fe5455: pop    rbp
    0x1fe5456: ret
    */
    xp2::unimplemented(0x1fe5420);
}

// XP2 pending 0x1ff6650
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x1ff6650: push   rbx
    0x1ff6651: mov    rbx,rdi
    0x1ff6654: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x1ff6659: add    rbx,0x18
    0x1ff665d: mov    rdi,rbx
    0x1ff6660: pop    rbx
    0x1ff6661: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x1ff6650);
}

// XP2 pending 0x1ff7150
void IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x1ff7150: jmp    1e99070 <std::__1::enable_if<std::is_arithmetic<FixedPointT<8u> >::value||std::is_same<FixedPointT<8u>, FixedPointT<8u> >::value, void>::type GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::DoReset<FixedPointT<8u> >()@plt>
    */
    xp2::unimplemented(0x1ff7150);
}

// XP2 pending 0x1ff7200
xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::edit() {
    /* XP2 assembly
    0x1ff7200: mov    rax,rdi
    0x1ff7203: ret
    */
    xp2::unimplemented(0x1ff7200);
}

// XP2 pending 0x1ff7210
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<FixedPointT<8> >::value || std::is_same<FixedPointT<8>, FixedPoint>::value, void>"> IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::DoReset(xp2::Specialization<"FixedPointT<8>">) {
    /* XP2 assembly
    0x1ff7210: push   rbp
    0x1ff7211: push   r14
    0x1ff7213: push   rbx
    0x1ff7214: sub    rsp,0x10
    0x1ff7218: mov    rbx,rdi
    0x1ff721b: lea    rdi,[rbx+0x18]
    0x1ff721f: xor    esi,esi
    0x1ff7221: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x1ff7226: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x1ff722b: mov    rdi,rax
    0x1ff722e: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x1ff7233: mov    ebp,eax
    0x1ff7235: lea    r14,[rsp+0x8]
    0x1ff723a: xor    esi,esi
    0x1ff723c: mov    rdi,r14
    0x1ff723f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x1ff7244: mov    rdi,rbx
    0x1ff7247: mov    esi,ebp
    0x1ff7249: mov    rdx,r14
    0x1ff724c: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x1ff7251: add    rsp,0x10
    0x1ff7255: pop    rbx
    0x1ff7256: pop    r14
    0x1ff7258: pop    rbp
    0x1ff7259: ret
    */
    xp2::unimplemented(0x1ff7210);
}

// XP2 pending 0x1ff7470
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x1ff7470: jmp    1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x1ff7470);
}

// XP2 pending 0x1ff7550
const xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::get() const {
    /* XP2 assembly
    0x1ff7550: mov    rax,rdi
    0x1ff7553: ret
    */
    xp2::unimplemented(0x1ff7550);
}

// XP2 pending 0x1ff7590
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::operator=(IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &&) {
    /* XP2 assembly
    0x1ff7590: push   r14
    0x1ff7592: push   rbx
    0x1ff7593: push   rax
    0x1ff7594: mov    rbx,rsi
    0x1ff7597: mov    r14,rdi
    0x1ff759a: call   1fb4650 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x1ff759f: lea    rdi,[r14+0x18]
    0x1ff75a3: add    rbx,0x18
    0x1ff75a7: mov    rsi,rbx
    0x1ff75aa: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1ff75af: mov    rax,r14
    0x1ff75b2: add    rsp,0x8
    0x1ff75b6: pop    rbx
    0x1ff75b7: pop    r14
    0x1ff75b9: ret
    */
    xp2::unimplemented(0x1ff7590);
}

// XP2 pending 0x1ffac80
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::operator=(const IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &) {
    /* XP2 assembly
    0x1ffac80: push   r14
    0x1ffac82: push   rbx
    0x1ffac83: push   rax
    0x1ffac84: mov    rbx,rsi
    0x1ffac87: mov    r14,rdi
    0x1ffac8a: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x1ffac8f: lea    rdi,[r14+0x18]
    0x1ffac93: add    rbx,0x18
    0x1ffac97: mov    rsi,rbx
    0x1ffac9a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x1ffac9f: mov    rax,r14
    0x1ffaca2: add    rsp,0x8
    0x1ffaca6: pop    rbx
    0x1ffaca7: pop    r14
    0x1ffaca9: ret
    */
    xp2::unimplemented(0x1ffac80);
}

// XP2 pending 0x20e1010
const xp2::Type<"FixedPointT<8>"> & IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x20e1010: push   rbp
    0x20e1011: push   rbx
    0x20e1012: push   rax
    0x20e1013: mov    ebp,esi
    0x20e1015: mov    rbx,rdi
    0x20e1018: test   ebp,ebp
    0x20e101a: js     20e1039
    0x20e101c: mov    rdi,rbx
    0x20e101f: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20e1024: cmp    eax,ebp
    0x20e1026: jle    20e1039
    0x20e1028: movsxd rsi,ebp
    0x20e102b: mov    rdi,rbx
    0x20e102e: add    rsp,0x8
    0x20e1032: pop    rbx
    0x20e1033: pop    rbp
    0x20e1034: jmp    1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20e1039: add    rbx,0x18
    0x20e103d: mov    rax,rbx
    0x20e1040: add    rsp,0x8
    0x20e1044: pop    rbx
    0x20e1045: pop    rbp
    0x20e1046: ret
    */
    xp2::unimplemented(0x20e1010);
}

// XP2 pending 0x21272b0
void IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::Initialize(const xp2::Type<"FixedPointT<8>"> & init) {
    /* XP2 assembly
    0x21272b0: jmp    1e18f30 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x21272b0);
}

// XP2 pending 0x271bcd0
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::IndexList(const IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &) {
    /* XP2 assembly
    0x271bcd0: push   r14
    0x271bcd2: push   rbx
    0x271bcd3: push   rax
    0x271bcd4: mov    r14,rsi
    0x271bcd7: mov    rbx,rdi
    0x271bcda: call   1e2a0f0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x271bcdf: add    rbx,0x18
    0x271bce3: add    r14,0x18
    0x271bce7: mov    rdi,rbx
    0x271bcea: mov    rsi,r14
    0x271bced: add    rsp,0x8
    0x271bcf1: pop    rbx
    0x271bcf2: pop    r14
    0x271bcf4: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x271bcd0);
}

// XP2 pending 0x2b37580
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::IndexList(IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &&) {
    /* XP2 assembly
    0x2b37580: push   r14
    0x2b37582: push   rbx
    0x2b37583: push   rax
    0x2b37584: mov    r14,rsi
    0x2b37587: mov    rbx,rdi
    0x2b3758a: call   1e332d0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2b3758f: add    rbx,0x18
    0x2b37593: add    r14,0x18
    0x2b37597: mov    rdi,rbx
    0x2b3759a: mov    rsi,r14
    0x2b3759d: add    rsp,0x8
    0x2b375a1: pop    rbx
    0x2b375a2: pop    r14
    0x2b375a4: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2b37580);
}

// XP2 pending 0x2b98270
IndexList<xp2::Type<"FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::IndexList(const xp2::Type<"FixedPointT<8>"> & init) {
    /* XP2 assembly
    0x2b98270: push   r14
    0x2b98272: push   rbx
    0x2b98273: push   rax
    0x2b98274: mov    r14,rsi
    0x2b98277: mov    rbx,rdi
    0x2b9827a: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2b9827f: lea    rdi,[rbx+0x18]
    0x2b98283: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2b98288: mov    rdi,rbx
    0x2b9828b: mov    rsi,r14
    0x2b9828e: call   1e18f30 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset(FixedPointT<8u> const&)@plt>
    0x2b98293: add    rsp,0x8
    0x2b98297: pop    rbx
    0x2b98298: pop    r14
    0x2b9829a: ret
    0x2b9829b: mov    r14,rax
    0x2b9829e: mov    rdi,rbx
    0x2b982a1: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2b982a6: mov    rdi,r14
    0x2b982a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b98270);
}

// XP2 pending 0x26b7660
IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x26b7660: jmp    1e2dee0 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&), Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x26b7660);
}

// XP2 pending 0x26b7670
IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x26b7670: jmp    1e2eda0 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&), Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26b7670);
}

// XP2 pending 0x26b8460
xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*&)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &)"> IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x26b8460: push   rbp
    0x26b8461: push   rbx
    0x26b8462: push   rax
    0x26b8463: mov    ebp,esi
    0x26b8465: mov    rbx,rdi
    0x26b8468: test   ebp,ebp
    0x26b846a: js     26b8489
    0x26b846c: mov    rdi,rbx
    0x26b846f: call   1f17df0 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&), Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b8474: cmp    eax,ebp
    0x26b8476: jle    26b8489
    0x26b8478: movsxd rsi,ebp
    0x26b847b: mov    rdi,rbx
    0x26b847e: add    rsp,0x8
    0x26b8482: pop    rbx
    0x26b8483: pop    rbp
    0x26b8484: jmp    1f4ab50 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&), Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b8489: add    rbx,0x18
    0x26b848d: mov    rax,rbx
    0x26b8490: add    rsp,0x8
    0x26b8494: pop    rbx
    0x26b8495: pop    rbp
    0x26b8496: ret
    */
    xp2::unimplemented(0x26b8460);
}

// XP2 pending 0x26b8980
void IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::Reset(xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &)"> value) {
    /* XP2 assembly
    0x26b8980: push   r14
    0x26b8982: push   rbx
    0x26b8983: push   rax
    0x26b8984: mov    r14,rsi
    0x26b8987: mov    rbx,rdi
    0x26b898a: mov    rax,QWORD PTR [r14]
    0x26b898d: mov    QWORD PTR [rbx+0x18],rax
    0x26b8991: call   1f85070 <GameCore::Definitions::GetNodeDefinitionDefinitions()@plt>
    0x26b8996: mov    rdi,rax
    0x26b8999: call   1e3d040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::GetCount() const@plt>
    0x26b899e: mov    rdi,rbx
    0x26b89a1: mov    esi,eax
    0x26b89a3: mov    rdx,r14
    0x26b89a6: add    rsp,0x8
    0x26b89aa: pop    rbx
    0x26b89ab: pop    r14
    0x26b89ad: jmp    1f764b0 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&), Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::AI::BehaviorTree::ACTION_STATE (* const&)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&))@plt>
    */
    xp2::unimplemented(0x26b8980);
}

// XP2 pending 0x26b76a0
IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x26b76a0: jmp    1f82b00 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x26b76a0);
}

// XP2 pending 0x26b76b0
IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x26b76b0: jmp    1f13c30 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26b76b0);
}

// XP2 pending 0x26b84a0
xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*&)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &)"> IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x26b84a0: push   rbp
    0x26b84a1: push   rbx
    0x26b84a2: push   rax
    0x26b84a3: mov    ebp,esi
    0x26b84a5: mov    rbx,rdi
    0x26b84a8: test   ebp,ebp
    0x26b84aa: js     26b84c9
    0x26b84ac: mov    rdi,rbx
    0x26b84af: call   1faeb70 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b84b4: cmp    eax,ebp
    0x26b84b6: jle    26b84c9
    0x26b84b8: movsxd rsi,ebp
    0x26b84bb: mov    rdi,rbx
    0x26b84be: add    rsp,0x8
    0x26b84c2: pop    rbx
    0x26b84c3: pop    rbp
    0x26b84c4: jmp    1eb5200 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b84c9: add    rbx,0x18
    0x26b84cd: mov    rax,rbx
    0x26b84d0: add    rsp,0x8
    0x26b84d4: pop    rbx
    0x26b84d5: pop    rbp
    0x26b84d6: ret
    */
    xp2::unimplemented(0x26b84a0);
}

// XP2 pending 0x26b89c0
void IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::Reset(xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &)"> value) {
    /* XP2 assembly
    0x26b89c0: push   r14
    0x26b89c2: push   rbx
    0x26b89c3: push   rax
    0x26b89c4: mov    r14,rsi
    0x26b89c7: mov    rbx,rdi
    0x26b89ca: mov    rax,QWORD PTR [r14]
    0x26b89cd: mov    QWORD PTR [rbx+0x18],rax
    0x26b89d1: call   1f85070 <GameCore::Definitions::GetNodeDefinitionDefinitions()@plt>
    0x26b89d6: mov    rdi,rax
    0x26b89d9: call   1e3d040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::GetCount() const@plt>
    0x26b89de: mov    rdi,rbx
    0x26b89e1: mov    esi,eax
    0x26b89e3: mov    rdx,r14
    0x26b89e6: add    rsp,0x8
    0x26b89ea: pop    rbx
    0x26b89eb: pop    r14
    0x26b89ed: jmp    1e2d060 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::AI::BehaviorTree::ACTION_STATE (* const&)(GameCore::AI::BehaviorTree::DecisionState&, GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&))@plt>
    */
    xp2::unimplemented(0x26b89c0);
}

// XP2 pending 0x26b76e0
IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x26b76e0: jmp    1f02520 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x26b76e0);
}

// XP2 pending 0x26b76f0
IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x26b76f0: jmp    1ea3050 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26b76f0);
}

// XP2 pending 0x26b8520
xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*&)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &)"> IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x26b8520: push   rbp
    0x26b8521: push   rbx
    0x26b8522: push   rax
    0x26b8523: mov    ebp,esi
    0x26b8525: mov    rbx,rdi
    0x26b8528: test   ebp,ebp
    0x26b852a: js     26b8549
    0x26b852c: mov    rdi,rbx
    0x26b852f: call   1e780a0 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b8534: cmp    eax,ebp
    0x26b8536: jle    26b8549
    0x26b8538: movsxd rsi,ebp
    0x26b853b: mov    rdi,rbx
    0x26b853e: add    rsp,0x8
    0x26b8542: pop    rbx
    0x26b8543: pop    rbp
    0x26b8544: jmp    1e57350 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b8549: add    rbx,0x18
    0x26b854d: mov    rax,rbx
    0x26b8550: add    rsp,0x8
    0x26b8554: pop    rbx
    0x26b8555: pop    rbp
    0x26b8556: ret
    */
    xp2::unimplemented(0x26b8520);
}

// XP2 pending 0x26b8a80
void IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::Reset(xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &)"> value) {
    /* XP2 assembly
    0x26b8a80: push   r14
    0x26b8a82: push   rbx
    0x26b8a83: push   rax
    0x26b8a84: mov    r14,rsi
    0x26b8a87: mov    rbx,rdi
    0x26b8a8a: mov    rax,QWORD PTR [r14]
    0x26b8a8d: mov    QWORD PTR [rbx+0x18],rax
    0x26b8a91: call   1f85070 <GameCore::Definitions::GetNodeDefinitionDefinitions()@plt>
    0x26b8a96: mov    rdi,rax
    0x26b8a99: call   1e3d040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::GetCount() const@plt>
    0x26b8a9e: mov    rdi,rbx
    0x26b8aa1: mov    esi,eax
    0x26b8aa3: mov    rdx,r14
    0x26b8aa6: add    rsp,0x8
    0x26b8aaa: pop    rbx
    0x26b8aab: pop    r14
    0x26b8aad: jmp    1e19e70 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::AI::BehaviorTree::ACTION_STATE (* const&)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&))@plt>
    */
    xp2::unimplemented(0x26b8a80);
}

// XP2 pending 0x26b76c0
IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x26b76c0: jmp    1e81550 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x26b76c0);
}

// XP2 pending 0x26b76d0
IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x26b76d0: jmp    1f20770 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26b76d0);
}

// XP2 pending 0x26b84e0
xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*&)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &)"> IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x26b84e0: push   rbp
    0x26b84e1: push   rbx
    0x26b84e2: push   rax
    0x26b84e3: mov    ebp,esi
    0x26b84e5: mov    rbx,rdi
    0x26b84e8: test   ebp,ebp
    0x26b84ea: js     26b8509
    0x26b84ec: mov    rdi,rbx
    0x26b84ef: call   1f5f0d0 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b84f4: cmp    eax,ebp
    0x26b84f6: jle    26b8509
    0x26b84f8: movsxd rsi,ebp
    0x26b84fb: mov    rdi,rbx
    0x26b84fe: add    rsp,0x8
    0x26b8502: pop    rbx
    0x26b8503: pop    rbp
    0x26b8504: jmp    1e667f0 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b8509: add    rbx,0x18
    0x26b850d: mov    rax,rbx
    0x26b8510: add    rsp,0x8
    0x26b8514: pop    rbx
    0x26b8515: pop    rbp
    0x26b8516: ret
    */
    xp2::unimplemented(0x26b84e0);
}

// XP2 pending 0x26b8a40
void IndexList<xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::Reset(xp2::Type<"GameCore::AI::BehaviorTree::ACTION_STATE (*const &)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &)"> value) {
    /* XP2 assembly
    0x26b8a40: push   r14
    0x26b8a42: push   rbx
    0x26b8a43: push   rax
    0x26b8a44: mov    r14,rsi
    0x26b8a47: mov    rbx,rdi
    0x26b8a4a: mov    rax,QWORD PTR [r14]
    0x26b8a4d: mov    QWORD PTR [rbx+0x18],rax
    0x26b8a51: call   1f85070 <GameCore::Definitions::GetNodeDefinitionDefinitions()@plt>
    0x26b8a56: mov    rdi,rax
    0x26b8a59: call   1e3d040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::GetCount() const@plt>
    0x26b8a5e: mov    rdi,rbx
    0x26b8a61: mov    esi,eax
    0x26b8a63: mov    rdx,r14
    0x26b8a66: add    rsp,0x8
    0x26b8a6a: pop    rbx
    0x26b8a6b: pop    r14
    0x26b8a6d: jmp    1f20aa0 <Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&), Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::AI::BehaviorTree::ACTION_STATE (* const&)(GameCore::AI::BehaviorTree::NodeData&, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&))@plt>
    */
    xp2::unimplemented(0x26b8a40);
}

// XP2 pending 0x206c860
IndexList<xp2::Type<"GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void">>::IndexList(const GameCore::AI::DiplomaticPreference & init) {
    /* XP2 assembly
    0x206c860: push   r14
    0x206c862: push   rbx
    0x206c863: push   rax
    0x206c864: mov    r14,rsi
    0x206c867: mov    rbx,rdi
    0x206c86a: call   1f231d0 <Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x206c86f: mov    rdi,rbx
    0x206c872: mov    rsi,r14
    0x206c875: call   1f96f30 <GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void>::Reset(GameCore::AI::DiplomaticPreference const&)@plt>
    0x206c87a: add    rsp,0x8
    0x206c87e: pop    rbx
    0x206c87f: pop    r14
    0x206c881: ret
    0x206c882: mov    r14,rax
    0x206c885: mov    rdi,rbx
    0x206c888: call   1e6dfa0 <Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x206c88d: mov    rdi,r14
    0x206c890: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x206c860);
}

// XP2 pending 0x206cd90
IndexList<xp2::Type<"GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x206cd90: jmp    1e6dfa0 <Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x206cd90);
}

// XP2 pending 0x206d3d0
void IndexList<xp2::Type<"GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void">>::Initialize(const GameCore::AI::DiplomaticPreference & init) {
    /* XP2 assembly
    0x206d3d0: jmp    1f96f30 <GameCore::IndexList<GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void>::Reset(GameCore::AI::DiplomaticPreference const&)@plt>
    */
    xp2::unimplemented(0x206d3d0);
}

// XP2 pending 0x206e5e0
xp2::Type<"Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void">>::edit() {
    /* XP2 assembly
    0x206e5e0: mov    rax,rdi
    0x206e5e3: ret
    */
    xp2::unimplemented(0x206e5e0);
}

// XP2 pending 0x207f300
void IndexList<xp2::Type<"GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void">>::Reset(const GameCore::AI::DiplomaticPreference & value) {
    /* XP2 assembly
    0x207f300: push   r14
    0x207f302: push   rbx
    0x207f303: push   rax
    0x207f304: mov    r14,rsi
    0x207f307: mov    rbx,rdi
    0x207f30a: mov    eax,DWORD PTR [r14]
    0x207f30d: mov    DWORD PTR [rbx+0x18],eax
    0x207f310: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x207f315: mov    rdi,rax
    0x207f318: call   1fae350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::GetCount() const@plt>
    0x207f31d: mov    rdi,rbx
    0x207f320: mov    esi,eax
    0x207f322: mov    rdx,r14
    0x207f325: add    rsp,0x8
    0x207f329: pop    rbx
    0x207f32a: pop    r14
    0x207f32c: jmp    1eed620 <Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::AI::DiplomaticPreference const&)@plt>
    */
    xp2::unimplemented(0x207f300);
}

// XP2 pending 0x208f0d0
const GameCore::AI::DiplomaticPreference & IndexList<xp2::Type<"GameCore::AI::DiplomaticPreference, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>, &GameCore::Definitions::GetAllianceDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x208f0d0: push   rbp
    0x208f0d1: push   rbx
    0x208f0d2: push   rax
    0x208f0d3: mov    ebp,esi
    0x208f0d5: mov    rbx,rdi
    0x208f0d8: test   ebp,ebp
    0x208f0da: js     208f0f9
    0x208f0dc: mov    rdi,rbx
    0x208f0df: call   1f217f0 <Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x208f0e4: cmp    eax,ebp
    0x208f0e6: jle    208f0f9
    0x208f0e8: movsxd rsi,ebp
    0x208f0eb: mov    rdi,rbx
    0x208f0ee: add    rsp,0x8
    0x208f0f2: pop    rbx
    0x208f0f3: pop    rbp
    0x208f0f4: jmp    1f3da20 <Types::Vector<GameCore::AI::DiplomaticPreference, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x208f0f9: add    rbx,0x18
    0x208f0fd: mov    rax,rbx
    0x208f100: add    rsp,0x8
    0x208f104: pop    rbx
    0x208f105: pop    rbp
    0x208f106: ret
    */
    xp2::unimplemented(0x208f0d0);
}

// XP2 pending 0x2118fa0
xp2::Type<"Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2118fa0: mov    rax,rdi
    0x2118fa3: ret
    */
    xp2::unimplemented(0x2118fa0);
}

// XP2 pending 0x21192b0
const GameCore::AI::GovernorAnalysis & IndexList<xp2::Type<"GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x21192b0: push   rbp
    0x21192b1: push   rbx
    0x21192b2: push   rax
    0x21192b3: mov    ebp,esi
    0x21192b5: mov    rbx,rdi
    0x21192b8: test   ebp,ebp
    0x21192ba: js     21192d9
    0x21192bc: mov    rdi,rbx
    0x21192bf: call   1f0b990 <Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21192c4: cmp    eax,ebp
    0x21192c6: jle    21192d9
    0x21192c8: movsxd rsi,ebp
    0x21192cb: mov    rdi,rbx
    0x21192ce: add    rsp,0x8
    0x21192d2: pop    rbx
    0x21192d3: pop    rbp
    0x21192d4: jmp    1e2b090 <Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21192d9: add    rbx,0x18
    0x21192dd: mov    rax,rbx
    0x21192e0: add    rsp,0x8
    0x21192e4: pop    rbx
    0x21192e5: pop    rbp
    0x21192e6: ret
    */
    xp2::unimplemented(0x21192b0);
}

// XP2 pending 0x2119490
void IndexList<xp2::Type<"GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2119490: jmp    1f22a60 <std::__1::enable_if<((!std::is_arithmetic<GameCore::AI::GovernorAnalysis>::value)&&(!std::is_same<GameCore::AI::GovernorAnalysis, FixedPointT<8u> >::value))&&std::is_class<GameCore::AI::GovernorAnalysis>::value, void>::type GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>::DoReset<GameCore::AI::GovernorAnalysis>()@plt>
    */
    xp2::unimplemented(0x2119490);
}

// XP2 pending 0x21194a0
GameCore::AI::GovernorAnalysis & IndexList<xp2::Type<"GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x21194a0: push   rbp
    0x21194a1: push   rbx
    0x21194a2: push   rax
    0x21194a3: mov    ebp,esi
    0x21194a5: mov    rbx,rdi
    0x21194a8: test   ebp,ebp
    0x21194aa: js     21194c9
    0x21194ac: mov    rdi,rbx
    0x21194af: call   1f0b990 <Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21194b4: cmp    eax,ebp
    0x21194b6: jle    21194c9
    0x21194b8: movsxd rsi,ebp
    0x21194bb: mov    rdi,rbx
    0x21194be: add    rsp,0x8
    0x21194c2: pop    rbx
    0x21194c3: pop    rbp
    0x21194c4: jmp    1ebaa80 <Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21194c9: add    rbx,0x18
    0x21194cd: mov    rax,rbx
    0x21194d0: add    rsp,0x8
    0x21194d4: pop    rbx
    0x21194d5: pop    rbp
    0x21194d6: ret
    */
    xp2::unimplemented(0x21194a0);
}

// XP2 pending 0x211b680
IndexList<xp2::Type<"GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x211b680: push   r14
    0x211b682: push   rbx
    0x211b683: push   rax
    0x211b684: mov    rbx,rdi
    0x211b687: call   1f85590 <Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x211b68c: lea    rdi,[rbx+0x18]
    0x211b690: call   1e44c70 <GameCore::AI::GovernorAnalysis::GovernorAnalysis()@plt>
    0x211b695: add    rsp,0x8
    0x211b699: pop    rbx
    0x211b69a: pop    r14
    0x211b69c: ret
    0x211b69d: mov    r14,rax
    0x211b6a0: mov    rdi,rbx
    0x211b6a3: call   1e55230 <Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211b6a8: mov    rdi,r14
    0x211b6ab: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x211b680);
}

// XP2 pending 0x211c3c0
IndexList<xp2::Type<"GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x211c3c0: push   rbx
    0x211c3c1: mov    rbx,rdi
    0x211c3c4: lea    rdi,[rbx+0x18]
    0x211c3c8: call   1f7b240 <GameCore::AI::GovernorAnalysis::~GovernorAnalysis()@plt>
    0x211c3cd: mov    rdi,rbx
    0x211c3d0: pop    rbx
    0x211c3d1: jmp    1e55230 <Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x211c3c0);
}

// XP2 pending 0x211c4b0
const xp2::Type<"Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void">>::get() const {
    /* XP2 assembly
    0x211c4b0: mov    rax,rdi
    0x211c4b3: ret
    */
    xp2::unimplemented(0x211c4b0);
}

// XP2 pending 0x211c630
IndexList<xp2::Type<"GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void">> & IndexList<xp2::Type<"GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void">>::operator=(IndexList<xp2::Type<"GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void">> &&) {
    /* XP2 assembly
    0x211c630: push   r14
    0x211c632: push   rbx
    0x211c633: push   rax
    0x211c634: mov    rbx,rsi
    0x211c637: mov    r14,rdi
    0x211c63a: call   1f153b0 <Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x211c63f: lea    rdi,[r14+0x18]
    0x211c643: add    rbx,0x18
    0x211c647: mov    rsi,rbx
    0x211c64a: call   1f8f590 <GameCore::AI::GovernorAnalysis::operator=(GameCore::AI::GovernorAnalysis&&)@plt>
    0x211c64f: mov    rax,r14
    0x211c652: add    rsp,0x8
    0x211c656: pop    rbx
    0x211c657: pop    r14
    0x211c659: ret
    */
    xp2::unimplemented(0x211c630);
}

// XP2 pending 0x211dd80
xp2::Type<"std::__1::enable_if_t<!std::is_arithmetic<GovernorAnalysis>::value && !std::is_same<GovernorAnalysis, FixedPoint>::value && std::is_class<GovernorAnalysis>::value, void>"> IndexList<xp2::Type<"GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void">>::DoReset(xp2::Specialization<"GameCore::AI::GovernorAnalysis">) {
    /* XP2 assembly
    0x211dd80: push   rbp
    0x211dd81: push   r14
    0x211dd83: push   rbx
    0x211dd84: sub    rsp,0x40
    0x211dd88: mov    rbx,rdi
    0x211dd8b: mov    r14,rsp
    0x211dd8e: mov    rdi,r14
    0x211dd91: call   1e44c70 <GameCore::AI::GovernorAnalysis::GovernorAnalysis()@plt>
    0x211dd96: lea    rdi,[rbx+0x18]
    0x211dd9a: mov    rsi,r14
    0x211dd9d: call   1f8f590 <GameCore::AI::GovernorAnalysis::operator=(GameCore::AI::GovernorAnalysis&&)@plt>
    0x211dda2: mov    rdi,rsp
    0x211dda5: call   1f7b240 <GameCore::AI::GovernorAnalysis::~GovernorAnalysis()@plt>
    0x211ddaa: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x211ddaf: mov    rdi,rax
    0x211ddb2: call   1e7a190 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::GetCount() const@plt>
    0x211ddb7: mov    ebp,eax
    0x211ddb9: mov    r14,rsp
    0x211ddbc: mov    rdi,r14
    0x211ddbf: call   1e44c70 <GameCore::AI::GovernorAnalysis::GovernorAnalysis()@plt>
    0x211ddc4: mov    rdi,rbx
    0x211ddc7: mov    esi,ebp
    0x211ddc9: mov    rdx,r14
    0x211ddcc: call   1faa830 <Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::AI::GovernorAnalysis const&)@plt>
    0x211ddd1: mov    rdi,rsp
    0x211ddd4: call   1f7b240 <GameCore::AI::GovernorAnalysis::~GovernorAnalysis()@plt>
    0x211ddd9: add    rsp,0x40
    0x211dddd: pop    rbx
    0x211ddde: pop    r14
    0x211dde0: pop    rbp
    0x211dde1: ret
    0x211dde2: jmp    211dde4
    0x211dde4: mov    rbx,rax
    0x211dde7: mov    rdi,rsp
    0x211ddea: call   1f7b240 <GameCore::AI::GovernorAnalysis::~GovernorAnalysis()@plt>
    0x211ddef: mov    rdi,rbx
    0x211ddf2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x211dd80);
}

// XP2 pending 0x2118e00
void IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2118e00: jmp    1ed2660 <std::__1::enable_if<((!std::is_arithmetic<GameCore::AI::GovernorPromotionAnalysis>::value)&&(!std::is_same<GameCore::AI::GovernorPromotionAnalysis, FixedPointT<8u> >::value))&&std::is_class<GameCore::AI::GovernorPromotionAnalysis>::value, void>::type GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>::DoReset<GameCore::AI::GovernorPromotionAnalysis>()@plt>
    */
    xp2::unimplemented(0x2118e00);
}

// XP2 pending 0x2118fe0
xp2::Type<"Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2118fe0: mov    rax,rdi
    0x2118fe3: ret
    */
    xp2::unimplemented(0x2118fe0);
}

// XP2 pending 0x2119320
const GameCore::AI::GovernorPromotionAnalysis & IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x2119320: push   rbp
    0x2119321: push   rbx
    0x2119322: push   rax
    0x2119323: mov    ebp,esi
    0x2119325: mov    rbx,rdi
    0x2119328: test   ebp,ebp
    0x211932a: js     2119349
    0x211932c: mov    rdi,rbx
    0x211932f: call   1f95680 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2119334: cmp    eax,ebp
    0x2119336: jle    2119349
    0x2119338: movsxd rsi,ebp
    0x211933b: mov    rdi,rbx
    0x211933e: add    rsp,0x8
    0x2119342: pop    rbx
    0x2119343: pop    rbp
    0x2119344: jmp    1edbf40 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2119349: add    rbx,0x18
    0x211934d: mov    rax,rbx
    0x2119350: add    rsp,0x8
    0x2119354: pop    rbx
    0x2119355: pop    rbp
    0x2119356: ret
    */
    xp2::unimplemented(0x2119320);
}

// XP2 pending 0x2119390
xp2::Type<"Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >::const_iterator"> IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">>::begin() const {
    /* XP2 assembly
    0x2119390: jmp    1f2c760 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x2119390);
}

// XP2 pending 0x21193a0
xp2::Type<"Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >::const_iterator"> IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">>::end() const {
    /* XP2 assembly
    0x21193a0: jmp    1eec760 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    xp2::unimplemented(0x21193a0);
}

// XP2 pending 0x21194e0
GameCore::AI::GovernorPromotionAnalysis & IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x21194e0: push   rbp
    0x21194e1: push   rbx
    0x21194e2: push   rax
    0x21194e3: mov    ebp,esi
    0x21194e5: mov    rbx,rdi
    0x21194e8: test   ebp,ebp
    0x21194ea: js     2119509
    0x21194ec: mov    rdi,rbx
    0x21194ef: call   1f95680 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21194f4: cmp    eax,ebp
    0x21194f6: jle    2119509
    0x21194f8: movsxd rsi,ebp
    0x21194fb: mov    rdi,rbx
    0x21194fe: add    rsp,0x8
    0x2119502: pop    rbx
    0x2119503: pop    rbp
    0x2119504: jmp    1f8bea0 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2119509: add    rbx,0x18
    0x211950d: mov    rax,rbx
    0x2119510: add    rsp,0x8
    0x2119514: pop    rbx
    0x2119515: pop    rbp
    0x2119516: ret
    */
    xp2::unimplemented(0x21194e0);
}

// XP2 pending 0x211a000
xp2::Type<"std::__1::enable_if_t<!std::is_arithmetic<GovernorPromotionAnalysis>::value && !std::is_same<GovernorPromotionAnalysis, FixedPoint>::value && std::is_class<GovernorPromotionAnalysis>::value, void>"> IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">>::DoReset(xp2::Specialization<"GameCore::AI::GovernorPromotionAnalysis">) {
    /* XP2 assembly
    0x211a000: push   rbp
    0x211a001: push   r14
    0x211a003: push   rbx
    0x211a004: sub    rsp,0x40
    0x211a008: mov    rbx,rdi
    0x211a00b: lea    r14,[rsp+0x8]
    0x211a010: mov    rdi,r14
    0x211a013: call   1f08f90 <GameCore::AI::GovernorPromotionAnalysis::GovernorPromotionAnalysis()@plt>
    0x211a018: lea    rdi,[rbx+0x18]
    0x211a01c: mov    rsi,r14
    0x211a01f: call   1e34030 <GameCore::AI::GovernorPromotionAnalysis::operator=(GameCore::AI::GovernorPromotionAnalysis&&)@plt>
    0x211a024: lea    rdi,[rsp+0x8]
    0x211a029: call   1ef4690 <GameCore::AI::GovernorPromotionAnalysis::~GovernorPromotionAnalysis()@plt>
    0x211a02e: call   1e47910 <GameCore::Definitions::GetGovernorPromotionDefinitions()@plt>
    0x211a033: mov    rdi,rax
    0x211a036: call   1fb5180 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::GetCount() const@plt>
    0x211a03b: mov    ebp,eax
    0x211a03d: lea    r14,[rsp+0x8]
    0x211a042: mov    rdi,r14
    0x211a045: call   1f08f90 <GameCore::AI::GovernorPromotionAnalysis::GovernorPromotionAnalysis()@plt>
    0x211a04a: mov    rdi,rbx
    0x211a04d: mov    esi,ebp
    0x211a04f: mov    rdx,r14
    0x211a052: call   1f36f20 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::AI::GovernorPromotionAnalysis const&)@plt>
    0x211a057: lea    rdi,[rsp+0x8]
    0x211a05c: call   1ef4690 <GameCore::AI::GovernorPromotionAnalysis::~GovernorPromotionAnalysis()@plt>
    0x211a061: add    rsp,0x40
    0x211a065: pop    rbx
    0x211a066: pop    r14
    0x211a068: pop    rbp
    0x211a069: ret
    0x211a06a: jmp    211a06c
    0x211a06c: mov    rbx,rax
    0x211a06f: lea    rdi,[rsp+0x8]
    0x211a074: call   1ef4690 <GameCore::AI::GovernorPromotionAnalysis::~GovernorPromotionAnalysis()@plt>
    0x211a079: mov    rdi,rbx
    0x211a07c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x211a000);
}

// XP2 pending 0x211a840
IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">> & IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">>::operator=(const IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">> &) {
    /* XP2 assembly
    0x211a840: push   r14
    0x211a842: push   rbx
    0x211a843: push   rax
    0x211a844: mov    rbx,rsi
    0x211a847: mov    r14,rdi
    0x211a84a: call   1f2bed0 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211a84f: lea    rdi,[r14+0x18]
    0x211a853: add    rbx,0x18
    0x211a857: mov    rsi,rbx
    0x211a85a: call   1e57f00 <GameCore::AI::GovernorPromotionAnalysis::operator=(GameCore::AI::GovernorPromotionAnalysis const&)@plt>
    0x211a85f: mov    rax,r14
    0x211a862: add    rsp,0x8
    0x211a866: pop    rbx
    0x211a867: pop    r14
    0x211a869: ret
    */
    xp2::unimplemented(0x211a840);
}

// XP2 pending 0x211ca10
IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x211ca10: push   r14
    0x211ca12: push   rbx
    0x211ca13: push   rax
    0x211ca14: mov    rbx,rdi
    0x211ca17: call   1f3c4d0 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x211ca1c: lea    rdi,[rbx+0x18]
    0x211ca20: call   1f08f90 <GameCore::AI::GovernorPromotionAnalysis::GovernorPromotionAnalysis()@plt>
    0x211ca25: add    rsp,0x8
    0x211ca29: pop    rbx
    0x211ca2a: pop    r14
    0x211ca2c: ret
    0x211ca2d: mov    r14,rax
    0x211ca30: mov    rdi,rbx
    0x211ca33: call   1e3c490 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211ca38: mov    rdi,r14
    0x211ca3b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x211ca10);
}

// XP2 pending 0x211d650
IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x211d650: push   rbx
    0x211d651: mov    rbx,rdi
    0x211d654: lea    rdi,[rbx+0x18]
    0x211d658: call   1ef4690 <GameCore::AI::GovernorPromotionAnalysis::~GovernorPromotionAnalysis()@plt>
    0x211d65d: mov    rdi,rbx
    0x211d660: pop    rbx
    0x211d661: jmp    1e3c490 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x211d650);
}

// XP2 pending 0x211d740
const xp2::Type<"Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">>::get() const {
    /* XP2 assembly
    0x211d740: mov    rax,rdi
    0x211d743: ret
    */
    xp2::unimplemented(0x211d740);
}

// XP2 pending 0x211d8b0
IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">> & IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">>::operator=(IndexList<xp2::Type<"GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void">> &&) {
    /* XP2 assembly
    0x211d8b0: push   r14
    0x211d8b2: push   rbx
    0x211d8b3: push   rax
    0x211d8b4: mov    rbx,rsi
    0x211d8b7: mov    r14,rdi
    0x211d8ba: call   1e2e160 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x211d8bf: lea    rdi,[r14+0x18]
    0x211d8c3: add    rbx,0x18
    0x211d8c7: mov    rsi,rbx
    0x211d8ca: call   1e34030 <GameCore::AI::GovernorPromotionAnalysis::operator=(GameCore::AI::GovernorPromotionAnalysis&&)@plt>
    0x211d8cf: mov    rax,r14
    0x211d8d2: add    rsp,0x8
    0x211d8d6: pop    rbx
    0x211d8d7: pop    r14
    0x211d8d9: ret
    */
    xp2::unimplemented(0x211d8b0);
}

// XP2 pending 0x2c4efe0
void IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2c4efe0: jmp    1f0b630 <std::__1::enable_if<((!std::is_arithmetic<GameCore::Congress::Resolution>::value)&&(!std::is_same<GameCore::Congress::Resolution, FixedPointT<8u> >::value))&&std::is_class<GameCore::Congress::Resolution>::value, void>::type GameCore::IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void>::DoReset<GameCore::Congress::Resolution>()@plt>
    */
    xp2::unimplemented(0x2c4efe0);
}

// XP2 pending 0x2c4f180
GameCore::Congress::Resolution & IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x2c4f180: push   rbp
    0x2c4f181: push   rbx
    0x2c4f182: push   rax
    0x2c4f183: mov    ebp,esi
    0x2c4f185: mov    rbx,rdi
    0x2c4f188: test   ebp,ebp
    0x2c4f18a: js     2c4f1a9
    0x2c4f18c: mov    rdi,rbx
    0x2c4f18f: call   1e1bc30 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c4f194: cmp    eax,ebp
    0x2c4f196: jle    2c4f1a9
    0x2c4f198: movsxd rsi,ebp
    0x2c4f19b: mov    rdi,rbx
    0x2c4f19e: add    rsp,0x8
    0x2c4f1a2: pop    rbx
    0x2c4f1a3: pop    rbp
    0x2c4f1a4: jmp    1e2bec0 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2c4f1a9: add    rbx,0x18
    0x2c4f1ad: mov    rax,rbx
    0x2c4f1b0: add    rsp,0x8
    0x2c4f1b4: pop    rbx
    0x2c4f1b5: pop    rbp
    0x2c4f1b6: ret
    */
    xp2::unimplemented(0x2c4f180);
}

// XP2 pending 0x2c4fe20
bool IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">>::IsValidIndex(unsigned int uiIndex) const {
    /* XP2 assembly
    0x2c4fe20: push   rbx
    0x2c4fe21: mov    ebx,esi
    0x2c4fe23: call   1eb5f20 <GameCore::IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void>::get() const@plt>
    0x2c4fe28: mov    rdi,rax
    0x2c4fe2b: call   1e1bc30 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c4fe30: cmp    eax,ebx
    0x2c4fe32: seta   al
    0x2c4fe35: pop    rbx
    0x2c4fe36: ret
    */
    xp2::unimplemented(0x2c4fe20);
}

// XP2 pending 0x2c4fe40
const GameCore::Congress::Resolution & IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x2c4fe40: push   rbp
    0x2c4fe41: push   rbx
    0x2c4fe42: push   rax
    0x2c4fe43: mov    ebp,esi
    0x2c4fe45: mov    rbx,rdi
    0x2c4fe48: test   ebp,ebp
    0x2c4fe4a: js     2c4fe69
    0x2c4fe4c: mov    rdi,rbx
    0x2c4fe4f: call   1e1bc30 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c4fe54: cmp    eax,ebp
    0x2c4fe56: jle    2c4fe69
    0x2c4fe58: movsxd rsi,ebp
    0x2c4fe5b: mov    rdi,rbx
    0x2c4fe5e: add    rsp,0x8
    0x2c4fe62: pop    rbx
    0x2c4fe63: pop    rbp
    0x2c4fe64: jmp    1e21a70 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2c4fe69: add    rbx,0x18
    0x2c4fe6d: mov    rax,rbx
    0x2c4fe70: add    rsp,0x8
    0x2c4fe74: pop    rbx
    0x2c4fe75: pop    rbp
    0x2c4fe76: ret
    */
    xp2::unimplemented(0x2c4fe40);
}

// XP2 pending 0x2c50170
const xp2::Type<"Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">>::get() const {
    /* XP2 assembly
    0x2c50170: mov    rax,rdi
    0x2c50173: ret
    */
    xp2::unimplemented(0x2c50170);
}

// XP2 pending 0x2c50e40
IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">> & IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">>::operator=(const IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">> &) {
    /* XP2 assembly
    0x2c50e40: push   r14
    0x2c50e42: push   rbx
    0x2c50e43: push   rax
    0x2c50e44: mov    rbx,rsi
    0x2c50e47: mov    r14,rdi
    0x2c50e4a: call   1ed2770 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c50e4f: lea    rdi,[r14+0x18]
    0x2c50e53: add    rbx,0x18
    0x2c50e57: mov    rsi,rbx
    0x2c50e5a: call   1f48510 <GameCore::Congress::Resolution::operator=(GameCore::Congress::Resolution const&)@plt>
    0x2c50e5f: mov    rax,r14
    0x2c50e62: add    rsp,0x8
    0x2c50e66: pop    rbx
    0x2c50e67: pop    r14
    0x2c50e69: ret
    */
    xp2::unimplemented(0x2c50e40);
}

// XP2 pending 0x2c51010
xp2::Type<"Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2c51010: mov    rax,rdi
    0x2c51013: ret
    */
    xp2::unimplemented(0x2c51010);
}

// XP2 pending 0x2c53750
IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x2c53750: push   r14
    0x2c53752: push   rbx
    0x2c53753: push   rax
    0x2c53754: mov    rbx,rdi
    0x2c53757: call   1ed6f10 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2c5375c: lea    rdi,[rbx+0x18]
    0x2c53760: call   1fa2820 <GameCore::Congress::Resolution::Resolution()@plt>
    0x2c53765: add    rsp,0x8
    0x2c53769: pop    rbx
    0x2c5376a: pop    r14
    0x2c5376c: ret
    0x2c5376d: mov    r14,rax
    0x2c53770: mov    rdi,rbx
    0x2c53773: call   1f05c20 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2c53778: mov    rdi,r14
    0x2c5377b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c53750);
}

// XP2 pending 0x2c54220
IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x2c54220: push   rbx
    0x2c54221: mov    rbx,rdi
    0x2c54224: lea    rdi,[rbx+0x18]
    0x2c54228: call   1f72120 <GameCore::Congress::Resolution::~Resolution()@plt>
    0x2c5422d: mov    rdi,rbx
    0x2c54230: pop    rbx
    0x2c54231: jmp    1f05c20 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2c54220);
}

// XP2 pending 0x2c54270
IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">> & IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">>::operator=(IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">> &&) {
    /* XP2 assembly
    0x2c54270: push   r14
    0x2c54272: push   rbx
    0x2c54273: push   rax
    0x2c54274: mov    rbx,rsi
    0x2c54277: mov    r14,rdi
    0x2c5427a: call   1f18af0 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2c5427f: lea    rdi,[r14+0x18]
    0x2c54283: add    rbx,0x18
    0x2c54287: mov    rsi,rbx
    0x2c5428a: call   1f4b940 <GameCore::Congress::Resolution::operator=(GameCore::Congress::Resolution&&)@plt>
    0x2c5428f: mov    rax,r14
    0x2c54292: add    rsp,0x8
    0x2c54296: pop    rbx
    0x2c54297: pop    r14
    0x2c54299: ret
    */
    xp2::unimplemented(0x2c54270);
}

// XP2 pending 0x2c543c0
xp2::Type<"std::__1::enable_if_t<!std::is_arithmetic<Resolution>::value && !std::is_same<Resolution, FixedPoint>::value && std::is_class<Resolution>::value, void>"> IndexList<xp2::Type<"GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void">>::DoReset(xp2::Specialization<"GameCore::Congress::Resolution">) {
    /* XP2 assembly
    0x2c543c0: push   r15
    0x2c543c2: push   r14
    0x2c543c4: push   rbx
    0x2c543c5: sub    rsp,0x220
    0x2c543cc: mov    r14,rdi
    0x2c543cf: lea    rbx,[rsp+0x8]
    0x2c543d4: mov    rdi,rbx
    0x2c543d7: call   1fa2820 <GameCore::Congress::Resolution::Resolution()@plt>
    0x2c543dc: lea    rdi,[r14+0x18]
    0x2c543e0: mov    rsi,rbx
    0x2c543e3: call   1f4b940 <GameCore::Congress::Resolution::operator=(GameCore::Congress::Resolution&&)@plt>
    0x2c543e8: mov    rdi,rbx
    0x2c543eb: call   1f72120 <GameCore::Congress::Resolution::~Resolution()@plt>
    0x2c543f0: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x2c543f5: mov    rdi,rax
    0x2c543f8: call   1f9d5a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::GetCount() const@plt>
    0x2c543fd: mov    ebx,eax
    0x2c543ff: lea    r15,[rsp+0x8]
    0x2c54404: mov    rdi,r15
    0x2c54407: call   1fa2820 <GameCore::Congress::Resolution::Resolution()@plt>
    0x2c5440c: mov    rdi,r14
    0x2c5440f: mov    esi,ebx
    0x2c54411: mov    rdx,r15
    0x2c54414: call   1e16730 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::Congress::Resolution const&)@plt>
    0x2c54419: lea    rdi,[rsp+0x8]
    0x2c5441e: call   1f72120 <GameCore::Congress::Resolution::~Resolution()@plt>
    0x2c54423: add    rsp,0x220
    0x2c5442a: pop    rbx
    0x2c5442b: pop    r14
    0x2c5442d: pop    r15
    0x2c5442f: ret
    0x2c54430: mov    rbx,rax
    0x2c54433: lea    rdi,[rsp+0x8]
    0x2c54438: call   1f72120 <GameCore::Congress::Resolution::~Resolution()@plt>
    0x2c5443d: mov    rdi,rbx
    0x2c54440: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c543c0);
}

// XP2 pending 0x243b0a0
GameCore::ImprovementTypes & IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x243b0a0: push   rbp
    0x243b0a1: push   rbx
    0x243b0a2: push   rax
    0x243b0a3: mov    ebp,esi
    0x243b0a5: mov    rbx,rdi
    0x243b0a8: test   ebp,ebp
    0x243b0aa: js     243b0c9
    0x243b0ac: mov    rdi,rbx
    0x243b0af: call   1e52c40 <Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x243b0b4: cmp    eax,ebp
    0x243b0b6: jle    243b0c9
    0x243b0b8: movsxd rsi,ebp
    0x243b0bb: mov    rdi,rbx
    0x243b0be: add    rsp,0x8
    0x243b0c2: pop    rbx
    0x243b0c3: pop    rbp
    0x243b0c4: jmp    1ebbb30 <Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x243b0c9: add    rbx,0x18
    0x243b0cd: mov    rax,rbx
    0x243b0d0: add    rsp,0x8
    0x243b0d4: pop    rbx
    0x243b0d5: pop    rbp
    0x243b0d6: ret
    */
    xp2::unimplemented(0x243b0a0);
}

// XP2 pending 0x263e1c0
const GameCore::ImprovementTypes & IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x263e1c0: push   rbp
    0x263e1c1: push   rbx
    0x263e1c2: push   rax
    0x263e1c3: mov    ebp,esi
    0x263e1c5: mov    rbx,rdi
    0x263e1c8: test   ebp,ebp
    0x263e1ca: js     263e1e9
    0x263e1cc: mov    rdi,rbx
    0x263e1cf: call   1e52c40 <Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x263e1d4: cmp    eax,ebp
    0x263e1d6: jle    263e1e9
    0x263e1d8: movsxd rsi,ebp
    0x263e1db: mov    rdi,rbx
    0x263e1de: add    rsp,0x8
    0x263e1e2: pop    rbx
    0x263e1e3: pop    rbp
    0x263e1e4: jmp    1e2f400 <Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x263e1e9: add    rbx,0x18
    0x263e1ed: mov    rax,rbx
    0x263e1f0: add    rsp,0x8
    0x263e1f4: pop    rbx
    0x263e1f5: pop    rbp
    0x263e1f6: ret
    */
    xp2::unimplemented(0x263e1c0);
}

// XP2 pending 0x2b34e20
void IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">>::Initialize(const GameCore::ImprovementTypes & init) {
    /* XP2 assembly
    0x2b34e20: jmp    1e481b0 <GameCore::IndexList<GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void>::Reset(GameCore::ImprovementTypes const&)@plt>
    */
    xp2::unimplemented(0x2b34e20);
}

// XP2 pending 0x2b351a0
void IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">>::Reset(const GameCore::ImprovementTypes & value) {
    /* XP2 assembly
    0x2b351a0: push   r14
    0x2b351a2: push   rbx
    0x2b351a3: push   rax
    0x2b351a4: mov    r14,rsi
    0x2b351a7: mov    rbx,rdi
    0x2b351aa: mov    eax,DWORD PTR [r14]
    0x2b351ad: mov    DWORD PTR [rbx+0x18],eax
    0x2b351b0: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2b351b5: mov    rdi,rax
    0x2b351b8: call   1eb3c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::GetCount() const@plt>
    0x2b351bd: mov    rdi,rbx
    0x2b351c0: mov    esi,eax
    0x2b351c2: mov    rdx,r14
    0x2b351c5: add    rsp,0x8
    0x2b351c9: pop    rbx
    0x2b351ca: pop    r14
    0x2b351cc: jmp    1e6bed0 <Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::ImprovementTypes const&)@plt>
    */
    xp2::unimplemented(0x2b351a0);
}

// XP2 pending 0x2b432b0
IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x2b432b0: jmp    1ee75b0 <Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2b432b0);
}

// XP2 pending 0x2b43da0
void IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2b43da0: lea    rsi,[rdi+0x18]
    0x2b43da4: jmp    1e481b0 <GameCore::IndexList<GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void>::Reset(GameCore::ImprovementTypes const&)@plt>
    */
    xp2::unimplemented(0x2b43da0);
}

// XP2 pending 0x2b43e50
xp2::Type<"Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2b43e50: mov    rax,rdi
    0x2b43e53: ret
    */
    xp2::unimplemented(0x2b43e50);
}

// XP2 pending 0x2b43e70
IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x2b43e70: jmp    1e9b0e0 <Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2b43e70);
}

// XP2 pending 0x2b43f50
const xp2::Type<"Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">>::get() const {
    /* XP2 assembly
    0x2b43f50: mov    rax,rdi
    0x2b43f53: ret
    */
    xp2::unimplemented(0x2b43f50);
}

// XP2 pending 0x2b43fa0
IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">> & IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">>::operator=(IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">> &&) {
    /* XP2 assembly
    0x2b43fa0: push   r14
    0x2b43fa2: push   rbx
    0x2b43fa3: push   rax
    0x2b43fa4: mov    r14,rsi
    0x2b43fa7: mov    rbx,rdi
    0x2b43faa: call   1f27890 <Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2b43faf: mov    eax,DWORD PTR [r14+0x18]
    0x2b43fb3: mov    DWORD PTR [rbx+0x18],eax
    0x2b43fb6: mov    rax,rbx
    0x2b43fb9: add    rsp,0x8
    0x2b43fbd: pop    rbx
    0x2b43fbe: pop    r14
    0x2b43fc0: ret
    */
    xp2::unimplemented(0x2b43fa0);
}

// XP2 pending 0x2b51030
IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">> & IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">>::operator=(const IndexList<xp2::Type<"GameCore::ImprovementTypes, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>, &GameCore::Definitions::GetImprovementDefinitions, void">> &) {
    /* XP2 assembly
    0x2b51030: push   r14
    0x2b51032: push   rbx
    0x2b51033: push   rax
    0x2b51034: mov    r14,rsi
    0x2b51037: mov    rbx,rdi
    0x2b5103a: call   1f144e0 <Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2b5103f: mov    eax,DWORD PTR [r14+0x18]
    0x2b51043: mov    DWORD PTR [rbx+0x18],eax
    0x2b51046: mov    rax,rbx
    0x2b51049: add    rsp,0x8
    0x2b5104d: pop    rbx
    0x2b5104e: pop    r14
    0x2b51050: ret
    */
    xp2::unimplemented(0x2b51030);
}

// XP2 pending 0x2ab4ed0
IndexList<xp2::Type<"Types::StaticArray<bool, 64>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x2ab4ed0: jmp    1e545b0 <Types::Vector<Types::StaticArray<bool, 64ul>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2ab4ed0);
}

// XP2 pending 0x2ab4f30
IndexList<xp2::Type<"Types::StaticArray<bool, 64>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x2ab4f30: jmp    1ed67f0 <Types::Vector<Types::StaticArray<bool, 64ul>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2ab4f30);
}

// XP2 pending 0x2abe560
void IndexList<xp2::Type<"Types::StaticArray<bool, 64>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2abe560: jmp    1e630d0 <std::__1::enable_if<((!std::is_arithmetic<Types::StaticArray<bool, 64ul> >::value)&&(!std::is_same<Types::StaticArray<bool, 64ul>, FixedPointT<8u> >::value))&&std::is_class<Types::StaticArray<bool, 64ul> >::value, void>::type GameCore::IndexList<Types::StaticArray<bool, 64ul>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>::DoReset<Types::StaticArray<bool, 64ul> >()@plt>
    */
    xp2::unimplemented(0x2abe560);
}

// XP2 pending 0x2abe610
xp2::Type<"Types::Vector<Types::StaticArray<bool, 64>, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"Types::StaticArray<bool, 64>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2abe610: mov    rax,rdi
    0x2abe613: ret
    */
    xp2::unimplemented(0x2abe610);
}

// XP2 pending 0x2abe630
xp2::Type<"std::__1::enable_if_t<!std::is_arithmetic<StaticArray<bool, 64> >::value && !std::is_same<StaticArray<bool, 64>, FixedPoint>::value && std::is_class<StaticArray<bool, 64> >::value, void>"> IndexList<xp2::Type<"Types::StaticArray<bool, 64>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">>::DoReset(xp2::Specialization<"Types::StaticArray<bool, 64>">) {
    /* XP2 assembly
    0x2abe630: push   rbx
    0x2abe631: sub    rsp,0x40
    0x2abe635: mov    rbx,rdi
    0x2abe638: xorps  xmm0,xmm0
    0x2abe63b: movups XMMWORD PTR [rbx+0x48],xmm0
    0x2abe63f: movups XMMWORD PTR [rbx+0x38],xmm0
    0x2abe643: movups XMMWORD PTR [rbx+0x28],xmm0
    0x2abe647: movups XMMWORD PTR [rbx+0x18],xmm0
    0x2abe64b: call   1f7a0b0 <GameCore::Definitions::GetDiscussionDefinitions()@plt>
    0x2abe650: mov    rdi,rax
    0x2abe653: call   1ec1630 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::GetCount() const@plt>
    0x2abe658: xorps  xmm0,xmm0
    0x2abe65b: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x2abe660: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2abe665: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2abe66a: movaps XMMWORD PTR [rsp],xmm0
    0x2abe66e: mov    rdx,rsp
    0x2abe671: mov    rdi,rbx
    0x2abe674: mov    esi,eax
    0x2abe676: call   1f4ce80 <Types::Vector<Types::StaticArray<bool, 64ul>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, Types::StaticArray<bool, 64ul> const&)@plt>
    0x2abe67b: add    rsp,0x40
    0x2abe67f: pop    rbx
    0x2abe680: ret
    */
    xp2::unimplemented(0x2abe630);
}

// XP2 pending 0x294d140
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x294d140: jmp    1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x294d140);
}

// XP2 pending 0x294d1a0
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::Reset(const bool & value) {
    /* XP2 assembly
    0x294d1a0: push   r14
    0x294d1a2: push   rbx
    0x294d1a3: push   rax
    0x294d1a4: mov    r14,rsi
    0x294d1a7: mov    rbx,rdi
    0x294d1aa: mov    al,BYTE PTR [r14]
    0x294d1ad: mov    BYTE PTR [rbx+0x18],al
    0x294d1b0: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x294d1b5: mov    rdi,rax
    0x294d1b8: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x294d1bd: mov    rdi,rbx
    0x294d1c0: mov    esi,eax
    0x294d1c2: mov    rdx,r14
    0x294d1c5: add    rsp,0x8
    0x294d1c9: pop    rbx
    0x294d1ca: pop    r14
    0x294d1cc: jmp    1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    */
    xp2::unimplemented(0x294d1a0);
}

// XP2 pending 0x294d210
xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::edit() {
    /* XP2 assembly
    0x294d210: mov    rax,rdi
    0x294d213: ret
    */
    xp2::unimplemented(0x294d210);
}

// XP2 pending 0x294d2e0
const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::get() const {
    /* XP2 assembly
    0x294d2e0: mov    rax,rdi
    0x294d2e3: ret
    */
    xp2::unimplemented(0x294d2e0);
}

// XP2 pending 0x294d3e0
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::operator=(const IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> &) {
    /* XP2 assembly
    0x294d3e0: push   r14
    0x294d3e2: push   rbx
    0x294d3e3: push   rax
    0x294d3e4: mov    r14,rsi
    0x294d3e7: mov    rbx,rdi
    0x294d3ea: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x294d3ef: mov    al,BYTE PTR [r14+0x18]
    0x294d3f3: mov    BYTE PTR [rbx+0x18],al
    0x294d3f6: mov    rax,rbx
    0x294d3f9: add    rsp,0x8
    0x294d3fd: pop    rbx
    0x294d3fe: pop    r14
    0x294d400: ret
    */
    xp2::unimplemented(0x294d3e0);
}

// XP2 pending 0x294d460
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x294d460: jmp    1f4d380 <std::__1::enable_if<std::is_arithmetic<bool>::value||std::is_same<bool, FixedPointT<8u> >::value, void>::type GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void>::DoReset<bool>()@plt>
    */
    xp2::unimplemented(0x294d460);
}

// XP2 pending 0x294d470
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::DoReset(xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x294d470: push   rbx
    0x294d471: sub    rsp,0x10
    0x294d475: mov    rbx,rdi
    0x294d478: mov    BYTE PTR [rbx+0x18],0x0
    0x294d47c: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x294d481: mov    rdi,rax
    0x294d484: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x294d489: mov    BYTE PTR [rsp+0xf],0x0
    0x294d48e: lea    rdx,[rsp+0xf]
    0x294d493: mov    rdi,rbx
    0x294d496: mov    esi,eax
    0x294d498: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x294d49d: add    rsp,0x10
    0x294d4a1: pop    rbx
    0x294d4a2: ret
    */
    xp2::unimplemented(0x294d470);
}

// XP2 pending 0x29507d0
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x29507d0: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x29507d0);
}

// XP2 pending 0x29509f0
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::IndexList(IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> &&) {
    /* XP2 assembly
    0x29509f0: push   r14
    0x29509f2: push   rbx
    0x29509f3: push   rax
    0x29509f4: mov    rbx,rsi
    0x29509f7: mov    r14,rdi
    0x29509fa: call   1fb1700 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x29509ff: mov    al,BYTE PTR [rbx+0x18]
    0x2950a02: mov    BYTE PTR [r14+0x18],al
    0x2950a06: add    rsp,0x8
    0x2950a0a: pop    rbx
    0x2950a0b: pop    r14
    0x2950a0d: ret
    */
    xp2::unimplemented(0x29509f0);
}

// XP2 pending 0x206c300
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::Reset(const bool & value) {
    /* XP2 assembly
    0x206c300: push   r14
    0x206c302: push   rbx
    0x206c303: push   rax
    0x206c304: mov    r14,rsi
    0x206c307: mov    rbx,rdi
    0x206c30a: mov    al,BYTE PTR [r14]
    0x206c30d: mov    BYTE PTR [rbx+0x18],al
    0x206c310: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x206c315: mov    rdi,rax
    0x206c318: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x206c31d: mov    rdi,rbx
    0x206c320: mov    esi,eax
    0x206c322: mov    rdx,r14
    0x206c325: add    rsp,0x8
    0x206c329: pop    rbx
    0x206c32a: pop    r14
    0x206c32c: jmp    1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    */
    xp2::unimplemented(0x206c300);
}

// XP2 pending 0x206e140
const bool & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x206e140: push   rbp
    0x206e141: push   rbx
    0x206e142: push   rax
    0x206e143: mov    ebp,esi
    0x206e145: mov    rbx,rdi
    0x206e148: test   ebp,ebp
    0x206e14a: js     206e169
    0x206e14c: mov    rdi,rbx
    0x206e14f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x206e154: cmp    eax,ebp
    0x206e156: jle    206e169
    0x206e158: movsxd rsi,ebp
    0x206e15b: mov    rdi,rbx
    0x206e15e: add    rsp,0x8
    0x206e162: pop    rbx
    0x206e163: pop    rbp
    0x206e164: jmp    1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x206e169: add    rbx,0x18
    0x206e16d: mov    rax,rbx
    0x206e170: add    rsp,0x8
    0x206e174: pop    rbx
    0x206e175: pop    rbp
    0x206e176: ret
    */
    xp2::unimplemented(0x206e140);
}

// XP2 pending 0x206e180
bool & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x206e180: push   rbp
    0x206e181: push   rbx
    0x206e182: push   rax
    0x206e183: mov    ebp,esi
    0x206e185: mov    rbx,rdi
    0x206e188: test   ebp,ebp
    0x206e18a: js     206e1a9
    0x206e18c: mov    rdi,rbx
    0x206e18f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x206e194: cmp    eax,ebp
    0x206e196: jle    206e1a9
    0x206e198: movsxd rsi,ebp
    0x206e19b: mov    rdi,rbx
    0x206e19e: add    rsp,0x8
    0x206e1a2: pop    rbx
    0x206e1a3: pop    rbp
    0x206e1a4: jmp    1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x206e1a9: add    rbx,0x18
    0x206e1ad: mov    rax,rbx
    0x206e1b0: add    rsp,0x8
    0x206e1b4: pop    rbx
    0x206e1b5: pop    rbp
    0x206e1b6: ret
    */
    xp2::unimplemented(0x206e180);
}

// XP2 pending 0x206ffd0
const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::get() const {
    /* XP2 assembly
    0x206ffd0: mov    rax,rdi
    0x206ffd3: ret
    */
    xp2::unimplemented(0x206ffd0);
}

// XP2 pending 0x2070ea0
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x2070ea0: jmp    1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2070ea0);
}

// XP2 pending 0x2070f30
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::IndexList(IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> &&) {
    /* XP2 assembly
    0x2070f30: push   r14
    0x2070f32: push   rbx
    0x2070f33: push   rax
    0x2070f34: mov    rbx,rsi
    0x2070f37: mov    r14,rdi
    0x2070f3a: call   1fb1700 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2070f3f: mov    al,BYTE PTR [rbx+0x18]
    0x2070f42: mov    BYTE PTR [r14+0x18],al
    0x2070f46: add    rsp,0x8
    0x2070f4a: pop    rbx
    0x2070f4b: pop    r14
    0x2070f4d: ret
    */
    xp2::unimplemented(0x2070f30);
}

// XP2 pending 0x2070fd0
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x2070fd0: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2070fd0);
}

// XP2 pending 0x2070fe0
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::operator=(const IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> &) {
    /* XP2 assembly
    0x2070fe0: push   r14
    0x2070fe2: push   rbx
    0x2070fe3: push   rax
    0x2070fe4: mov    r14,rsi
    0x2070fe7: mov    rbx,rdi
    0x2070fea: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2070fef: mov    al,BYTE PTR [r14+0x18]
    0x2070ff3: mov    BYTE PTR [rbx+0x18],al
    0x2070ff6: mov    rax,rbx
    0x2070ff9: add    rsp,0x8
    0x2070ffd: pop    rbx
    0x2070ffe: pop    r14
    0x2071000: ret
    */
    xp2::unimplemented(0x2070fe0);
}

// XP2 pending 0x2071060
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2071060: jmp    1e95ad0 <std::__1::enable_if<std::is_arithmetic<bool>::value||std::is_same<bool, FixedPointT<8u> >::value, void>::type GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::DoReset<bool>()@plt>
    */
    xp2::unimplemented(0x2071060);
}

// XP2 pending 0x2071110
xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2071110: mov    rax,rdi
    0x2071113: ret
    */
    xp2::unimplemented(0x2071110);
}

// XP2 pending 0x2071130
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::DoReset(xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2071130: push   rbx
    0x2071131: sub    rsp,0x10
    0x2071135: mov    rbx,rdi
    0x2071138: mov    BYTE PTR [rbx+0x18],0x0
    0x207113c: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2071141: mov    rdi,rax
    0x2071144: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2071149: mov    BYTE PTR [rsp+0xf],0x0
    0x207114e: lea    rdx,[rsp+0xf]
    0x2071153: mov    rdi,rbx
    0x2071156: mov    esi,eax
    0x2071158: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x207115d: add    rsp,0x10
    0x2071161: pop    rbx
    0x2071162: ret
    */
    xp2::unimplemented(0x2071130);
}

// XP2 pending 0x2ab6b50
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">>::Reset(const bool & value) {
    /* XP2 assembly
    0x2ab6b50: push   r14
    0x2ab6b52: push   rbx
    0x2ab6b53: push   rax
    0x2ab6b54: mov    r14,rsi
    0x2ab6b57: mov    rbx,rdi
    0x2ab6b5a: mov    al,BYTE PTR [r14]
    0x2ab6b5d: mov    BYTE PTR [rbx+0x18],al
    0x2ab6b60: call   1f7a0b0 <GameCore::Definitions::GetDiscussionDefinitions()@plt>
    0x2ab6b65: mov    rdi,rax
    0x2ab6b68: call   1ec1630 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::GetCount() const@plt>
    0x2ab6b6d: mov    rdi,rbx
    0x2ab6b70: mov    esi,eax
    0x2ab6b72: mov    rdx,r14
    0x2ab6b75: add    rsp,0x8
    0x2ab6b79: pop    rbx
    0x2ab6b7a: pop    r14
    0x2ab6b7c: jmp    1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    */
    xp2::unimplemented(0x2ab6b50);
}

// XP2 pending 0x2abe9b0
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2abe9b0: jmp    1f3cd90 <std::__1::enable_if<std::is_arithmetic<bool>::value||std::is_same<bool, FixedPointT<8u> >::value, void>::type GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void>::DoReset<bool>()@plt>
    */
    xp2::unimplemented(0x2abe9b0);
}

// XP2 pending 0x2abea60
xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2abea60: mov    rax,rdi
    0x2abea63: ret
    */
    xp2::unimplemented(0x2abea60);
}

// XP2 pending 0x2abea70
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">>::DoReset(xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2abea70: push   rbx
    0x2abea71: sub    rsp,0x10
    0x2abea75: mov    rbx,rdi
    0x2abea78: mov    BYTE PTR [rbx+0x18],0x0
    0x2abea7c: call   1f7a0b0 <GameCore::Definitions::GetDiscussionDefinitions()@plt>
    0x2abea81: mov    rdi,rax
    0x2abea84: call   1ec1630 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::GetCount() const@plt>
    0x2abea89: mov    BYTE PTR [rsp+0xf],0x0
    0x2abea8e: lea    rdx,[rsp+0xf]
    0x2abea93: mov    rdi,rbx
    0x2abea96: mov    esi,eax
    0x2abea98: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x2abea9d: add    rsp,0x10
    0x2abeaa1: pop    rbx
    0x2abeaa2: ret
    */
    xp2::unimplemented(0x2abea70);
}

// XP2 pending 0x2ad6090
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x2ad6090: jmp    1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2ad6090);
}

// XP2 pending 0x2ad60a0
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x2ad60a0: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2ad60a0);
}

// XP2 pending 0x2ad6210
const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">>::get() const {
    /* XP2 assembly
    0x2ad6210: mov    rax,rdi
    0x2ad6213: ret
    */
    xp2::unimplemented(0x2ad6210);
}

// XP2 pending 0x2ad63d0
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">>::operator=(IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>, &GameCore::Definitions::GetDiscussionDefinitions, void">> &&) {
    /* XP2 assembly
    0x2ad63d0: push   r14
    0x2ad63d2: push   rbx
    0x2ad63d3: push   rax
    0x2ad63d4: mov    r14,rsi
    0x2ad63d7: mov    rbx,rdi
    0x2ad63da: call   1e14480 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2ad63df: mov    al,BYTE PTR [r14+0x18]
    0x2ad63e3: mov    BYTE PTR [rbx+0x18],al
    0x2ad63e6: mov    rax,rbx
    0x2ad63e9: add    rsp,0x8
    0x2ad63ed: pop    rbx
    0x2ad63ee: pop    r14
    0x2ad63f0: ret
    */
    xp2::unimplemented(0x2ad63d0);
}

// XP2 pending 0x21abf70
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void">>::Reset(const bool & value) {
    /* XP2 assembly
    0x21abf70: push   r14
    0x21abf72: push   rbx
    0x21abf73: push   rax
    0x21abf74: mov    r14,rsi
    0x21abf77: mov    rbx,rdi
    0x21abf7a: mov    al,BYTE PTR [r14]
    0x21abf7d: mov    BYTE PTR [rbx+0x18],al
    0x21abf80: call   1f5b490 <GameCore::Definitions::GetTargetTypeDefinitions()@plt>
    0x21abf85: mov    rdi,rax
    0x21abf88: call   1efeb90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::GetCount() const@plt>
    0x21abf8d: mov    rdi,rbx
    0x21abf90: mov    esi,eax
    0x21abf92: mov    rdx,r14
    0x21abf95: add    rsp,0x8
    0x21abf99: pop    rbx
    0x21abf9a: pop    r14
    0x21abf9c: jmp    1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    */
    xp2::unimplemented(0x21abf70);
}

// XP2 pending 0x21ac130
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x21ac130: jmp    1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x21ac130);
}

// XP2 pending 0x21ac4d0
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x21ac4d0: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x21ac4d0);
}

// XP2 pending 0x21ac950
bool & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x21ac950: push   rbp
    0x21ac951: push   rbx
    0x21ac952: push   rax
    0x21ac953: mov    ebp,esi
    0x21ac955: mov    rbx,rdi
    0x21ac958: test   ebp,ebp
    0x21ac95a: js     21ac979
    0x21ac95c: mov    rdi,rbx
    0x21ac95f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21ac964: cmp    eax,ebp
    0x21ac966: jle    21ac979
    0x21ac968: movsxd rsi,ebp
    0x21ac96b: mov    rdi,rbx
    0x21ac96e: add    rsp,0x8
    0x21ac972: pop    rbx
    0x21ac973: pop    rbp
    0x21ac974: jmp    1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21ac979: add    rbx,0x18
    0x21ac97d: mov    rax,rbx
    0x21ac980: add    rsp,0x8
    0x21ac984: pop    rbx
    0x21ac985: pop    rbp
    0x21ac986: ret
    */
    xp2::unimplemented(0x21ac950);
}

// XP2 pending 0x21ad1f0
const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void">>::get() const {
    /* XP2 assembly
    0x21ad1f0: mov    rax,rdi
    0x21ad1f3: ret
    */
    xp2::unimplemented(0x21ad1f0);
}

// XP2 pending 0x21ad360
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x21ad360: jmp    1f68cf0 <std::__1::enable_if<std::is_arithmetic<bool>::value||std::is_same<bool, FixedPointT<8u> >::value, void>::type GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void>::DoReset<bool>()@plt>
    */
    xp2::unimplemented(0x21ad360);
}

// XP2 pending 0x21ad410
xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void">>::edit() {
    /* XP2 assembly
    0x21ad410: mov    rax,rdi
    0x21ad413: ret
    */
    xp2::unimplemented(0x21ad410);
}

// XP2 pending 0x21ad420
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void">>::DoReset(xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x21ad420: push   rbx
    0x21ad421: sub    rsp,0x10
    0x21ad425: mov    rbx,rdi
    0x21ad428: mov    BYTE PTR [rbx+0x18],0x0
    0x21ad42c: call   1f5b490 <GameCore::Definitions::GetTargetTypeDefinitions()@plt>
    0x21ad431: mov    rdi,rax
    0x21ad434: call   1efeb90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::GetCount() const@plt>
    0x21ad439: mov    BYTE PTR [rsp+0xf],0x0
    0x21ad43e: lea    rdx,[rsp+0xf]
    0x21ad443: mov    rdi,rbx
    0x21ad446: mov    esi,eax
    0x21ad448: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x21ad44d: add    rsp,0x10
    0x21ad451: pop    rbx
    0x21ad452: ret
    */
    xp2::unimplemented(0x21ad420);
}

// XP2 pending 0x210cea0
xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">>::edit() {
    /* XP2 assembly
    0x210cea0: mov    rax,rdi
    0x210cea3: ret
    */
    xp2::unimplemented(0x210cea0);
}

// XP2 pending 0x2189cc0
const bool & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x2189cc0: push   rbp
    0x2189cc1: push   rbx
    0x2189cc2: push   rax
    0x2189cc3: mov    ebp,esi
    0x2189cc5: mov    rbx,rdi
    0x2189cc8: test   ebp,ebp
    0x2189cca: js     2189ce9
    0x2189ccc: mov    rdi,rbx
    0x2189ccf: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2189cd4: cmp    eax,ebp
    0x2189cd6: jle    2189ce9
    0x2189cd8: movsxd rsi,ebp
    0x2189cdb: mov    rdi,rbx
    0x2189cde: add    rsp,0x8
    0x2189ce2: pop    rbx
    0x2189ce3: pop    rbp
    0x2189ce4: jmp    1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2189ce9: add    rbx,0x18
    0x2189ced: mov    rax,rbx
    0x2189cf0: add    rsp,0x8
    0x2189cf4: pop    rbx
    0x2189cf5: pop    rbp
    0x2189cf6: ret
    */
    xp2::unimplemented(0x2189cc0);
}

// XP2 pending 0x218a020
bool & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x218a020: push   rbp
    0x218a021: push   rbx
    0x218a022: push   rax
    0x218a023: mov    ebp,esi
    0x218a025: mov    rbx,rdi
    0x218a028: test   ebp,ebp
    0x218a02a: js     218a049
    0x218a02c: mov    rdi,rbx
    0x218a02f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x218a034: cmp    eax,ebp
    0x218a036: jle    218a049
    0x218a038: movsxd rsi,ebp
    0x218a03b: mov    rdi,rbx
    0x218a03e: add    rsp,0x8
    0x218a042: pop    rbx
    0x218a043: pop    rbp
    0x218a044: jmp    1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x218a049: add    rbx,0x18
    0x218a04d: mov    rax,rbx
    0x218a050: add    rsp,0x8
    0x218a054: pop    rbx
    0x218a055: pop    rbp
    0x218a056: ret
    */
    xp2::unimplemented(0x218a020);
}

// XP2 pending 0x218a110
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">>::Initialize(const bool & init) {
    /* XP2 assembly
    0x218a110: jmp    1f94660 <GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::Reset(bool const&)@plt>
    */
    xp2::unimplemented(0x218a110);
}

// XP2 pending 0x218a300
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x218a300: jmp    1ecb1d0 <std::__1::enable_if<std::is_arithmetic<bool>::value||std::is_same<bool, FixedPointT<8u> >::value, void>::type GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>::DoReset<bool>()@plt>
    */
    xp2::unimplemented(0x218a300);
}

// XP2 pending 0x218f270
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x218f270: jmp    1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x218f270);
}

// XP2 pending 0x218fe00
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x218fe00: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x218fe00);
}

// XP2 pending 0x218fee0
const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">>::get() const {
    /* XP2 assembly
    0x218fee0: mov    rax,rdi
    0x218fee3: ret
    */
    xp2::unimplemented(0x218fee0);
}

// XP2 pending 0x218ff20
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">>::operator=(IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">> &&) {
    /* XP2 assembly
    0x218ff20: push   r14
    0x218ff22: push   rbx
    0x218ff23: push   rax
    0x218ff24: mov    r14,rsi
    0x218ff27: mov    rbx,rdi
    0x218ff2a: call   1e14480 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x218ff2f: mov    al,BYTE PTR [r14+0x18]
    0x218ff33: mov    BYTE PTR [rbx+0x18],al
    0x218ff36: mov    rax,rbx
    0x218ff39: add    rsp,0x8
    0x218ff3d: pop    rbx
    0x218ff3e: pop    r14
    0x218ff40: ret
    */
    xp2::unimplemented(0x218ff20);
}

// XP2 pending 0x2191190
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">>::Reset(const bool & value) {
    /* XP2 assembly
    0x2191190: push   r14
    0x2191192: push   rbx
    0x2191193: push   rax
    0x2191194: mov    r14,rsi
    0x2191197: mov    rbx,rdi
    0x219119a: mov    al,BYTE PTR [r14]
    0x219119d: mov    BYTE PTR [rbx+0x18],al
    0x21911a0: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x21911a5: mov    rdi,rax
    0x21911a8: call   1e84ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::GetCount() const@plt>
    0x21911ad: mov    rdi,rbx
    0x21911b0: mov    esi,eax
    0x21911b2: mov    rdx,r14
    0x21911b5: add    rsp,0x8
    0x21911b9: pop    rbx
    0x21911ba: pop    r14
    0x21911bc: jmp    1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    */
    xp2::unimplemented(0x2191190);
}

// XP2 pending 0x2191a10
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void">>::DoReset(xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2191a10: push   rbx
    0x2191a11: sub    rsp,0x10
    0x2191a15: mov    rbx,rdi
    0x2191a18: mov    BYTE PTR [rbx+0x18],0x0
    0x2191a1c: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2191a21: mov    rdi,rax
    0x2191a24: call   1e84ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::GetCount() const@plt>
    0x2191a29: mov    BYTE PTR [rsp+0xf],0x0
    0x2191a2e: lea    rdx,[rsp+0xf]
    0x2191a33: mov    rdi,rbx
    0x2191a36: mov    esi,eax
    0x2191a38: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x2191a3d: add    rsp,0x10
    0x2191a41: pop    rbx
    0x2191a42: ret
    */
    xp2::unimplemented(0x2191a10);
}

// XP2 pending 0x2a55a40
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, &GameCore::Definitions::GetTurnSegmentDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x2a55a40: jmp    1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2a55a40);
}

// XP2 pending 0x2a55a50
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, &GameCore::Definitions::GetTurnSegmentDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x2a55a50: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2a55a50);
}

// XP2 pending 0x2a55b20
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, &GameCore::Definitions::GetTurnSegmentDefinitions, void">>::Reset(const bool & value) {
    /* XP2 assembly
    0x2a55b20: push   r14
    0x2a55b22: push   rbx
    0x2a55b23: push   rax
    0x2a55b24: mov    r14,rsi
    0x2a55b27: mov    rbx,rdi
    0x2a55b2a: mov    al,BYTE PTR [r14]
    0x2a55b2d: mov    BYTE PTR [rbx+0x18],al
    0x2a55b30: call   1fa1990 <GameCore::Definitions::GetTurnSegmentDefinitions()@plt>
    0x2a55b35: mov    rdi,rax
    0x2a55b38: call   1f3b310 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::GetCount() const@plt>
    0x2a55b3d: mov    rdi,rbx
    0x2a55b40: mov    esi,eax
    0x2a55b42: mov    rdx,r14
    0x2a55b45: add    rsp,0x8
    0x2a55b49: pop    rbx
    0x2a55b4a: pop    r14
    0x2a55b4c: jmp    1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    */
    xp2::unimplemented(0x2a55b20);
}

// XP2 pending 0x2a55c20
const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, &GameCore::Definitions::GetTurnSegmentDefinitions, void">>::get() const {
    /* XP2 assembly
    0x2a55c20: mov    rax,rdi
    0x2a55c23: ret
    */
    xp2::unimplemented(0x2a55c20);
}

// XP2 pending 0x2a55c30
bool & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, &GameCore::Definitions::GetTurnSegmentDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x2a55c30: push   rbp
    0x2a55c31: push   rbx
    0x2a55c32: push   rax
    0x2a55c33: mov    ebp,esi
    0x2a55c35: mov    rbx,rdi
    0x2a55c38: test   ebp,ebp
    0x2a55c3a: js     2a55c59
    0x2a55c3c: mov    rdi,rbx
    0x2a55c3f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a55c44: cmp    eax,ebp
    0x2a55c46: jle    2a55c59
    0x2a55c48: movsxd rsi,ebp
    0x2a55c4b: mov    rdi,rbx
    0x2a55c4e: add    rsp,0x8
    0x2a55c52: pop    rbx
    0x2a55c53: pop    rbp
    0x2a55c54: jmp    1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2a55c59: add    rbx,0x18
    0x2a55c5d: mov    rax,rbx
    0x2a55c60: add    rsp,0x8
    0x2a55c64: pop    rbx
    0x2a55c65: pop    rbp
    0x2a55c66: ret
    */
    xp2::unimplemented(0x2a55c30);
}

// XP2 pending 0x2a55db0
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, &GameCore::Definitions::GetTurnSegmentDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2a55db0: jmp    1e45ce0 <std::__1::enable_if<std::is_arithmetic<bool>::value||std::is_same<bool, FixedPointT<8u> >::value, void>::type GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, &GameCore::Definitions::GetTurnSegmentDefinitions, void>::DoReset<bool>()@plt>
    */
    xp2::unimplemented(0x2a55db0);
}

// XP2 pending 0x2a55e60
xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, &GameCore::Definitions::GetTurnSegmentDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2a55e60: mov    rax,rdi
    0x2a55e63: ret
    */
    xp2::unimplemented(0x2a55e60);
}

// XP2 pending 0x2a55e70
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>, &GameCore::Definitions::GetTurnSegmentDefinitions, void">>::DoReset(xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2a55e70: push   rbx
    0x2a55e71: sub    rsp,0x10
    0x2a55e75: mov    rbx,rdi
    0x2a55e78: mov    BYTE PTR [rbx+0x18],0x0
    0x2a55e7c: call   1fa1990 <GameCore::Definitions::GetTurnSegmentDefinitions()@plt>
    0x2a55e81: mov    rdi,rax
    0x2a55e84: call   1f3b310 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::GetCount() const@plt>
    0x2a55e89: mov    BYTE PTR [rsp+0xf],0x0
    0x2a55e8e: lea    rdx,[rsp+0xf]
    0x2a55e93: mov    rdi,rbx
    0x2a55e96: mov    esi,eax
    0x2a55e98: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x2a55e9d: add    rsp,0x10
    0x2a55ea1: pop    rbx
    0x2a55ea2: ret
    */
    xp2::unimplemented(0x2a55e70);
}

// XP2 pending 0x294d0a0
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x294d0a0: jmp    1f14cd0 <std::__1::enable_if<std::is_arithmetic<bool>::value||std::is_same<bool, FixedPointT<8u> >::value, void>::type GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::DoReset<bool>()@plt>
    */
    xp2::unimplemented(0x294d0a0);
}

// XP2 pending 0x294d130
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x294d130: jmp    1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x294d130);
}

// XP2 pending 0x294d150
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x294d150: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x294d150);
}

// XP2 pending 0x294d160
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::Reset(const bool & value) {
    /* XP2 assembly
    0x294d160: push   r14
    0x294d162: push   rbx
    0x294d163: push   rax
    0x294d164: mov    r14,rsi
    0x294d167: mov    rbx,rdi
    0x294d16a: mov    al,BYTE PTR [r14]
    0x294d16d: mov    BYTE PTR [rbx+0x18],al
    0x294d170: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x294d175: mov    rdi,rax
    0x294d178: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x294d17d: mov    rdi,rbx
    0x294d180: mov    esi,eax
    0x294d182: mov    rdx,r14
    0x294d185: add    rsp,0x8
    0x294d189: pop    rbx
    0x294d18a: pop    r14
    0x294d18c: jmp    1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    */
    xp2::unimplemented(0x294d160);
}

// XP2 pending 0x294d200
xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::edit() {
    /* XP2 assembly
    0x294d200: mov    rax,rdi
    0x294d203: ret
    */
    xp2::unimplemented(0x294d200);
}

// XP2 pending 0x294d300
const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::get() const {
    /* XP2 assembly
    0x294d300: mov    rax,rdi
    0x294d303: ret
    */
    xp2::unimplemented(0x294d300);
}

// XP2 pending 0x294d3a0
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::DoReset(xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x294d3a0: push   rbx
    0x294d3a1: sub    rsp,0x10
    0x294d3a5: mov    rbx,rdi
    0x294d3a8: mov    BYTE PTR [rbx+0x18],0x0
    0x294d3ac: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x294d3b1: mov    rdi,rax
    0x294d3b4: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x294d3b9: mov    BYTE PTR [rsp+0xf],0x0
    0x294d3be: lea    rdx,[rsp+0xf]
    0x294d3c3: mov    rdi,rbx
    0x294d3c6: mov    esi,eax
    0x294d3c8: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x294d3cd: add    rsp,0x10
    0x294d3d1: pop    rbx
    0x294d3d2: ret
    */
    xp2::unimplemented(0x294d3a0);
}

// XP2 pending 0x29509d0
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::IndexList(IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">> &&) {
    /* XP2 assembly
    0x29509d0: push   r14
    0x29509d2: push   rbx
    0x29509d3: push   rax
    0x29509d4: mov    rbx,rsi
    0x29509d7: mov    r14,rdi
    0x29509da: call   1fb1700 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x29509df: mov    al,BYTE PTR [rbx+0x18]
    0x29509e2: mov    BYTE PTR [r14+0x18],al
    0x29509e6: add    rsp,0x8
    0x29509ea: pop    rbx
    0x29509eb: pop    r14
    0x29509ed: ret
    */
    xp2::unimplemented(0x29509d0);
}

// XP2 pending 0x2c2c1c0
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">>::Reset(const bool & value) {
    /* XP2 assembly
    0x2c2c1c0: push   r14
    0x2c2c1c2: push   rbx
    0x2c2c1c3: push   rax
    0x2c2c1c4: mov    r14,rsi
    0x2c2c1c7: mov    rbx,rdi
    0x2c2c1ca: mov    al,BYTE PTR [r14]
    0x2c2c1cd: mov    BYTE PTR [rbx+0x18],al
    0x2c2c1d0: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2c2c1d5: mov    rdi,rax
    0x2c2c1d8: call   1e7fe40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::GetCount() const@plt>
    0x2c2c1dd: mov    rdi,rbx
    0x2c2c1e0: mov    esi,eax
    0x2c2c1e2: mov    rdx,r14
    0x2c2c1e5: add    rsp,0x8
    0x2c2c1e9: pop    rbx
    0x2c2c1ea: pop    r14
    0x2c2c1ec: jmp    1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    */
    xp2::unimplemented(0x2c2c1c0);
}

// XP2 pending 0x2c2c280
bool & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x2c2c280: push   rbp
    0x2c2c281: push   rbx
    0x2c2c282: push   rax
    0x2c2c283: mov    ebp,esi
    0x2c2c285: mov    rbx,rdi
    0x2c2c288: test   ebp,ebp
    0x2c2c28a: js     2c2c2a9
    0x2c2c28c: mov    rdi,rbx
    0x2c2c28f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c2c294: cmp    eax,ebp
    0x2c2c296: jle    2c2c2a9
    0x2c2c298: movsxd rsi,ebp
    0x2c2c29b: mov    rdi,rbx
    0x2c2c29e: add    rsp,0x8
    0x2c2c2a2: pop    rbx
    0x2c2c2a3: pop    rbp
    0x2c2c2a4: jmp    1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2c2c2a9: add    rbx,0x18
    0x2c2c2ad: mov    rax,rbx
    0x2c2c2b0: add    rsp,0x8
    0x2c2c2b4: pop    rbx
    0x2c2c2b5: pop    rbp
    0x2c2c2b6: ret
    */
    xp2::unimplemented(0x2c2c280);
}

// XP2 pending 0x2c2c740
const bool & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x2c2c740: push   rbp
    0x2c2c741: push   rbx
    0x2c2c742: push   rax
    0x2c2c743: mov    ebp,esi
    0x2c2c745: mov    rbx,rdi
    0x2c2c748: test   ebp,ebp
    0x2c2c74a: js     2c2c769
    0x2c2c74c: mov    rdi,rbx
    0x2c2c74f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c2c754: cmp    eax,ebp
    0x2c2c756: jle    2c2c769
    0x2c2c758: movsxd rsi,ebp
    0x2c2c75b: mov    rdi,rbx
    0x2c2c75e: add    rsp,0x8
    0x2c2c762: pop    rbx
    0x2c2c763: pop    rbp
    0x2c2c764: jmp    1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2c2c769: add    rbx,0x18
    0x2c2c76d: mov    rax,rbx
    0x2c2c770: add    rsp,0x8
    0x2c2c774: pop    rbx
    0x2c2c775: pop    rbp
    0x2c2c776: ret
    */
    xp2::unimplemented(0x2c2c740);
}

// XP2 pending 0x2c2d520
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">>::operator=(const IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">> &) {
    /* XP2 assembly
    0x2c2d520: push   r14
    0x2c2d522: push   rbx
    0x2c2d523: push   rax
    0x2c2d524: mov    r14,rsi
    0x2c2d527: mov    rbx,rdi
    0x2c2d52a: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2c2d52f: mov    al,BYTE PTR [r14+0x18]
    0x2c2d533: mov    BYTE PTR [rbx+0x18],al
    0x2c2d536: mov    rax,rbx
    0x2c2d539: add    rsp,0x8
    0x2c2d53d: pop    rbx
    0x2c2d53e: pop    r14
    0x2c2d540: ret
    */
    xp2::unimplemented(0x2c2d520);
}

// XP2 pending 0x2c3f020
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x2c3f020: jmp    1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2c3f020);
}

// XP2 pending 0x2c3fb10
void IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2c3fb10: jmp    1f64a40 <std::__1::enable_if<std::is_arithmetic<bool>::value||std::is_same<bool, FixedPointT<8u> >::value, void>::type GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void>::DoReset<bool>()@plt>
    */
    xp2::unimplemented(0x2c3fb10);
}

// XP2 pending 0x2c3fbc0
xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2c3fbc0: mov    rax,rdi
    0x2c3fbc3: ret
    */
    xp2::unimplemented(0x2c3fbc0);
}

// XP2 pending 0x2c3fbd0
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void>"> IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">>::DoReset(xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2c3fbd0: push   rbx
    0x2c3fbd1: sub    rsp,0x10
    0x2c3fbd5: mov    rbx,rdi
    0x2c3fbd8: mov    BYTE PTR [rbx+0x18],0x0
    0x2c3fbdc: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2c3fbe1: mov    rdi,rax
    0x2c3fbe4: call   1e7fe40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::GetCount() const@plt>
    0x2c3fbe9: mov    BYTE PTR [rsp+0xf],0x0
    0x2c3fbee: lea    rdx,[rsp+0xf]
    0x2c3fbf3: mov    rdi,rbx
    0x2c3fbf6: mov    esi,eax
    0x2c3fbf8: call   1e30190 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, bool const&)@plt>
    0x2c3fbfd: add    rsp,0x10
    0x2c3fc01: pop    rbx
    0x2c3fc02: ret
    */
    xp2::unimplemented(0x2c3fbd0);
}

// XP2 pending 0x2c3fc10
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x2c3fc10: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2c3fc10);
}

// XP2 pending 0x2c3fcf0
const xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">>::get() const {
    /* XP2 assembly
    0x2c3fcf0: mov    rax,rdi
    0x2c3fcf3: ret
    */
    xp2::unimplemented(0x2c3fcf0);
}

// XP2 pending 0x2c3fd30
IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">> & IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">>::operator=(IndexList<xp2::Type<"bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void">> &&) {
    /* XP2 assembly
    0x2c3fd30: push   r14
    0x2c3fd32: push   rbx
    0x2c3fd33: push   rax
    0x2c3fd34: mov    r14,rsi
    0x2c3fd37: mov    rbx,rdi
    0x2c3fd3a: call   1e14480 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2c3fd3f: mov    al,BYTE PTR [r14+0x18]
    0x2c3fd43: mov    BYTE PTR [rbx+0x18],al
    0x2c3fd46: mov    rax,rbx
    0x2c3fd49: add    rsp,0x8
    0x2c3fd4d: pop    rbx
    0x2c3fd4e: pop    r14
    0x2c3fd50: ret
    */
    xp2::unimplemented(0x2c3fd30);
}

// XP2 pending 0x26b7740
IndexList<xp2::Type<"const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x26b7740: jmp    1f4b510 <Types::Vector<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x26b7740);
}

// XP2 pending 0x26b7750
IndexList<xp2::Type<"const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x26b7750: jmp    1e2f290 <Types::Vector<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26b7750);
}

// XP2 pending 0x26b8610
const xp2::Type<"char *(*&)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &)"> IndexList<xp2::Type<"const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x26b8610: push   rbp
    0x26b8611: push   rbx
    0x26b8612: push   rax
    0x26b8613: mov    ebp,esi
    0x26b8615: mov    rbx,rdi
    0x26b8618: test   ebp,ebp
    0x26b861a: js     26b8639
    0x26b861c: mov    rdi,rbx
    0x26b861f: call   1fa2710 <Types::Vector<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b8624: cmp    eax,ebp
    0x26b8626: jle    26b8639
    0x26b8628: movsxd rsi,ebp
    0x26b862b: mov    rdi,rbx
    0x26b862e: add    rsp,0x8
    0x26b8632: pop    rbx
    0x26b8633: pop    rbp
    0x26b8634: jmp    1f2e830 <Types::Vector<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b8639: add    rbx,0x18
    0x26b863d: mov    rax,rbx
    0x26b8640: add    rsp,0x8
    0x26b8644: pop    rbx
    0x26b8645: pop    rbp
    0x26b8646: ret
    */
    xp2::unimplemented(0x26b8610);
}

// XP2 pending 0x26b8b40
void IndexList<xp2::Type<"const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<String::BasicStringAlloc, ASCII> &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::Reset(const xp2::Type<"char *(*const &)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> &)"> value) {
    /* XP2 assembly
    0x26b8b40: push   r14
    0x26b8b42: push   rbx
    0x26b8b43: push   rax
    0x26b8b44: mov    r14,rsi
    0x26b8b47: mov    rbx,rdi
    0x26b8b4a: mov    rax,QWORD PTR [r14]
    0x26b8b4d: mov    QWORD PTR [rbx+0x18],rax
    0x26b8b51: call   1f85070 <GameCore::Definitions::GetNodeDefinitionDefinitions()@plt>
    0x26b8b56: mov    rdi,rax
    0x26b8b59: call   1e3d040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::GetCount() const@plt>
    0x26b8b5e: mov    rdi,rbx
    0x26b8b61: mov    esi,eax
    0x26b8b63: mov    rdx,r14
    0x26b8b66: add    rsp,0x8
    0x26b8b6a: pop    rbx
    0x26b8b6b: pop    r14
    0x26b8b6d: jmp    1f89f60 <Types::Vector<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, char const* (* const&)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&))@plt>
    */
    xp2::unimplemented(0x26b8b40);
}

// XP2 pending 0x29fba60
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, &GameCore::Definitions::GetAgendaDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x29fba60: jmp    1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x29fba60);
}

// XP2 pending 0x29fba70
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, &GameCore::Definitions::GetAgendaDefinitions, void">>::Initialize(const int & init) {
    /* XP2 assembly
    0x29fba70: jmp    1e2d650 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, &GameCore::Definitions::GetAgendaDefinitions, void>::Reset(int const&)@plt>
    */
    xp2::unimplemented(0x29fba70);
}

// XP2 pending 0x29fba80
int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, &GameCore::Definitions::GetAgendaDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x29fba80: push   rbp
    0x29fba81: push   rbx
    0x29fba82: push   rax
    0x29fba83: mov    ebp,esi
    0x29fba85: mov    rbx,rdi
    0x29fba88: test   ebp,ebp
    0x29fba8a: js     29fbaa9
    0x29fba8c: mov    rdi,rbx
    0x29fba8f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x29fba94: cmp    eax,ebp
    0x29fba96: jle    29fbaa9
    0x29fba98: movsxd rsi,ebp
    0x29fba9b: mov    rdi,rbx
    0x29fba9e: add    rsp,0x8
    0x29fbaa2: pop    rbx
    0x29fbaa3: pop    rbp
    0x29fbaa4: jmp    1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x29fbaa9: add    rbx,0x18
    0x29fbaad: mov    rax,rbx
    0x29fbab0: add    rsp,0x8
    0x29fbab4: pop    rbx
    0x29fbab5: pop    rbp
    0x29fbab6: ret
    */
    xp2::unimplemented(0x29fba80);
}

// XP2 pending 0x29fbc00
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, &GameCore::Definitions::GetAgendaDefinitions, void">>::IndexList(const int & init) {
    /* XP2 assembly
    0x29fbc00: push   r14
    0x29fbc02: push   rbx
    0x29fbc03: push   rax
    0x29fbc04: mov    r14,rsi
    0x29fbc07: mov    rbx,rdi
    0x29fbc0a: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x29fbc0f: mov    rdi,rbx
    0x29fbc12: mov    rsi,r14
    0x29fbc15: call   1e2d650 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, &GameCore::Definitions::GetAgendaDefinitions, void>::Reset(int const&)@plt>
    0x29fbc1a: add    rsp,0x8
    0x29fbc1e: pop    rbx
    0x29fbc1f: pop    r14
    0x29fbc21: ret
    0x29fbc22: mov    r14,rax
    0x29fbc25: mov    rdi,rbx
    0x29fbc28: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x29fbc2d: mov    rdi,r14
    0x29fbc30: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29fbc00);
}

// XP2 pending 0x29fbd10
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, &GameCore::Definitions::GetAgendaDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x29fbd10: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x29fbd10);
}

// XP2 pending 0x29ff520
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>, &GameCore::Definitions::GetAgendaDefinitions, void">>::Reset(const int & value) {
    /* XP2 assembly
    0x29ff520: push   r14
    0x29ff522: push   rbx
    0x29ff523: push   rax
    0x29ff524: mov    r14,rsi
    0x29ff527: mov    rbx,rdi
    0x29ff52a: mov    eax,DWORD PTR [r14]
    0x29ff52d: mov    DWORD PTR [rbx+0x18],eax
    0x29ff530: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x29ff535: mov    rdi,rax
    0x29ff538: call   1e019c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::GetCount() const@plt>
    0x29ff53d: mov    rdi,rbx
    0x29ff540: mov    esi,eax
    0x29ff542: mov    rdx,r14
    0x29ff545: add    rsp,0x8
    0x29ff549: pop    rbx
    0x29ff54a: pop    r14
    0x29ff54c: jmp    1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    */
    xp2::unimplemented(0x29ff520);
}

// XP2 pending 0x28bcfd0
const int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x28bcfd0: push   rbp
    0x28bcfd1: push   rbx
    0x28bcfd2: push   rax
    0x28bcfd3: mov    ebp,esi
    0x28bcfd5: mov    rbx,rdi
    0x28bcfd8: test   ebp,ebp
    0x28bcfda: js     28bcff9
    0x28bcfdc: mov    rdi,rbx
    0x28bcfdf: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x28bcfe4: cmp    eax,ebp
    0x28bcfe6: jle    28bcff9
    0x28bcfe8: movsxd rsi,ebp
    0x28bcfeb: mov    rdi,rbx
    0x28bcfee: add    rsp,0x8
    0x28bcff2: pop    rbx
    0x28bcff3: pop    rbp
    0x28bcff4: jmp    1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x28bcff9: add    rbx,0x18
    0x28bcffd: mov    rax,rbx
    0x28bd000: add    rsp,0x8
    0x28bd004: pop    rbx
    0x28bd005: pop    rbp
    0x28bd006: ret
    */
    xp2::unimplemented(0x28bcfd0);
}

// XP2 pending 0x2a1c560
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::Reset(const int & value) {
    /* XP2 assembly
    0x2a1c560: push   r14
    0x2a1c562: push   rbx
    0x2a1c563: push   rax
    0x2a1c564: mov    r14,rsi
    0x2a1c567: mov    rbx,rdi
    0x2a1c56a: mov    eax,DWORD PTR [r14]
    0x2a1c56d: mov    DWORD PTR [rbx+0x18],eax
    0x2a1c570: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2a1c575: mov    rdi,rax
    0x2a1c578: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x2a1c57d: mov    rdi,rbx
    0x2a1c580: mov    esi,eax
    0x2a1c582: mov    rdx,r14
    0x2a1c585: add    rsp,0x8
    0x2a1c589: pop    rbx
    0x2a1c58a: pop    r14
    0x2a1c58c: jmp    1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    */
    xp2::unimplemented(0x2a1c560);
}

// XP2 pending 0x2a1c600
int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x2a1c600: push   rbp
    0x2a1c601: push   rbx
    0x2a1c602: push   rax
    0x2a1c603: mov    ebp,esi
    0x2a1c605: mov    rbx,rdi
    0x2a1c608: test   ebp,ebp
    0x2a1c60a: js     2a1c629
    0x2a1c60c: mov    rdi,rbx
    0x2a1c60f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a1c614: cmp    eax,ebp
    0x2a1c616: jle    2a1c629
    0x2a1c618: movsxd rsi,ebp
    0x2a1c61b: mov    rdi,rbx
    0x2a1c61e: add    rsp,0x8
    0x2a1c622: pop    rbx
    0x2a1c623: pop    rbp
    0x2a1c624: jmp    1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2a1c629: add    rbx,0x18
    0x2a1c62d: mov    rax,rbx
    0x2a1c630: add    rsp,0x8
    0x2a1c634: pop    rbx
    0x2a1c635: pop    rbp
    0x2a1c636: ret
    */
    xp2::unimplemented(0x2a1c600);
}

// XP2 pending 0x2a1c6c0
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::operator=(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> &) {
    /* XP2 assembly
    0x2a1c6c0: push   r14
    0x2a1c6c2: push   rbx
    0x2a1c6c3: push   rax
    0x2a1c6c4: mov    r14,rsi
    0x2a1c6c7: mov    rbx,rdi
    0x2a1c6ca: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a1c6cf: mov    eax,DWORD PTR [r14+0x18]
    0x2a1c6d3: mov    DWORD PTR [rbx+0x18],eax
    0x2a1c6d6: mov    rax,rbx
    0x2a1c6d9: add    rsp,0x8
    0x2a1c6dd: pop    rbx
    0x2a1c6de: pop    r14
    0x2a1c6e0: ret
    */
    xp2::unimplemented(0x2a1c6c0);
}

// XP2 pending 0x2a1d430
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x2a1d430: jmp    1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2a1d430);
}

// XP2 pending 0x2a1df20
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2a1df20: jmp    1e3b410 <std::__1::enable_if<std::is_arithmetic<int>::value||std::is_same<int, FixedPointT<8u> >::value, void>::type GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void>::DoReset<int>()@plt>
    */
    xp2::unimplemented(0x2a1df20);
}

// XP2 pending 0x2a1df30
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2a1df30: mov    rax,rdi
    0x2a1df33: ret
    */
    xp2::unimplemented(0x2a1df30);
}

// XP2 pending 0x2a1df40
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::DoReset(xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2a1df40: push   rbx
    0x2a1df41: sub    rsp,0x10
    0x2a1df45: mov    rbx,rdi
    0x2a1df48: mov    DWORD PTR [rbx+0x18],0x0
    0x2a1df4f: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2a1df54: mov    rdi,rax
    0x2a1df57: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x2a1df5c: mov    DWORD PTR [rsp+0xc],0x0
    0x2a1df64: lea    rdx,[rsp+0xc]
    0x2a1df69: mov    rdi,rbx
    0x2a1df6c: mov    esi,eax
    0x2a1df6e: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2a1df73: add    rsp,0x10
    0x2a1df77: pop    rbx
    0x2a1df78: ret
    */
    xp2::unimplemented(0x2a1df40);
}

// XP2 pending 0x2a1df80
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x2a1df80: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2a1df80);
}

// XP2 pending 0x2a1dfd0
const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::get() const {
    /* XP2 assembly
    0x2a1dfd0: mov    rax,rdi
    0x2a1dfd3: ret
    */
    xp2::unimplemented(0x2a1dfd0);
}

// XP2 pending 0x2a1e010
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">>::operator=(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>, &GameCore::Definitions::GetBuildingDefinitions, void">> &&) {
    /* XP2 assembly
    0x2a1e010: push   r14
    0x2a1e012: push   rbx
    0x2a1e013: push   rax
    0x2a1e014: mov    r14,rsi
    0x2a1e017: mov    rbx,rdi
    0x2a1e01a: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2a1e01f: mov    eax,DWORD PTR [r14+0x18]
    0x2a1e023: mov    DWORD PTR [rbx+0x18],eax
    0x2a1e026: mov    rax,rbx
    0x2a1e029: add    rsp,0x8
    0x2a1e02d: pop    rbx
    0x2a1e02e: pop    r14
    0x2a1e030: ret
    */
    xp2::unimplemented(0x2a1e010);
}

// XP2 pending 0x206bec0
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::Reset(const int & value) {
    /* XP2 assembly
    0x206bec0: push   r14
    0x206bec2: push   rbx
    0x206bec3: push   rax
    0x206bec4: mov    r14,rsi
    0x206bec7: mov    rbx,rdi
    0x206beca: mov    eax,DWORD PTR [r14]
    0x206becd: mov    DWORD PTR [rbx+0x18],eax
    0x206bed0: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x206bed5: mov    rdi,rax
    0x206bed8: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x206bedd: mov    rdi,rbx
    0x206bee0: mov    esi,eax
    0x206bee2: mov    rdx,r14
    0x206bee5: add    rsp,0x8
    0x206bee9: pop    rbx
    0x206beea: pop    r14
    0x206beec: jmp    1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    */
    xp2::unimplemented(0x206bec0);
}

// XP2 pending 0x206c010
int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x206c010: push   rbp
    0x206c011: push   rbx
    0x206c012: push   rax
    0x206c013: mov    ebp,esi
    0x206c015: mov    rbx,rdi
    0x206c018: test   ebp,ebp
    0x206c01a: js     206c039
    0x206c01c: mov    rdi,rbx
    0x206c01f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x206c024: cmp    eax,ebp
    0x206c026: jle    206c039
    0x206c028: movsxd rsi,ebp
    0x206c02b: mov    rdi,rbx
    0x206c02e: add    rsp,0x8
    0x206c032: pop    rbx
    0x206c033: pop    rbp
    0x206c034: jmp    1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x206c039: add    rbx,0x18
    0x206c03d: mov    rax,rbx
    0x206c040: add    rsp,0x8
    0x206c044: pop    rbx
    0x206c045: pop    rbp
    0x206c046: ret
    */
    xp2::unimplemented(0x206c010);
}

// XP2 pending 0x206e040
const int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x206e040: push   rbp
    0x206e041: push   rbx
    0x206e042: push   rax
    0x206e043: mov    ebp,esi
    0x206e045: mov    rbx,rdi
    0x206e048: test   ebp,ebp
    0x206e04a: js     206e069
    0x206e04c: mov    rdi,rbx
    0x206e04f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x206e054: cmp    eax,ebp
    0x206e056: jle    206e069
    0x206e058: movsxd rsi,ebp
    0x206e05b: mov    rdi,rbx
    0x206e05e: add    rsp,0x8
    0x206e062: pop    rbx
    0x206e063: pop    rbp
    0x206e064: jmp    1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x206e069: add    rbx,0x18
    0x206e06d: mov    rax,rbx
    0x206e070: add    rsp,0x8
    0x206e074: pop    rbx
    0x206e075: pop    rbp
    0x206e076: ret
    */
    xp2::unimplemented(0x206e040);
}

// XP2 pending 0x206fe70
const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::get() const {
    /* XP2 assembly
    0x206fe70: mov    rax,rdi
    0x206fe73: ret
    */
    xp2::unimplemented(0x206fe70);
}

// XP2 pending 0x20703a0
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x20703a0: jmp    1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x20703a0);
}

// XP2 pending 0x2070430
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::IndexList(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> &&) {
    /* XP2 assembly
    0x2070430: push   r14
    0x2070432: push   rbx
    0x2070433: push   rax
    0x2070434: mov    rbx,rsi
    0x2070437: mov    r14,rdi
    0x207043a: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x207043f: mov    eax,DWORD PTR [rbx+0x18]
    0x2070442: mov    DWORD PTR [r14+0x18],eax
    0x2070446: add    rsp,0x8
    0x207044a: pop    rbx
    0x207044b: pop    r14
    0x207044d: ret
    */
    xp2::unimplemented(0x2070430);
}

// XP2 pending 0x20704d0
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x20704d0: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x20704d0);
}

// XP2 pending 0x20704e0
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::operator=(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">> &) {
    /* XP2 assembly
    0x20704e0: push   r14
    0x20704e2: push   rbx
    0x20704e3: push   rax
    0x20704e4: mov    r14,rsi
    0x20704e7: mov    rbx,rdi
    0x20704ea: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x20704ef: mov    eax,DWORD PTR [r14+0x18]
    0x20704f3: mov    DWORD PTR [rbx+0x18],eax
    0x20704f6: mov    rax,rbx
    0x20704f9: add    rsp,0x8
    0x20704fd: pop    rbx
    0x20704fe: pop    r14
    0x2070500: ret
    */
    xp2::unimplemented(0x20704e0);
}

// XP2 pending 0x2070560
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2070560: jmp    1ea9220 <std::__1::enable_if<std::is_arithmetic<int>::value||std::is_same<int, FixedPointT<8u> >::value, void>::type GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void>::DoReset<int>()@plt>
    */
    xp2::unimplemented(0x2070560);
}

// XP2 pending 0x2070610
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2070610: mov    rax,rdi
    0x2070613: ret
    */
    xp2::unimplemented(0x2070610);
}

// XP2 pending 0x2070620
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>, &GameCore::Definitions::GetDiplomaticActionDefinitions, void">>::DoReset(xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2070620: push   rbx
    0x2070621: sub    rsp,0x10
    0x2070625: mov    rbx,rdi
    0x2070628: mov    DWORD PTR [rbx+0x18],0x0
    0x207062f: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2070634: mov    rdi,rax
    0x2070637: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x207063c: mov    DWORD PTR [rsp+0xc],0x0
    0x2070644: lea    rdx,[rsp+0xc]
    0x2070649: mov    rdi,rbx
    0x207064c: mov    esi,eax
    0x207064e: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2070653: add    rsp,0x10
    0x2070657: pop    rbx
    0x2070658: ret
    */
    xp2::unimplemented(0x2070620);
}

// XP2 pending 0x20a0fb0
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void">>::IndexList(const int & init) {
    /* XP2 assembly
    0x20a0fb0: push   r14
    0x20a0fb2: push   rbx
    0x20a0fb3: push   rax
    0x20a0fb4: mov    r14,rsi
    0x20a0fb7: mov    rbx,rdi
    0x20a0fba: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20a0fbf: mov    rdi,rbx
    0x20a0fc2: mov    rsi,r14
    0x20a0fc5: call   1e6f060 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void>::Reset(int const&)@plt>
    0x20a0fca: add    rsp,0x8
    0x20a0fce: pop    rbx
    0x20a0fcf: pop    r14
    0x20a0fd1: ret
    0x20a0fd2: mov    r14,rax
    0x20a0fd5: mov    rdi,rbx
    0x20a0fd8: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20a0fdd: mov    rdi,r14
    0x20a0fe0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20a0fb0);
}

// XP2 pending 0x20a1010
int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x20a1010: push   rbp
    0x20a1011: push   rbx
    0x20a1012: push   rax
    0x20a1013: mov    ebp,esi
    0x20a1015: mov    rbx,rdi
    0x20a1018: test   ebp,ebp
    0x20a101a: js     20a1039
    0x20a101c: mov    rdi,rbx
    0x20a101f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20a1024: cmp    eax,ebp
    0x20a1026: jle    20a1039
    0x20a1028: movsxd rsi,ebp
    0x20a102b: mov    rdi,rbx
    0x20a102e: add    rsp,0x8
    0x20a1032: pop    rbx
    0x20a1033: pop    rbp
    0x20a1034: jmp    1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20a1039: add    rbx,0x18
    0x20a103d: mov    rax,rbx
    0x20a1040: add    rsp,0x8
    0x20a1044: pop    rbx
    0x20a1045: pop    rbp
    0x20a1046: ret
    */
    xp2::unimplemented(0x20a1010);
}

// XP2 pending 0x20a1050
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x20a1050: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x20a1050);
}

// XP2 pending 0x20a2ee0
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>, &GameCore::Definitions::GetDistrictDefinitions, void">>::Reset(const int & value) {
    /* XP2 assembly
    0x20a2ee0: push   r14
    0x20a2ee2: push   rbx
    0x20a2ee3: push   rax
    0x20a2ee4: mov    r14,rsi
    0x20a2ee7: mov    rbx,rdi
    0x20a2eea: mov    eax,DWORD PTR [r14]
    0x20a2eed: mov    DWORD PTR [rbx+0x18],eax
    0x20a2ef0: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20a2ef5: mov    rdi,rax
    0x20a2ef8: call   1ec7d80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::GetCount() const@plt>
    0x20a2efd: mov    rdi,rbx
    0x20a2f00: mov    esi,eax
    0x20a2f02: mov    rdx,r14
    0x20a2f05: add    rsp,0x8
    0x20a2f09: pop    rbx
    0x20a2f0a: pop    r14
    0x20a2f0c: jmp    1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    */
    xp2::unimplemented(0x20a2ee0);
}

// XP2 pending 0x20a0e70
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x20a0e70: jmp    1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x20a0e70);
}

// XP2 pending 0x20a0e80
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void">>::Reset(const int & value) {
    /* XP2 assembly
    0x20a0e80: push   r14
    0x20a0e82: push   rbx
    0x20a0e83: push   rax
    0x20a0e84: mov    r14,rsi
    0x20a0e87: mov    rbx,rdi
    0x20a0e8a: mov    eax,DWORD PTR [r14]
    0x20a0e8d: mov    DWORD PTR [rbx+0x18],eax
    0x20a0e90: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x20a0e95: mov    rdi,rax
    0x20a0e98: call   1e68150 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::GetCount() const@plt>
    0x20a0e9d: mov    rdi,rbx
    0x20a0ea0: mov    esi,eax
    0x20a0ea2: mov    rdx,r14
    0x20a0ea5: add    rsp,0x8
    0x20a0ea9: pop    rbx
    0x20a0eaa: pop    r14
    0x20a0eac: jmp    1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    */
    xp2::unimplemented(0x20a0e80);
}

// XP2 pending 0x20a0ec0
int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x20a0ec0: push   rbp
    0x20a0ec1: push   rbx
    0x20a0ec2: push   rax
    0x20a0ec3: mov    ebp,esi
    0x20a0ec5: mov    rbx,rdi
    0x20a0ec8: test   ebp,ebp
    0x20a0eca: js     20a0ee9
    0x20a0ecc: mov    rdi,rbx
    0x20a0ecf: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20a0ed4: cmp    eax,ebp
    0x20a0ed6: jle    20a0ee9
    0x20a0ed8: movsxd rsi,ebp
    0x20a0edb: mov    rdi,rbx
    0x20a0ede: add    rsp,0x8
    0x20a0ee2: pop    rbx
    0x20a0ee3: pop    rbp
    0x20a0ee4: jmp    1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20a0ee9: add    rbx,0x18
    0x20a0eed: mov    rax,rbx
    0x20a0ef0: add    rsp,0x8
    0x20a0ef4: pop    rbx
    0x20a0ef5: pop    rbp
    0x20a0ef6: ret
    */
    xp2::unimplemented(0x20a0ec0);
}

// XP2 pending 0x20a0f00
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void">>::begin() {
    /* XP2 assembly
    0x20a0f00: jmp    1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    xp2::unimplemented(0x20a0f00);
}

// XP2 pending 0x20a0f10
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void">>::end() {
    /* XP2 assembly
    0x20a0f10: jmp    1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    */
    xp2::unimplemented(0x20a0f10);
}

// XP2 pending 0x20a0f20
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>, &GameCore::Definitions::GetGovernmentDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x20a0f20: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x20a0f20);
}

// XP2 pending 0x20a0d00
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void">>::IndexList(const int & init) {
    /* XP2 assembly
    0x20a0d00: push   r14
    0x20a0d02: push   rbx
    0x20a0d03: push   rax
    0x20a0d04: mov    r14,rsi
    0x20a0d07: mov    rbx,rdi
    0x20a0d0a: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20a0d0f: mov    rdi,rbx
    0x20a0d12: mov    rsi,r14
    0x20a0d15: call   1e4e4a0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::Reset(int const&)@plt>
    0x20a0d1a: add    rsp,0x8
    0x20a0d1e: pop    rbx
    0x20a0d1f: pop    r14
    0x20a0d21: ret
    0x20a0d22: mov    r14,rax
    0x20a0d25: mov    rdi,rbx
    0x20a0d28: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20a0d2d: mov    rdi,r14
    0x20a0d30: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20a0d00);
}

// XP2 pending 0x20a0d50
bool IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void">>::IsValidIndex(unsigned int uiIndex) const {
    /* XP2 assembly
    0x20a0d50: push   rbx
    0x20a0d51: mov    ebx,esi
    0x20a0d53: call   1e770e0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void>::get() const@plt>
    0x20a0d58: mov    rdi,rax
    0x20a0d5b: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20a0d60: cmp    eax,ebx
    0x20a0d62: seta   al
    0x20a0d65: pop    rbx
    0x20a0d66: ret
    */
    xp2::unimplemented(0x20a0d50);
}

// XP2 pending 0x20a0d70
int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x20a0d70: push   rbp
    0x20a0d71: push   rbx
    0x20a0d72: push   rax
    0x20a0d73: mov    ebp,esi
    0x20a0d75: mov    rbx,rdi
    0x20a0d78: test   ebp,ebp
    0x20a0d7a: js     20a0d99
    0x20a0d7c: mov    rdi,rbx
    0x20a0d7f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20a0d84: cmp    eax,ebp
    0x20a0d86: jle    20a0d99
    0x20a0d88: movsxd rsi,ebp
    0x20a0d8b: mov    rdi,rbx
    0x20a0d8e: add    rsp,0x8
    0x20a0d92: pop    rbx
    0x20a0d93: pop    rbp
    0x20a0d94: jmp    1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20a0d99: add    rbx,0x18
    0x20a0d9d: mov    rax,rbx
    0x20a0da0: add    rsp,0x8
    0x20a0da4: pop    rbx
    0x20a0da5: pop    rbp
    0x20a0da6: ret
    */
    xp2::unimplemented(0x20a0d70);
}

// XP2 pending 0x20a0db0
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void">>::begin() {
    /* XP2 assembly
    0x20a0db0: jmp    1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    xp2::unimplemented(0x20a0db0);
}

// XP2 pending 0x20a0dc0
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void">>::end() {
    /* XP2 assembly
    0x20a0dc0: jmp    1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    */
    xp2::unimplemented(0x20a0dc0);
}

// XP2 pending 0x20a0dd0
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x20a0dd0: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x20a0dd0);
}

// XP2 pending 0x20a2cc0
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void">>::Reset(const int & value) {
    /* XP2 assembly
    0x20a2cc0: push   r14
    0x20a2cc2: push   rbx
    0x20a2cc3: push   rax
    0x20a2cc4: mov    r14,rsi
    0x20a2cc7: mov    rbx,rdi
    0x20a2cca: mov    eax,DWORD PTR [r14]
    0x20a2ccd: mov    DWORD PTR [rbx+0x18],eax
    0x20a2cd0: call   1e21ee0 <GameCore::Definitions::GetMinorCivBonusDefinitions()@plt>
    0x20a2cd5: mov    rdi,rax
    0x20a2cd8: call   1ea9590 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::GetCount() const@plt>
    0x20a2cdd: mov    rdi,rbx
    0x20a2ce0: mov    esi,eax
    0x20a2ce2: mov    rdx,r14
    0x20a2ce5: add    rsp,0x8
    0x20a2ce9: pop    rbx
    0x20a2cea: pop    r14
    0x20a2cec: jmp    1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    */
    xp2::unimplemented(0x20a2cc0);
}

// XP2 pending 0x20a2d20
const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>, &GameCore::Definitions::GetMinorCivBonusDefinitions, void">>::get() const {
    /* XP2 assembly
    0x20a2d20: mov    rax,rdi
    0x20a2d23: ret
    */
    xp2::unimplemented(0x20a2d20);
}

// XP2 pending 0x2c4e9e0
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, &GameCore::Definitions::GetPolicyDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x2c4e9e0: jmp    1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2c4e9e0);
}

// XP2 pending 0x2c4ea40
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, &GameCore::Definitions::GetPolicyDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x2c4ea40: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2c4ea40);
}

// XP2 pending 0x2c50190
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, &GameCore::Definitions::GetPolicyDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2c50190: jmp    1e73cd0 <std::__1::enable_if<std::is_arithmetic<int>::value||std::is_same<int, FixedPointT<8u> >::value, void>::type GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, &GameCore::Definitions::GetPolicyDefinitions, void>::DoReset<int>()@plt>
    */
    xp2::unimplemented(0x2c50190);
}

// XP2 pending 0x2c50240
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, &GameCore::Definitions::GetPolicyDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2c50240: mov    rax,rdi
    0x2c50243: ret
    */
    xp2::unimplemented(0x2c50240);
}

// XP2 pending 0x2c50250
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>, &GameCore::Definitions::GetPolicyDefinitions, void">>::DoReset(xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2c50250: push   rbx
    0x2c50251: sub    rsp,0x10
    0x2c50255: mov    rbx,rdi
    0x2c50258: mov    DWORD PTR [rbx+0x18],0x0
    0x2c5025f: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c50264: mov    rdi,rax
    0x2c50267: call   1e16a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::GetCount() const@plt>
    0x2c5026c: mov    DWORD PTR [rsp+0xc],0x0
    0x2c50274: lea    rdx,[rsp+0xc]
    0x2c50279: mov    rdi,rbx
    0x2c5027c: mov    esi,eax
    0x2c5027e: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2c50283: add    rsp,0x10
    0x2c50287: pop    rbx
    0x2c50288: ret
    */
    xp2::unimplemented(0x2c50250);
}

// XP2 pending 0x2b34d20
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">>::Reset(const int & value) {
    /* XP2 assembly
    0x2b34d20: push   r14
    0x2b34d22: push   rbx
    0x2b34d23: push   rax
    0x2b34d24: mov    r14,rsi
    0x2b34d27: mov    rbx,rdi
    0x2b34d2a: mov    eax,DWORD PTR [r14]
    0x2b34d2d: mov    DWORD PTR [rbx+0x18],eax
    0x2b34d30: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2b34d35: mov    rdi,rax
    0x2b34d38: call   1eaffd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::GetCount() const@plt>
    0x2b34d3d: mov    rdi,rbx
    0x2b34d40: mov    esi,eax
    0x2b34d42: mov    rdx,r14
    0x2b34d45: add    rsp,0x8
    0x2b34d49: pop    rbx
    0x2b34d4a: pop    r14
    0x2b34d4c: jmp    1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    */
    xp2::unimplemented(0x2b34d20);
}

// XP2 pending 0x2b35260
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2b35260: jmp    1e66580 <std::__1::enable_if<std::is_arithmetic<int>::value||std::is_same<int, FixedPointT<8u> >::value, void>::type GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void>::DoReset<int>()@plt>
    */
    xp2::unimplemented(0x2b35260);
}

// XP2 pending 0x2b35680
int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x2b35680: push   rbp
    0x2b35681: push   rbx
    0x2b35682: push   rax
    0x2b35683: mov    ebp,esi
    0x2b35685: mov    rbx,rdi
    0x2b35688: test   ebp,ebp
    0x2b3568a: js     2b356a9
    0x2b3568c: mov    rdi,rbx
    0x2b3568f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2b35694: cmp    eax,ebp
    0x2b35696: jle    2b356a9
    0x2b35698: movsxd rsi,ebp
    0x2b3569b: mov    rdi,rbx
    0x2b3569e: add    rsp,0x8
    0x2b356a2: pop    rbx
    0x2b356a3: pop    rbp
    0x2b356a4: jmp    1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2b356a9: add    rbx,0x18
    0x2b356ad: mov    rax,rbx
    0x2b356b0: add    rsp,0x8
    0x2b356b4: pop    rbx
    0x2b356b5: pop    rbp
    0x2b356b6: ret
    */
    xp2::unimplemented(0x2b35680);
}

// XP2 pending 0x2b356c0
const int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x2b356c0: push   rbp
    0x2b356c1: push   rbx
    0x2b356c2: push   rax
    0x2b356c3: mov    ebp,esi
    0x2b356c5: mov    rbx,rdi
    0x2b356c8: test   ebp,ebp
    0x2b356ca: js     2b356e9
    0x2b356cc: mov    rdi,rbx
    0x2b356cf: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2b356d4: cmp    eax,ebp
    0x2b356d6: jle    2b356e9
    0x2b356d8: movsxd rsi,ebp
    0x2b356db: mov    rdi,rbx
    0x2b356de: add    rsp,0x8
    0x2b356e2: pop    rbx
    0x2b356e3: pop    rbp
    0x2b356e4: jmp    1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2b356e9: add    rbx,0x18
    0x2b356ed: mov    rax,rbx
    0x2b356f0: add    rsp,0x8
    0x2b356f4: pop    rbx
    0x2b356f5: pop    rbp
    0x2b356f6: ret
    */
    xp2::unimplemented(0x2b356c0);
}

// XP2 pending 0x2b49c80
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x2b49c80: jmp    1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2b49c80);
}

// XP2 pending 0x2b4a810
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2b4a810: mov    rax,rdi
    0x2b4a813: ret
    */
    xp2::unimplemented(0x2b4a810);
}

// XP2 pending 0x2b4a820
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x2b4a820: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2b4a820);
}

// XP2 pending 0x2b4a900
const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">>::get() const {
    /* XP2 assembly
    0x2b4a900: mov    rax,rdi
    0x2b4a903: ret
    */
    xp2::unimplemented(0x2b4a900);
}

// XP2 pending 0x2b4a940
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">>::operator=(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">> &&) {
    /* XP2 assembly
    0x2b4a940: push   r14
    0x2b4a942: push   rbx
    0x2b4a943: push   rax
    0x2b4a944: mov    r14,rsi
    0x2b4a947: mov    rbx,rdi
    0x2b4a94a: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2b4a94f: mov    eax,DWORD PTR [r14+0x18]
    0x2b4a953: mov    DWORD PTR [rbx+0x18],eax
    0x2b4a956: mov    rax,rbx
    0x2b4a959: add    rsp,0x8
    0x2b4a95d: pop    rbx
    0x2b4a95e: pop    r14
    0x2b4a960: ret
    */
    xp2::unimplemented(0x2b4a940);
}

// XP2 pending 0x2b4e0d0
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">>::DoReset(xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2b4e0d0: push   rbx
    0x2b4e0d1: sub    rsp,0x10
    0x2b4e0d5: mov    rbx,rdi
    0x2b4e0d8: mov    DWORD PTR [rbx+0x18],0x0
    0x2b4e0df: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2b4e0e4: mov    rdi,rax
    0x2b4e0e7: call   1eaffd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::GetCount() const@plt>
    0x2b4e0ec: mov    DWORD PTR [rsp+0xc],0x0
    0x2b4e0f4: lea    rdx,[rsp+0xc]
    0x2b4e0f9: mov    rdi,rbx
    0x2b4e0fc: mov    esi,eax
    0x2b4e0fe: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2b4e103: add    rsp,0x10
    0x2b4e107: pop    rbx
    0x2b4e108: ret
    */
    xp2::unimplemented(0x2b4e0d0);
}

// XP2 pending 0x2b50be0
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">>::operator=(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>, &GameCore::Definitions::GetProjectDefinitions, void">> &) {
    /* XP2 assembly
    0x2b50be0: push   r14
    0x2b50be2: push   rbx
    0x2b50be3: push   rax
    0x2b50be4: mov    r14,rsi
    0x2b50be7: mov    rbx,rdi
    0x2b50bea: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2b50bef: mov    eax,DWORD PTR [r14+0x18]
    0x2b50bf3: mov    DWORD PTR [rbx+0x18],eax
    0x2b50bf6: mov    rax,rbx
    0x2b50bf9: add    rsp,0x8
    0x2b50bfd: pop    rbx
    0x2b50bfe: pop    r14
    0x2b50c00: ret
    */
    xp2::unimplemented(0x2b50be0);
}

// XP2 pending 0x20028d0
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x20028d0: jmp    1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x20028d0);
}

// XP2 pending 0x2002960
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::Reset(const int & value) {
    /* XP2 assembly
    0x2002960: push   r14
    0x2002962: push   rbx
    0x2002963: push   rax
    0x2002964: mov    r14,rsi
    0x2002967: mov    rbx,rdi
    0x200296a: mov    eax,DWORD PTR [r14]
    0x200296d: mov    DWORD PTR [rbx+0x18],eax
    0x2002970: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2002975: mov    rdi,rax
    0x2002978: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x200297d: mov    rdi,rbx
    0x2002980: mov    esi,eax
    0x2002982: mov    rdx,r14
    0x2002985: add    rsp,0x8
    0x2002989: pop    rbx
    0x200298a: pop    r14
    0x200298c: jmp    1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    */
    xp2::unimplemented(0x2002960);
}

// XP2 pending 0x20029a0
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x20029a0: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x20029a0);
}

// XP2 pending 0x2002bf0
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2002bf0: mov    rax,rdi
    0x2002bf3: ret
    */
    xp2::unimplemented(0x2002bf0);
}

// XP2 pending 0x2002de0
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::begin() const {
    /* XP2 assembly
    0x2002de0: jmp    1e8cec0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x2002de0);
}

// XP2 pending 0x2002df0
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::const_iterator"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::end() const {
    /* XP2 assembly
    0x2002df0: jmp    1f69b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    xp2::unimplemented(0x2002df0);
}

// XP2 pending 0x2006e60
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::operator=(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> &) {
    /* XP2 assembly
    0x2006e60: push   r14
    0x2006e62: push   rbx
    0x2006e63: push   rax
    0x2006e64: mov    r14,rsi
    0x2006e67: mov    rbx,rdi
    0x2006e6a: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2006e6f: mov    eax,DWORD PTR [r14+0x18]
    0x2006e73: mov    DWORD PTR [rbx+0x18],eax
    0x2006e76: mov    rax,rbx
    0x2006e79: add    rsp,0x8
    0x2006e7d: pop    rbx
    0x2006e7e: pop    r14
    0x2006e80: ret
    */
    xp2::unimplemented(0x2006e60);
}

// XP2 pending 0x2006fa0
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2006fa0: jmp    1f5a5d0 <std::__1::enable_if<std::is_arithmetic<int>::value||std::is_same<int, FixedPointT<8u> >::value, void>::type GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>::DoReset<int>()@plt>
    */
    xp2::unimplemented(0x2006fa0);
}

// XP2 pending 0x2006fb0
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::DoReset(xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2006fb0: push   rbx
    0x2006fb1: sub    rsp,0x10
    0x2006fb5: mov    rbx,rdi
    0x2006fb8: mov    DWORD PTR [rbx+0x18],0x0
    0x2006fbf: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2006fc4: mov    rdi,rax
    0x2006fc7: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x2006fcc: mov    DWORD PTR [rsp+0xc],0x0
    0x2006fd4: lea    rdx,[rsp+0xc]
    0x2006fd9: mov    rdi,rbx
    0x2006fdc: mov    esi,eax
    0x2006fde: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2006fe3: add    rsp,0x10
    0x2006fe7: pop    rbx
    0x2006fe8: ret
    */
    xp2::unimplemented(0x2006fb0);
}

// XP2 pending 0x2007150
const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::get() const {
    /* XP2 assembly
    0x2007150: mov    rax,rdi
    0x2007153: ret
    */
    xp2::unimplemented(0x2007150);
}

// XP2 pending 0x2007c60
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::IndexList(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> &&) {
    /* XP2 assembly
    0x2007c60: push   r14
    0x2007c62: push   rbx
    0x2007c63: push   rax
    0x2007c64: mov    rbx,rsi
    0x2007c67: mov    r14,rdi
    0x2007c6a: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2007c6f: mov    eax,DWORD PTR [rbx+0x18]
    0x2007c72: mov    DWORD PTR [r14+0x18],eax
    0x2007c76: add    rsp,0x8
    0x2007c7a: pop    rbx
    0x2007c7b: pop    r14
    0x2007c7d: ret
    */
    xp2::unimplemented(0x2007c60);
}

// XP2 pending 0x2008450
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::operator=(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> &&) {
    /* XP2 assembly
    0x2008450: push   r14
    0x2008452: push   rbx
    0x2008453: push   rax
    0x2008454: mov    r14,rsi
    0x2008457: mov    rbx,rdi
    0x200845a: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x200845f: mov    eax,DWORD PTR [r14+0x18]
    0x2008463: mov    DWORD PTR [rbx+0x18],eax
    0x2008466: mov    rax,rbx
    0x2008469: add    rsp,0x8
    0x200846d: pop    rbx
    0x200846e: pop    r14
    0x2008470: ret
    */
    xp2::unimplemented(0x2008450);
}

// XP2 pending 0x216fa90
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::IndexList(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">> &) {
    /* XP2 assembly
    0x216fa90: push   r14
    0x216fa92: push   rbx
    0x216fa93: push   rax
    0x216fa94: mov    rbx,rsi
    0x216fa97: mov    r14,rdi
    0x216fa9a: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x216fa9f: mov    eax,DWORD PTR [rbx+0x18]
    0x216faa2: mov    DWORD PTR [r14+0x18],eax
    0x216faa6: add    rsp,0x8
    0x216faaa: pop    rbx
    0x216faab: pop    r14
    0x216faad: ret
    */
    xp2::unimplemented(0x216fa90);
}

// XP2 pending 0x21d66e0
const int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x21d66e0: push   rbp
    0x21d66e1: push   rbx
    0x21d66e2: push   rax
    0x21d66e3: mov    ebp,esi
    0x21d66e5: mov    rbx,rdi
    0x21d66e8: test   ebp,ebp
    0x21d66ea: js     21d6709
    0x21d66ec: mov    rdi,rbx
    0x21d66ef: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21d66f4: cmp    eax,ebp
    0x21d66f6: jle    21d6709
    0x21d66f8: movsxd rsi,ebp
    0x21d66fb: mov    rdi,rbx
    0x21d66fe: add    rsp,0x8
    0x21d6702: pop    rbx
    0x21d6703: pop    rbp
    0x21d6704: jmp    1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d6709: add    rbx,0x18
    0x21d670d: mov    rax,rbx
    0x21d6710: add    rsp,0x8
    0x21d6714: pop    rbx
    0x21d6715: pop    rbp
    0x21d6716: ret
    */
    xp2::unimplemented(0x21d66e0);
}

// XP2 pending 0x2129a40
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x2129a40: jmp    1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2129a40);
}

// XP2 pending 0x2129a50
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x2129a50: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2129a50);
}

// XP2 pending 0x212a140
int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x212a140: push   rbp
    0x212a141: push   rbx
    0x212a142: push   rax
    0x212a143: mov    ebp,esi
    0x212a145: mov    rbx,rdi
    0x212a148: test   ebp,ebp
    0x212a14a: js     212a169
    0x212a14c: mov    rdi,rbx
    0x212a14f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x212a154: cmp    eax,ebp
    0x212a156: jle    212a169
    0x212a158: movsxd rsi,ebp
    0x212a15b: mov    rdi,rbx
    0x212a15e: add    rsp,0x8
    0x212a162: pop    rbx
    0x212a163: pop    rbp
    0x212a164: jmp    1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x212a169: add    rbx,0x18
    0x212a16d: mov    rax,rbx
    0x212a170: add    rsp,0x8
    0x212a174: pop    rbx
    0x212a175: pop    rbp
    0x212a176: ret
    */
    xp2::unimplemented(0x212a140);
}

// XP2 pending 0x212cfe0
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">>::IndexList(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">> &&) {
    /* XP2 assembly
    0x212cfe0: push   r14
    0x212cfe2: push   rbx
    0x212cfe3: push   rax
    0x212cfe4: mov    rbx,rsi
    0x212cfe7: mov    r14,rdi
    0x212cfea: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x212cfef: mov    eax,DWORD PTR [rbx+0x18]
    0x212cff2: mov    DWORD PTR [r14+0x18],eax
    0x212cff6: add    rsp,0x8
    0x212cffa: pop    rbx
    0x212cffb: pop    r14
    0x212cffd: ret
    */
    xp2::unimplemented(0x212cfe0);
}

// XP2 pending 0x2134180
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">>::IndexList(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">> &) {
    /* XP2 assembly
    0x2134180: push   r14
    0x2134182: push   rbx
    0x2134183: push   rax
    0x2134184: mov    rbx,rsi
    0x2134187: mov    r14,rdi
    0x213418a: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x213418f: mov    eax,DWORD PTR [rbx+0x18]
    0x2134192: mov    DWORD PTR [r14+0x18],eax
    0x2134196: add    rsp,0x8
    0x213419a: pop    rbx
    0x213419b: pop    r14
    0x213419d: ret
    */
    xp2::unimplemented(0x2134180);
}

// XP2 pending 0x21949e0
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">>::IndexList(const int & init) {
    /* XP2 assembly
    0x21949e0: push   r14
    0x21949e2: push   rbx
    0x21949e3: push   rax
    0x21949e4: mov    r14,rsi
    0x21949e7: mov    rbx,rdi
    0x21949ea: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21949ef: mov    rdi,rbx
    0x21949f2: mov    rsi,r14
    0x21949f5: call   1efab40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::Reset(int const&)@plt>
    0x21949fa: add    rsp,0x8
    0x21949fe: pop    rbx
    0x21949ff: pop    r14
    0x2194a01: ret
    0x2194a02: mov    r14,rax
    0x2194a05: mov    rdi,rbx
    0x2194a08: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2194a0d: mov    rdi,r14
    0x2194a10: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21949e0);
}

// XP2 pending 0x2194a60
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">>::Reset(const int & value) {
    /* XP2 assembly
    0x2194a60: push   r14
    0x2194a62: push   rbx
    0x2194a63: push   rax
    0x2194a64: mov    r14,rsi
    0x2194a67: mov    rbx,rdi
    0x2194a6a: mov    eax,DWORD PTR [r14]
    0x2194a6d: mov    DWORD PTR [rbx+0x18],eax
    0x2194a70: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2194a75: mov    rdi,rax
    0x2194a78: call   1f149f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::GetCount() const@plt>
    0x2194a7d: mov    rdi,rbx
    0x2194a80: mov    esi,eax
    0x2194a82: mov    rdx,r14
    0x2194a85: add    rsp,0x8
    0x2194a89: pop    rbx
    0x2194a8a: pop    r14
    0x2194a8c: jmp    1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    */
    xp2::unimplemented(0x2194a60);
}

// XP2 pending 0x2194aa0
const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">>::get() const {
    /* XP2 assembly
    0x2194aa0: mov    rax,rdi
    0x2194aa3: ret
    */
    xp2::unimplemented(0x2194aa0);
}

// XP2 pending 0x2194ab0
const int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x2194ab0: push   rbp
    0x2194ab1: push   rbx
    0x2194ab2: push   rax
    0x2194ab3: mov    ebp,esi
    0x2194ab5: mov    rbx,rdi
    0x2194ab8: test   ebp,ebp
    0x2194aba: js     2194ad9
    0x2194abc: mov    rdi,rbx
    0x2194abf: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2194ac4: cmp    eax,ebp
    0x2194ac6: jle    2194ad9
    0x2194ac8: movsxd rsi,ebp
    0x2194acb: mov    rdi,rbx
    0x2194ace: add    rsp,0x8
    0x2194ad2: pop    rbx
    0x2194ad3: pop    rbp
    0x2194ad4: jmp    1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2194ad9: add    rbx,0x18
    0x2194add: mov    rax,rbx
    0x2194ae0: add    rsp,0x8
    0x2194ae4: pop    rbx
    0x2194ae5: pop    rbp
    0x2194ae6: ret
    */
    xp2::unimplemented(0x2194ab0);
}

// XP2 pending 0x2195050
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">>::operator=(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">> &&) {
    /* XP2 assembly
    0x2195050: push   r14
    0x2195052: push   rbx
    0x2195053: push   rax
    0x2195054: mov    r14,rsi
    0x2195057: mov    rbx,rdi
    0x219505a: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x219505f: mov    eax,DWORD PTR [r14+0x18]
    0x2195063: mov    DWORD PTR [rbx+0x18],eax
    0x2195066: mov    rax,rbx
    0x2195069: add    rsp,0x8
    0x219506d: pop    rbx
    0x219506e: pop    r14
    0x2195070: ret
    */
    xp2::unimplemented(0x2195050);
}

// XP2 pending 0x21950d0
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x21950d0: jmp    1ec23f0 <std::__1::enable_if<std::is_arithmetic<int>::value||std::is_same<int, FixedPointT<8u> >::value, void>::type GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::DoReset<int>()@plt>
    */
    xp2::unimplemented(0x21950d0);
}

// XP2 pending 0x2195180
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2195180: mov    rax,rdi
    0x2195183: ret
    */
    xp2::unimplemented(0x2195180);
}

// XP2 pending 0x2195190
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void">>::DoReset(xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2195190: push   rbx
    0x2195191: sub    rsp,0x10
    0x2195195: mov    rbx,rdi
    0x2195198: mov    DWORD PTR [rbx+0x18],0x0
    0x219519f: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x21951a4: mov    rdi,rax
    0x21951a7: call   1f149f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::GetCount() const@plt>
    0x21951ac: mov    DWORD PTR [rsp+0xc],0x0
    0x21951b4: lea    rdx,[rsp+0xc]
    0x21951b9: mov    rdi,rbx
    0x21951bc: mov    esi,eax
    0x21951be: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21951c3: add    rsp,0x10
    0x21951c7: pop    rbx
    0x21951c8: ret
    */
    xp2::unimplemented(0x2195190);
}

// XP2 pending 0x2003b40
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x2003b40: jmp    1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2003b40);
}

// XP2 pending 0x2003c70
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x2003c70: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2003c70);
}

// XP2 pending 0x2003e20
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::Reset(const int & value) {
    /* XP2 assembly
    0x2003e20: push   r14
    0x2003e22: push   rbx
    0x2003e23: push   rax
    0x2003e24: mov    r14,rsi
    0x2003e27: mov    rbx,rdi
    0x2003e2a: mov    eax,DWORD PTR [r14]
    0x2003e2d: mov    DWORD PTR [rbx+0x18],eax
    0x2003e30: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2003e35: mov    rdi,rax
    0x2003e38: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2003e3d: mov    rdi,rbx
    0x2003e40: mov    esi,eax
    0x2003e42: mov    rdx,r14
    0x2003e45: add    rsp,0x8
    0x2003e49: pop    rbx
    0x2003e4a: pop    r14
    0x2003e4c: jmp    1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    */
    xp2::unimplemented(0x2003e20);
}

// XP2 pending 0x2004230
int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x2004230: push   rbp
    0x2004231: push   rbx
    0x2004232: push   rax
    0x2004233: mov    ebp,esi
    0x2004235: mov    rbx,rdi
    0x2004238: test   ebp,ebp
    0x200423a: js     2004259
    0x200423c: mov    rdi,rbx
    0x200423f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2004244: cmp    eax,ebp
    0x2004246: jle    2004259
    0x2004248: movsxd rsi,ebp
    0x200424b: mov    rdi,rbx
    0x200424e: add    rsp,0x8
    0x2004252: pop    rbx
    0x2004253: pop    rbp
    0x2004254: jmp    1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2004259: add    rbx,0x18
    0x200425d: mov    rax,rbx
    0x2004260: add    rsp,0x8
    0x2004264: pop    rbx
    0x2004265: pop    rbp
    0x2004266: ret
    */
    xp2::unimplemented(0x2004230);
}

// XP2 pending 0x2008d60
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::operator=(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">> &) {
    /* XP2 assembly
    0x2008d60: push   r14
    0x2008d62: push   rbx
    0x2008d63: push   rax
    0x2008d64: mov    r14,rsi
    0x2008d67: mov    rbx,rdi
    0x2008d6a: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2008d6f: mov    eax,DWORD PTR [r14+0x18]
    0x2008d73: mov    DWORD PTR [rbx+0x18],eax
    0x2008d76: mov    rax,rbx
    0x2008d79: add    rsp,0x8
    0x2008d7d: pop    rbx
    0x2008d7e: pop    r14
    0x2008d80: ret
    */
    xp2::unimplemented(0x2008d60);
}

// XP2 pending 0x2008de0
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2008de0: jmp    1f4cf60 <std::__1::enable_if<std::is_arithmetic<int>::value||std::is_same<int, FixedPointT<8u> >::value, void>::type GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void>::DoReset<int>()@plt>
    */
    xp2::unimplemented(0x2008de0);
}

// XP2 pending 0x2008e90
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2008e90: mov    rax,rdi
    0x2008e93: ret
    */
    xp2::unimplemented(0x2008e90);
}

// XP2 pending 0x2008ea0
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::DoReset(xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2008ea0: push   rbx
    0x2008ea1: sub    rsp,0x10
    0x2008ea5: mov    rbx,rdi
    0x2008ea8: mov    DWORD PTR [rbx+0x18],0x0
    0x2008eaf: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2008eb4: mov    rdi,rax
    0x2008eb7: call   1eb2df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::GetCount() const@plt>
    0x2008ebc: mov    DWORD PTR [rsp+0xc],0x0
    0x2008ec4: lea    rdx,[rsp+0xc]
    0x2008ec9: mov    rdi,rbx
    0x2008ecc: mov    esi,eax
    0x2008ece: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2008ed3: add    rsp,0x10
    0x2008ed7: pop    rbx
    0x2008ed8: ret
    */
    xp2::unimplemented(0x2008ea0);
}

// XP2 pending 0x20096b0
const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::get() const {
    /* XP2 assembly
    0x20096b0: mov    rax,rdi
    0x20096b3: ret
    */
    xp2::unimplemented(0x20096b0);
}

// XP2 pending 0x20bd120
const int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>, &GameCore::Definitions::GetUnitDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x20bd120: push   rbp
    0x20bd121: push   rbx
    0x20bd122: push   rax
    0x20bd123: mov    ebp,esi
    0x20bd125: mov    rbx,rdi
    0x20bd128: test   ebp,ebp
    0x20bd12a: js     20bd149
    0x20bd12c: mov    rdi,rbx
    0x20bd12f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20bd134: cmp    eax,ebp
    0x20bd136: jle    20bd149
    0x20bd138: movsxd rsi,ebp
    0x20bd13b: mov    rdi,rbx
    0x20bd13e: add    rsp,0x8
    0x20bd142: pop    rbx
    0x20bd143: pop    rbp
    0x20bd144: jmp    1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20bd149: add    rbx,0x18
    0x20bd14d: mov    rax,rbx
    0x20bd150: add    rsp,0x8
    0x20bd154: pop    rbx
    0x20bd155: pop    rbp
    0x20bd156: ret
    */
    xp2::unimplemented(0x20bd120);
}

// XP2 pending 0x20a10d0
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void">>::IndexList(const int & init) {
    /* XP2 assembly
    0x20a10d0: push   r14
    0x20a10d2: push   rbx
    0x20a10d3: push   rax
    0x20a10d4: mov    r14,rsi
    0x20a10d7: mov    rbx,rdi
    0x20a10da: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x20a10df: mov    rdi,rbx
    0x20a10e2: mov    rsi,r14
    0x20a10e5: call   1e25c40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void>::Reset(int const&)@plt>
    0x20a10ea: add    rsp,0x8
    0x20a10ee: pop    rbx
    0x20a10ef: pop    r14
    0x20a10f1: ret
    0x20a10f2: mov    r14,rax
    0x20a10f5: mov    rdi,rbx
    0x20a10f8: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x20a10fd: mov    rdi,r14
    0x20a1100: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20a10d0);
}

// XP2 pending 0x20a1120
int & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x20a1120: push   rbp
    0x20a1121: push   rbx
    0x20a1122: push   rax
    0x20a1123: mov    ebp,esi
    0x20a1125: mov    rbx,rdi
    0x20a1128: test   ebp,ebp
    0x20a112a: js     20a1149
    0x20a112c: mov    rdi,rbx
    0x20a112f: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x20a1134: cmp    eax,ebp
    0x20a1136: jle    20a1149
    0x20a1138: movsxd rsi,ebp
    0x20a113b: mov    rdi,rbx
    0x20a113e: add    rsp,0x8
    0x20a1142: pop    rbx
    0x20a1143: pop    rbp
    0x20a1144: jmp    1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x20a1149: add    rbx,0x18
    0x20a114d: mov    rax,rbx
    0x20a1150: add    rsp,0x8
    0x20a1154: pop    rbx
    0x20a1155: pop    rbp
    0x20a1156: ret
    */
    xp2::unimplemented(0x20a1120);
}

// XP2 pending 0x20a1170
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void">>::begin() {
    /* XP2 assembly
    0x20a1170: jmp    1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    xp2::unimplemented(0x20a1170);
}

// XP2 pending 0x20a1180
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void">>::end() {
    /* XP2 assembly
    0x20a1180: jmp    1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    */
    xp2::unimplemented(0x20a1180);
}

// XP2 pending 0x20a1190
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x20a1190: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x20a1190);
}

// XP2 pending 0x20a2f20
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>, &GameCore::Definitions::GetUnitPromotionClassDefinitions, void">>::Reset(const int & value) {
    /* XP2 assembly
    0x20a2f20: push   r14
    0x20a2f22: push   rbx
    0x20a2f23: push   rax
    0x20a2f24: mov    r14,rsi
    0x20a2f27: mov    rbx,rdi
    0x20a2f2a: mov    eax,DWORD PTR [r14]
    0x20a2f2d: mov    DWORD PTR [rbx+0x18],eax
    0x20a2f30: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x20a2f35: mov    rdi,rax
    0x20a2f38: call   1f36d50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::GetCount() const@plt>
    0x20a2f3d: mov    rdi,rbx
    0x20a2f40: mov    esi,eax
    0x20a2f42: mov    rdx,r14
    0x20a2f45: add    rsp,0x8
    0x20a2f49: pop    rbx
    0x20a2f4a: pop    r14
    0x20a2f4c: jmp    1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    */
    xp2::unimplemented(0x20a2f20);
}

// XP2 pending 0x2129a30
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x2129a30: jmp    1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2129a30);
}

// XP2 pending 0x2129a60
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x2129a60: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2129a60);
}

// XP2 pending 0x212cfc0
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::IndexList(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &&) {
    /* XP2 assembly
    0x212cfc0: push   r14
    0x212cfc2: push   rbx
    0x212cfc3: push   rax
    0x212cfc4: mov    rbx,rsi
    0x212cfc7: mov    r14,rdi
    0x212cfca: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x212cfcf: mov    eax,DWORD PTR [rbx+0x18]
    0x212cfd2: mov    DWORD PTR [r14+0x18],eax
    0x212cfd6: add    rsp,0x8
    0x212cfda: pop    rbx
    0x212cfdb: pop    r14
    0x212cfdd: ret
    */
    xp2::unimplemented(0x212cfc0);
}

// XP2 pending 0x2134160
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::IndexList(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &) {
    /* XP2 assembly
    0x2134160: push   r14
    0x2134162: push   rbx
    0x2134163: push   rax
    0x2134164: mov    rbx,rsi
    0x2134167: mov    r14,rdi
    0x213416a: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x213416f: mov    eax,DWORD PTR [rbx+0x18]
    0x2134172: mov    DWORD PTR [r14+0x18],eax
    0x2134176: add    rsp,0x8
    0x213417a: pop    rbx
    0x213417b: pop    r14
    0x213417d: ret
    */
    xp2::unimplemented(0x2134160);
}

// XP2 pending 0x2194a20
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::Reset(const int & value) {
    /* XP2 assembly
    0x2194a20: push   r14
    0x2194a22: push   rbx
    0x2194a23: push   rax
    0x2194a24: mov    r14,rsi
    0x2194a27: mov    rbx,rdi
    0x2194a2a: mov    eax,DWORD PTR [r14]
    0x2194a2d: mov    DWORD PTR [rbx+0x18],eax
    0x2194a30: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2194a35: mov    rdi,rax
    0x2194a38: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2194a3d: mov    rdi,rbx
    0x2194a40: mov    esi,eax
    0x2194a42: mov    rdx,r14
    0x2194a45: add    rsp,0x8
    0x2194a49: pop    rbx
    0x2194a4a: pop    r14
    0x2194a4c: jmp    1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    */
    xp2::unimplemented(0x2194a20);
}

// XP2 pending 0x2194ee0
const xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::get() const {
    /* XP2 assembly
    0x2194ee0: mov    rax,rdi
    0x2194ee3: ret
    */
    xp2::unimplemented(0x2194ee0);
}

// XP2 pending 0x2194fa0
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x2194fa0: jmp    1efe8e0 <std::__1::enable_if<std::is_arithmetic<int>::value||std::is_same<int, FixedPointT<8u> >::value, void>::type GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::DoReset<int>()@plt>
    */
    xp2::unimplemented(0x2194fa0);
}

// XP2 pending 0x2195000
xp2::Type<"std::__1::enable_if_t<std::is_arithmetic<int>::value || std::is_same<int, FixedPoint>::value, void>"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::DoReset(xp2::Specialization<"int">) {
    /* XP2 assembly
    0x2195000: push   rbx
    0x2195001: sub    rsp,0x10
    0x2195005: mov    rbx,rdi
    0x2195008: mov    DWORD PTR [rbx+0x18],0x0
    0x219500f: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2195014: mov    rdi,rax
    0x2195017: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x219501c: mov    DWORD PTR [rsp+0xc],0x0
    0x2195024: lea    rdx,[rsp+0xc]
    0x2195029: mov    rdi,rbx
    0x219502c: mov    esi,eax
    0x219502e: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2195033: add    rsp,0x10
    0x2195037: pop    rbx
    0x2195038: ret
    */
    xp2::unimplemented(0x2195000);
}

// XP2 pending 0x2195040
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::edit() {
    /* XP2 assembly
    0x2195040: mov    rax,rdi
    0x2195043: ret
    */
    xp2::unimplemented(0x2195040);
}

// XP2 pending 0x2195310
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::operator=(IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &&) {
    /* XP2 assembly
    0x2195310: push   r14
    0x2195312: push   rbx
    0x2195313: push   rax
    0x2195314: mov    r14,rsi
    0x2195317: mov    rbx,rdi
    0x219531a: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x219531f: mov    eax,DWORD PTR [r14+0x18]
    0x2195323: mov    DWORD PTR [rbx+0x18],eax
    0x2195326: mov    rax,rbx
    0x2195329: add    rsp,0x8
    0x219532d: pop    rbx
    0x219532e: pop    r14
    0x2195330: ret
    */
    xp2::unimplemented(0x2195310);
}

// XP2 pending 0x289a1a0
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::begin() {
    /* XP2 assembly
    0x289a1a0: jmp    1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    xp2::unimplemented(0x289a1a0);
}

// XP2 pending 0x289a1b0
xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >::iterator"> IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::end() {
    /* XP2 assembly
    0x289a1b0: jmp    1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    */
    xp2::unimplemented(0x289a1b0);
}

// XP2 pending 0x28b2d70
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> & IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::operator=(const IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">> &) {
    /* XP2 assembly
    0x28b2d70: push   r14
    0x28b2d72: push   rbx
    0x28b2d73: push   rax
    0x28b2d74: mov    r14,rsi
    0x28b2d77: mov    rbx,rdi
    0x28b2d7a: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x28b2d7f: mov    eax,DWORD PTR [r14+0x18]
    0x28b2d83: mov    DWORD PTR [rbx+0x18],eax
    0x28b2d86: mov    rax,rbx
    0x28b2d89: add    rsp,0x8
    0x28b2d8d: pop    rbx
    0x28b2d8e: pop    r14
    0x28b2d90: ret
    */
    xp2::unimplemented(0x28b2d70);
}

// XP2 pending 0x2920e40
IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::IndexList(const int & init) {
    /* XP2 assembly
    0x2920e40: push   r14
    0x2920e42: push   rbx
    0x2920e43: push   rax
    0x2920e44: mov    r14,rsi
    0x2920e47: mov    rbx,rdi
    0x2920e4a: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2920e4f: mov    rdi,rbx
    0x2920e52: mov    rsi,r14
    0x2920e55: call   1e72790 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset(int const&)@plt>
    0x2920e5a: add    rsp,0x8
    0x2920e5e: pop    rbx
    0x2920e5f: pop    r14
    0x2920e61: ret
    0x2920e62: mov    r14,rax
    0x2920e65: mov    rdi,rbx
    0x2920e68: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2920e6d: mov    rdi,r14
    0x2920e70: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2920e40);
}

// XP2 pending 0x2dd8c80
void IndexList<xp2::Type<"int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void">>::Initialize(const int & init) {
    /* XP2 assembly
    0x2dd8c80: jmp    1e72790 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset(int const&)@plt>
    */
    xp2::unimplemented(0x2dd8c80);
}

// XP2 pending 0x26a8240
const xp2::Type<"std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >"> & IndexList<xp2::Type<"std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void">>::operator[](int i) const {
    /* XP2 assembly
    0x26a8240: push   rbp
    0x26a8241: push   rbx
    0x26a8242: push   rax
    0x26a8243: mov    ebp,esi
    0x26a8245: mov    rbx,rdi
    0x26a8248: test   ebp,ebp
    0x26a824a: js     26a8269
    0x26a824c: mov    rdi,rbx
    0x26a824f: call   1faa170 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26a8254: cmp    eax,ebp
    0x26a8256: jle    26a8269
    0x26a8258: movsxd rsi,ebp
    0x26a825b: mov    rdi,rbx
    0x26a825e: add    rsp,0x8
    0x26a8262: pop    rbx
    0x26a8263: pop    rbp
    0x26a8264: jmp    1e64200 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x26a8269: add    rbx,0x18
    0x26a826d: mov    rax,rbx
    0x26a8270: add    rsp,0x8
    0x26a8274: pop    rbx
    0x26a8275: pop    rbp
    0x26a8276: ret
    */
    xp2::unimplemented(0x26a8240);
}

// XP2 pending 0x26a8320
xp2::Type<"std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >"> & IndexList<xp2::Type<"std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x26a8320: push   rbp
    0x26a8321: push   rbx
    0x26a8322: push   rax
    0x26a8323: mov    ebp,esi
    0x26a8325: mov    rbx,rdi
    0x26a8328: test   ebp,ebp
    0x26a832a: js     26a8349
    0x26a832c: mov    rdi,rbx
    0x26a832f: call   1faa170 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26a8334: cmp    eax,ebp
    0x26a8336: jle    26a8349
    0x26a8338: movsxd rsi,ebp
    0x26a833b: mov    rdi,rbx
    0x26a833e: add    rsp,0x8
    0x26a8342: pop    rbx
    0x26a8343: pop    rbp
    0x26a8344: jmp    1f3a670 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26a8349: add    rbx,0x18
    0x26a834d: mov    rax,rbx
    0x26a8350: add    rsp,0x8
    0x26a8354: pop    rbx
    0x26a8355: pop    rbp
    0x26a8356: ret
    */
    xp2::unimplemented(0x26a8320);
}

// XP2 pending 0x26a8410
IndexList<xp2::Type<"std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x26a8410: push   rbx
    0x26a8411: mov    rbx,rdi
    0x26a8414: call   1e8c5e0 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26a8419: mov    QWORD PTR [rbx+0x18],0x0
    0x26a8421: pop    rbx
    0x26a8422: ret
    */
    xp2::unimplemented(0x26a8410);
}

// XP2 pending 0x26a8430
IndexList<xp2::Type<"std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x26a8430: push   rbx
    0x26a8431: mov    rbx,rdi
    0x26a8434: mov    rdi,QWORD PTR [rbx+0x18]
    0x26a8438: mov    QWORD PTR [rbx+0x18],0x0
    0x26a8440: test   rdi,rdi
    0x26a8443: je     26a844b
    0x26a8445: mov    rax,QWORD PTR [rdi]
    0x26a8448: call   QWORD PTR [rax+0x8]
    0x26a844b: mov    rdi,rbx
    0x26a844e: pop    rbx
    0x26a844f: jmp    1e9ea20 <Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26a8430);
}

// XP2 pending 0x26a8bc0
xp2::Type<"Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void">>::edit() {
    /* XP2 assembly
    0x26a8bc0: mov    rax,rdi
    0x26a8bc3: ret
    */
    xp2::unimplemented(0x26a8bc0);
}

// XP2 pending 0x26a8bf0
void IndexList<xp2::Type<"std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void">>::Reset() {
    /* XP2 assembly
    0x26a8bf0: jmp    1e62610 <std::__1::enable_if<((!std::is_arithmetic<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > >::value)&&(!std::is_same<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, FixedPointT<8u> >::value))&&std::is_class<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > >::value, void>::type GameCore::IndexList<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void>::DoReset<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> > >()@plt>
    */
    xp2::unimplemented(0x26a8bf0);
}

// XP2 pending 0x26a8c00
const xp2::Type<"Types::Vector<std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"std::__1::unique_ptr<GameCore::Quests::Logic::BaseQuest, std::__1::default_delete<GameCore::Quests::Logic::BaseQuest> >, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>, &GameCore::Definitions::GetQuestDefinitions, void">>::get() const {
    /* XP2 assembly
    0x26a8c00: mov    rax,rdi
    0x26a8c03: ret
    */
    xp2::unimplemented(0x26a8c00);
}

// XP2 pending 0x26b7680
IndexList<xp2::Type<"unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x26b7680: jmp    1e5b450 <Types::Vector<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x26b7680);
}

// XP2 pending 0x26b7690
IndexList<xp2::Type<"unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x26b7690: jmp    1e7d7d0 <Types::Vector<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26b7690);
}

// XP2 pending 0x26b85a0
xp2::Type<"unsigned int (*&)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &)"> IndexList<xp2::Type<"unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x26b85a0: push   rbp
    0x26b85a1: push   rbx
    0x26b85a2: push   rax
    0x26b85a3: mov    ebp,esi
    0x26b85a5: mov    rbx,rdi
    0x26b85a8: test   ebp,ebp
    0x26b85aa: js     26b85c9
    0x26b85ac: mov    rdi,rbx
    0x26b85af: call   1f48880 <Types::Vector<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b85b4: cmp    eax,ebp
    0x26b85b6: jle    26b85c9
    0x26b85b8: movsxd rsi,ebp
    0x26b85bb: mov    rdi,rbx
    0x26b85be: add    rsp,0x8
    0x26b85c2: pop    rbx
    0x26b85c3: pop    rbp
    0x26b85c4: jmp    1e5df70 <Types::Vector<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b85c9: add    rbx,0x18
    0x26b85cd: mov    rax,rbx
    0x26b85d0: add    rsp,0x8
    0x26b85d4: pop    rbx
    0x26b85d5: pop    rbp
    0x26b85d6: ret
    */
    xp2::unimplemented(0x26b85a0);
}

// XP2 pending 0x26b8a00
void IndexList<xp2::Type<"unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::Reset(xp2::Type<"unsigned int (*const &)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &)"> value) {
    /* XP2 assembly
    0x26b8a00: push   r14
    0x26b8a02: push   rbx
    0x26b8a03: push   rax
    0x26b8a04: mov    r14,rsi
    0x26b8a07: mov    rbx,rdi
    0x26b8a0a: mov    rax,QWORD PTR [r14]
    0x26b8a0d: mov    QWORD PTR [rbx+0x18],rax
    0x26b8a11: call   1f85070 <GameCore::Definitions::GetNodeDefinitionDefinitions()@plt>
    0x26b8a16: mov    rdi,rax
    0x26b8a19: call   1e3d040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::GetCount() const@plt>
    0x26b8a1e: mov    rdi,rbx
    0x26b8a21: mov    esi,eax
    0x26b8a23: mov    rdx,r14
    0x26b8a26: add    rsp,0x8
    0x26b8a2a: pop    rbx
    0x26b8a2b: pop    r14
    0x26b8a2d: jmp    1f6b260 <Types::Vector<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&), Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, unsigned int (* const&)(GameCore::AI::BehaviorTree::ACTION_STATE&, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::DecisionState&))@plt>
    */
    xp2::unimplemented(0x26b8a00);
}

// XP2 pending 0x26b7720
IndexList<xp2::Type<"unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x26b7720: jmp    1f28690 <Types::Vector<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x26b7720);
}

// XP2 pending 0x26b7730
IndexList<xp2::Type<"unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x26b7730: jmp    1f45030 <Types::Vector<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26b7730);
}

// XP2 pending 0x26b8560
xp2::Type<"unsigned int (*&)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &)"> IndexList<xp2::Type<"unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x26b8560: push   rbp
    0x26b8561: push   rbx
    0x26b8562: push   rax
    0x26b8563: mov    ebp,esi
    0x26b8565: mov    rbx,rdi
    0x26b8568: test   ebp,ebp
    0x26b856a: js     26b8589
    0x26b856c: mov    rdi,rbx
    0x26b856f: call   1e90430 <Types::Vector<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b8574: cmp    eax,ebp
    0x26b8576: jle    26b8589
    0x26b8578: movsxd rsi,ebp
    0x26b857b: mov    rdi,rbx
    0x26b857e: add    rsp,0x8
    0x26b8582: pop    rbx
    0x26b8583: pop    rbp
    0x26b8584: jmp    1dfe470 <Types::Vector<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b8589: add    rbx,0x18
    0x26b858d: mov    rax,rbx
    0x26b8590: add    rsp,0x8
    0x26b8594: pop    rbx
    0x26b8595: pop    rbp
    0x26b8596: ret
    */
    xp2::unimplemented(0x26b8560);
}

// XP2 pending 0x26b8b00
void IndexList<xp2::Type<"unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::Reset(xp2::Type<"unsigned int (*const &)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &)"> value) {
    /* XP2 assembly
    0x26b8b00: push   r14
    0x26b8b02: push   rbx
    0x26b8b03: push   rax
    0x26b8b04: mov    r14,rsi
    0x26b8b07: mov    rbx,rdi
    0x26b8b0a: mov    rax,QWORD PTR [r14]
    0x26b8b0d: mov    QWORD PTR [rbx+0x18],rax
    0x26b8b11: call   1f85070 <GameCore::Definitions::GetNodeDefinitionDefinitions()@plt>
    0x26b8b16: mov    rdi,rax
    0x26b8b19: call   1e3d040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::GetCount() const@plt>
    0x26b8b1e: mov    rdi,rbx
    0x26b8b21: mov    esi,eax
    0x26b8b23: mov    rdx,r14
    0x26b8b26: add    rsp,0x8
    0x26b8b2a: pop    rbx
    0x26b8b2b: pop    r14
    0x26b8b2d: jmp    1f76b90 <Types::Vector<unsigned int (*)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&), Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, unsigned int (* const&)(unsigned int, GameCore::AI::BehaviorTree::DecisionState const&))@plt>
    */
    xp2::unimplemented(0x26b8b00);
}

// XP2 pending 0x26b8b80
const xp2::Type<"Types::Vector<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), Types::LinearAlloc::Default<1, 0> >"> & IndexList<xp2::Type<"unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::get() const {
    /* XP2 assembly
    0x26b8b80: mov    rax,rdi
    0x26b8b83: ret
    */
    xp2::unimplemented(0x26b8b80);
}

// XP2 pending 0x26b7700
IndexList<xp2::Type<"void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::IndexList() {
    /* XP2 assembly
    0x26b7700: jmp    1ecbdc0 <Types::Vector<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x26b7700);
}

// XP2 pending 0x26b7710
IndexList<xp2::Type<"void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::~IndexList() {
    /* XP2 assembly
    0x26b7710: jmp    1f26cb0 <Types::Vector<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26b7710);
}

// XP2 pending 0x26b83c0
xp2::Type<"void (*&)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &)"> IndexList<xp2::Type<"void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::operator[](int i) {
    /* XP2 assembly
    0x26b83c0: push   rbp
    0x26b83c1: push   rbx
    0x26b83c2: push   rax
    0x26b83c3: mov    ebp,esi
    0x26b83c5: mov    rbx,rdi
    0x26b83c8: test   ebp,ebp
    0x26b83ca: js     26b83e9
    0x26b83cc: mov    rdi,rbx
    0x26b83cf: call   1f67ca0 <Types::Vector<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b83d4: cmp    eax,ebp
    0x26b83d6: jle    26b83e9
    0x26b83d8: movsxd rsi,ebp
    0x26b83db: mov    rdi,rbx
    0x26b83de: add    rsp,0x8
    0x26b83e2: pop    rbx
    0x26b83e3: pop    rbp
    0x26b83e4: jmp    1ec7300 <Types::Vector<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26b83e9: add    rbx,0x18
    0x26b83ed: mov    rax,rbx
    0x26b83f0: add    rsp,0x8
    0x26b83f4: pop    rbx
    0x26b83f5: pop    rbp
    0x26b83f6: ret
    */
    xp2::unimplemented(0x26b83c0);
}

// XP2 pending 0x26b8ac0
void IndexList<xp2::Type<"void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void">>::Reset(xp2::Type<"void (*const &)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &)"> value) {
    /* XP2 assembly
    0x26b8ac0: push   r14
    0x26b8ac2: push   rbx
    0x26b8ac3: push   rax
    0x26b8ac4: mov    r14,rsi
    0x26b8ac7: mov    rbx,rdi
    0x26b8aca: mov    rax,QWORD PTR [r14]
    0x26b8acd: mov    QWORD PTR [rbx+0x18],rax
    0x26b8ad1: call   1f85070 <GameCore::Definitions::GetNodeDefinitionDefinitions()@plt>
    0x26b8ad6: mov    rdi,rax
    0x26b8ad9: call   1e3d040 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::GetCount() const@plt>
    0x26b8ade: mov    rdi,rbx
    0x26b8ae1: mov    esi,eax
    0x26b8ae3: mov    rdx,r14
    0x26b8ae6: add    rsp,0x8
    0x26b8aea: pop    rbx
    0x26b8aeb: pop    r14
    0x26b8aed: jmp    1ed2b10 <Types::Vector<void (*)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&), Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, void (* const&)(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&))@plt>
    */
    xp2::unimplemented(0x26b8ac0);
}

} // namespace GameCore
