// XP2 GameCore::Definition::DefinitionReferenceCollection
// Original specialization sites, retained for comparison with the shared template.

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x28331f0
// template std::uint32_t DefinitionReferenceCollection<BarbarianTribeName>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::At(unsigned int) const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2833200
// template const BarbarianTribeName* DefinitionReferenceCollection<BarbarianTribeName>::At(std::uint32_t) const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x1fcca00
// template std::uint32_t DefinitionReferenceCollection<Boost>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::DefinitionReferenceCollection()
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2279970
// template DefinitionReferenceCollection<Boost>::DefinitionReferenceCollection();

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>&&)
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2288030
// template DefinitionReferenceCollection<Boost>& DefinitionReferenceCollection<Boost>::operator=(DefinitionReferenceCollection<Boost>&&) noexcept;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x21d5330
// template std::uint32_t DefinitionReferenceCollection<Building>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2278eb0
// template DefinitionReferenceCollection<Building>::DefinitionReferenceCollection();

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x21d5260
// template std::uint32_t DefinitionReferenceCollection<Building_GreatWork>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::At(unsigned int) const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2869c20
// template const Building_GreatWork* DefinitionReferenceCollection<Building_GreatWork>::At(std::uint32_t) const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq>::DefinitionReferenceCollection()
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x22799c0
// template DefinitionReferenceCollection<CivicPrereq>::DefinitionReferenceCollection();

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq>&&)
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x22891b0
// template DefinitionReferenceCollection<CivicPrereq>& DefinitionReferenceCollection<CivicPrereq>::operator=(DefinitionReferenceCollection<CivicPrereq>&&) noexcept;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x29b36e0
// template std::uint32_t DefinitionReferenceCollection<CivilizationCitizenName>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName>::At(unsigned int) const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x29b36f0
// template const CivilizationCitizenName* DefinitionReferenceCollection<CivilizationCitizenName>::At(std::uint32_t) const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::DefinitionReferenceCollection()
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2279980
// template DefinitionReferenceCollection<District>::DefinitionReferenceCollection();

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x272e8f0
// template std::uint32_t DefinitionReferenceCollection<EmergencyBuff>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2939110
// template std::uint32_t DefinitionReferenceCollection<EmergencyReward>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::Contains(GameCore::Definition::Feature const*) const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x26d1540
// template bool DefinitionReferenceCollection<Feature>::Contains(const Feature*) const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2a3e270
// template std::uint32_t DefinitionReferenceCollection<Feature>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x285f840
// template std::uint32_t DefinitionReferenceCollection<Feature_Remove>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>::GetCount() const
// src/c6/deploy_operations/deploy_operations.cpp
// // Linux XP2 RVA 0x294ad60
// Hash UnitMovements::GetCount() const {
//     return static_cast<Hash>(rows.size());
// }

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>::At(unsigned int) const
// src/c6/deploy_operations/deploy_operations.cpp
// // Linux XP2 RVA 0x294ad70
// const Movement* UnitMovements::At(Hash index) const {
//     return index < rows.size() ? &rows[index] : nullptr;
// }

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2965200
// template std::uint32_t DefinitionReferenceCollection<GameSpeed_Turn>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>::At(unsigned int) const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2965210
// template const GameSpeed_Turn* DefinitionReferenceCollection<GameSpeed_Turn>::At(std::uint32_t) const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2b07a40
// template std::uint32_t DefinitionReferenceCollection<GoodyHutSubType>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType>::At(unsigned int) const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2b07a50
// template const GoodyHutSubType* DefinitionReferenceCollection<GoodyHutSubType>::At(std::uint32_t) const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::DefinitionReferenceCollection()
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2279990
// template DefinitionReferenceCollection<Government>::DefinitionReferenceCollection();

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2a81750
// template std::uint32_t DefinitionReferenceCollection<Government_SlotCount>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x203b8c0
// template std::uint32_t DefinitionReferenceCollection<GreatWork>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>::DefinitionReferenceCollection()
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2280a60
// template DefinitionReferenceCollection<Improvement>::DefinitionReferenceCollection();

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2a3e0b0
// template std::uint32_t DefinitionReferenceCollection<Improvement_InvalidAdjacentFeature>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::DefinitionReferenceCollection()
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x22799a0
// template DefinitionReferenceCollection<Improvement_Tourism>::DefinitionReferenceCollection();

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2a3e1d0
// template std::uint32_t DefinitionReferenceCollection<Improvement_ValidAdjacentResource>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2a3e090
// template std::uint32_t DefinitionReferenceCollection<Improvement_ValidAdjacentTerrain>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2daa700
// template std::uint32_t DefinitionReferenceCollection<Improvement_ValidBuildUnit>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2a3e120
// template std::uint32_t DefinitionReferenceCollection<Improvement_ValidResource>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::DefinitionReferenceCollection()
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x22799b0
// template DefinitionReferenceCollection<Policy>::DefinitionReferenceCollection();

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::DefinitionReferenceCollection()
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x227acf0
// template DefinitionReferenceCollection<Project>::DefinitionReferenceCollection();

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x29749a0
// template std::uint32_t DefinitionReferenceCollection<RandomEvent_Terrain>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x21d5570
// template std::uint32_t DefinitionReferenceCollection<Resource_Harvest>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::At(unsigned int) const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2bcd390
// template const Resource_Harvest* DefinitionReferenceCollection<Resource_Harvest>::At(std::uint32_t) const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::DefinitionReferenceCollection()
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x22799d0
// template DefinitionReferenceCollection<StartingCivic>::DefinitionReferenceCollection();

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::DefinitionReferenceCollection()
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2280a70
// template DefinitionReferenceCollection<TechnologyPrereq>::DefinitionReferenceCollection();

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::Contains(GameCore::Definition::Terrain const*) const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2a3e0e0
// template bool DefinitionReferenceCollection<Terrain>::Contains(const Terrain*) const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2a3e2b0
// template std::uint32_t DefinitionReferenceCollection<Terrain>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2a4f7a0
// template std::uint32_t DefinitionReferenceCollection<TerrainClass>::GetCount() const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::At(unsigned int) const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2a4f7b0
// template const TerrainClass* DefinitionReferenceCollection<TerrainClass>::At(std::uint32_t) const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::Contains(GameCore::Definition::Trait const*) const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2425a10
// template bool DefinitionReferenceCollection<Trait>::Contains(const Trait*) const;

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2278f20
// template DefinitionReferenceCollection<Unit>::DefinitionReferenceCollection();

// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::GetCount() const
// src/GameCore/Definition/collection_storage.cpp
// // Linux XP2 RVA 0x2bf54e0
// template std::uint32_t DefinitionReferenceCollection<UnitReplace>::GetCount() const;

#include "GameCore/Definition/specializations/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

// XP2 pending 0x227ac70
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227ac70: xorps  xmm0,xmm0
    0x227ac73: movups XMMWORD PTR [rdi],xmm0
    0x227ac76: mov    QWORD PTR [rdi+0x10],0x0
    0x227ac7e: ret
    */
    xp2::unimplemented(0x227ac70);
}

// XP2 pending 0x227af30
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227af30: jmp    1f01780 <std::__1::__vector_base<GameCore::Definition::Adjacent_AppealYieldChange const*, std::__1::allocator<GameCore::Definition::Adjacent_AppealYieldChange const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227af30);
}

// XP2 pending 0x228d260
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">>::push_back(const GameCore::Definition::Adjacent_AppealYieldChange * ref) {
    /* XP2 assembly
    0x228d260: push   rax
    0x228d261: mov    QWORD PTR [rsp],rsi
    0x228d265: mov    rax,QWORD PTR [rdi+0x8]
    0x228d269: cmp    rax,QWORD PTR [rdi+0x10]
    0x228d26d: jae    228d27d
    0x228d26f: mov    rcx,QWORD PTR [rsp]
    0x228d273: mov    QWORD PTR [rax],rcx
    0x228d276: add    QWORD PTR [rdi+0x8],0x8
    0x228d27b: pop    rax
    0x228d27c: ret
    0x228d27d: mov    rsi,rsp
    0x228d280: call   1e9f980 <void std::__1::vector<GameCore::Definition::Adjacent_AppealYieldChange const*, std::__1::allocator<GameCore::Definition::Adjacent_AppealYieldChange const*> >::__emplace_back_slow_path<GameCore::Definition::Adjacent_AppealYieldChange const*>(GameCore::Definition::Adjacent_AppealYieldChange const*&&)@plt>
    0x228d285: pop    rax
    0x228d286: ret
    */
    xp2::unimplemented(0x228d260);
}

// XP2 pending 0x228d4e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">> && rhs) {
    /* XP2 assembly
    0x228d4e0: push   rbx
    0x228d4e1: mov    rbx,rdi
    0x228d4e4: cmp    rbx,rsi
    0x228d4e7: je     228d4f1
    0x228d4e9: mov    rdi,rbx
    0x228d4ec: call   1eefc10 <std::__1::vector<GameCore::Definition::Adjacent_AppealYieldChange const*, std::__1::allocator<GameCore::Definition::Adjacent_AppealYieldChange const*> >::__move_assign(std::__1::vector<GameCore::Definition::Adjacent_AppealYieldChange const*, std::__1::allocator<GameCore::Definition::Adjacent_AppealYieldChange const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228d4f1: mov    rax,rbx
    0x228d4f4: pop    rbx
    0x228d4f5: ret
    */
    xp2::unimplemented(0x228d4e0);
}

// XP2 pending 0x2bf6af0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">>::begin() const {
    /* XP2 assembly
    0x2bf6af0: mov    rax,QWORD PTR [rdi]
    0x2bf6af3: ret
    */
    xp2::unimplemented(0x2bf6af0);
}

// XP2 pending 0x2bf6b00
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Adjacent_AppealYieldChange">>::end() const {
    /* XP2 assembly
    0x2bf6b00: mov    rax,QWORD PTR [rdi+0x8]
    0x2bf6b04: ret
    */
    xp2::unimplemented(0x2bf6b00);
}

// XP2 pending 0x2278150
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Agenda">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278150: xorps  xmm0,xmm0
    0x2278153: movups XMMWORD PTR [rdi],xmm0
    0x2278156: mov    QWORD PTR [rdi+0x10],0x0
    0x227815e: ret
    */
    xp2::unimplemented(0x2278150);
}

// XP2 pending 0x2278220
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Agenda">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278220: jmp    1f86d90 <std::__1::__vector_base<GameCore::Definition::Agenda const*, std::__1::allocator<GameCore::Definition::Agenda const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2278220);
}

// XP2 pending 0x22822a0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Agenda">>::push_back(const GameCore::Definition::Agenda * ref) {
    /* XP2 assembly
    0x22822a0: push   rax
    0x22822a1: mov    QWORD PTR [rsp],rsi
    0x22822a5: mov    rax,QWORD PTR [rdi+0x8]
    0x22822a9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22822ad: jae    22822bd
    0x22822af: mov    rcx,QWORD PTR [rsp]
    0x22822b3: mov    QWORD PTR [rax],rcx
    0x22822b6: add    QWORD PTR [rdi+0x8],0x8
    0x22822bb: pop    rax
    0x22822bc: ret
    0x22822bd: mov    rsi,rsp
    0x22822c0: call   1fa1630 <void std::__1::vector<GameCore::Definition::Agenda const*, std::__1::allocator<GameCore::Definition::Agenda const*> >::__emplace_back_slow_path<GameCore::Definition::Agenda const*>(GameCore::Definition::Agenda const*&&)@plt>
    0x22822c5: pop    rax
    0x22822c6: ret
    */
    xp2::unimplemented(0x22822a0);
}

// XP2 pending 0x2282520
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Agenda">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Agenda">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Agenda">> && rhs) {
    /* XP2 assembly
    0x2282520: push   rbx
    0x2282521: mov    rbx,rdi
    0x2282524: cmp    rbx,rsi
    0x2282527: je     2282531
    0x2282529: mov    rdi,rbx
    0x228252c: call   1e78b20 <std::__1::vector<GameCore::Definition::Agenda const*, std::__1::allocator<GameCore::Definition::Agenda const*> >::__move_assign(std::__1::vector<GameCore::Definition::Agenda const*, std::__1::allocator<GameCore::Definition::Agenda const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2282531: mov    rax,rbx
    0x2282534: pop    rbx
    0x2282535: ret
    */
    xp2::unimplemented(0x2282520);
}

// XP2 pending 0x29fbb10
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Agenda">>::begin() const {
    /* XP2 assembly
    0x29fbb10: mov    rax,QWORD PTR [rdi]
    0x29fbb13: ret
    */
    xp2::unimplemented(0x29fbb10);
}

// XP2 pending 0x29fbb20
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Agenda">>::end() const {
    /* XP2 assembly
    0x29fbb20: mov    rax,QWORD PTR [rdi+0x8]
    0x29fbb24: ret
    */
    xp2::unimplemented(0x29fbb20);
}

// XP2 pending 0x227db20
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227db20: xorps  xmm0,xmm0
    0x227db23: movups XMMWORD PTR [rdi],xmm0
    0x227db26: mov    QWORD PTR [rdi+0x10],0x0
    0x227db2e: ret
    */
    xp2::unimplemented(0x227db20);
}

// XP2 pending 0x227dbd0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227dbd0: jmp    1f6c550 <std::__1::__vector_base<GameCore::Definition::AgendaPreferredLeader const*, std::__1::allocator<GameCore::Definition::AgendaPreferredLeader const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227dbd0);
}

// XP2 pending 0x2299460
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">>::push_back(const GameCore::Definition::AgendaPreferredLeader * ref) {
    /* XP2 assembly
    0x2299460: push   rax
    0x2299461: mov    QWORD PTR [rsp],rsi
    0x2299465: mov    rax,QWORD PTR [rdi+0x8]
    0x2299469: cmp    rax,QWORD PTR [rdi+0x10]
    0x229946d: jae    229947d
    0x229946f: mov    rcx,QWORD PTR [rsp]
    0x2299473: mov    QWORD PTR [rax],rcx
    0x2299476: add    QWORD PTR [rdi+0x8],0x8
    0x229947b: pop    rax
    0x229947c: ret
    0x229947d: mov    rsi,rsp
    0x2299480: call   1f8e540 <void std::__1::vector<GameCore::Definition::AgendaPreferredLeader const*, std::__1::allocator<GameCore::Definition::AgendaPreferredLeader const*> >::__emplace_back_slow_path<GameCore::Definition::AgendaPreferredLeader const*>(GameCore::Definition::AgendaPreferredLeader const*&&)@plt>
    0x2299485: pop    rax
    0x2299486: ret
    */
    xp2::unimplemented(0x2299460);
}

// XP2 pending 0x22996e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">> && rhs) {
    /* XP2 assembly
    0x22996e0: push   rbx
    0x22996e1: mov    rbx,rdi
    0x22996e4: cmp    rbx,rsi
    0x22996e7: je     22996f1
    0x22996e9: mov    rdi,rbx
    0x22996ec: call   1f014b0 <std::__1::vector<GameCore::Definition::AgendaPreferredLeader const*, std::__1::allocator<GameCore::Definition::AgendaPreferredLeader const*> >::__move_assign(std::__1::vector<GameCore::Definition::AgendaPreferredLeader const*, std::__1::allocator<GameCore::Definition::AgendaPreferredLeader const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22996f1: mov    rax,rbx
    0x22996f4: pop    rbx
    0x22996f5: ret
    */
    xp2::unimplemented(0x22996e0);
}

// XP2 pending 0x29fbc50
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">>::begin() const {
    /* XP2 assembly
    0x29fbc50: mov    rax,QWORD PTR [rdi]
    0x29fbc53: ret
    */
    xp2::unimplemented(0x29fbc50);
}

// XP2 pending 0x29fbc60
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaPreferredLeader">>::end() const {
    /* XP2 assembly
    0x29fbc60: mov    rax,QWORD PTR [rdi+0x8]
    0x29fbc64: ret
    */
    xp2::unimplemented(0x29fbc60);
}

// XP2 pending 0x227f210
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaTag">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227f210: xorps  xmm0,xmm0
    0x227f213: movups XMMWORD PTR [rdi],xmm0
    0x227f216: mov    QWORD PTR [rdi+0x10],0x0
    0x227f21e: ret
    */
    xp2::unimplemented(0x227f210);
}

// XP2 pending 0x227f280
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaTag">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227f280: jmp    1f81f00 <std::__1::__vector_base<GameCore::Definition::AgendaTag const*, std::__1::allocator<GameCore::Definition::AgendaTag const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227f280);
}

// XP2 pending 0x229c2a0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaTag">>::push_back(const GameCore::Definition::AgendaTag * ref) {
    /* XP2 assembly
    0x229c2a0: push   rax
    0x229c2a1: mov    QWORD PTR [rsp],rsi
    0x229c2a5: mov    rax,QWORD PTR [rdi+0x8]
    0x229c2a9: cmp    rax,QWORD PTR [rdi+0x10]
    0x229c2ad: jae    229c2bd
    0x229c2af: mov    rcx,QWORD PTR [rsp]
    0x229c2b3: mov    QWORD PTR [rax],rcx
    0x229c2b6: add    QWORD PTR [rdi+0x8],0x8
    0x229c2bb: pop    rax
    0x229c2bc: ret
    0x229c2bd: mov    rsi,rsp
    0x229c2c0: call   1eba590 <void std::__1::vector<GameCore::Definition::AgendaTag const*, std::__1::allocator<GameCore::Definition::AgendaTag const*> >::__emplace_back_slow_path<GameCore::Definition::AgendaTag const*>(GameCore::Definition::AgendaTag const*&&)@plt>
    0x229c2c5: pop    rax
    0x229c2c6: ret
    */
    xp2::unimplemented(0x229c2a0);
}

// XP2 pending 0x229c520
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaTag">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaTag">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaTag">> && rhs) {
    /* XP2 assembly
    0x229c520: push   rbx
    0x229c521: mov    rbx,rdi
    0x229c524: cmp    rbx,rsi
    0x229c527: je     229c531
    0x229c529: mov    rdi,rbx
    0x229c52c: call   1fa1b80 <std::__1::vector<GameCore::Definition::AgendaTag const*, std::__1::allocator<GameCore::Definition::AgendaTag const*> >::__move_assign(std::__1::vector<GameCore::Definition::AgendaTag const*, std::__1::allocator<GameCore::Definition::AgendaTag const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x229c531: mov    rax,rbx
    0x229c534: pop    rbx
    0x229c535: ret
    */
    xp2::unimplemented(0x229c520);
}

// XP2 pending 0x29fbae0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaTag">>::begin() const {
    /* XP2 assembly
    0x29fbae0: mov    rax,QWORD PTR [rdi]
    0x29fbae3: ret
    */
    xp2::unimplemented(0x29fbae0);
}

// XP2 pending 0x29fbaf0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AgendaTag">>::end() const {
    /* XP2 assembly
    0x29fbaf0: mov    rax,QWORD PTR [rdi+0x8]
    0x29fbaf4: ret
    */
    xp2::unimplemented(0x29fbaf0);
}

// XP2 pending 0x227ac90
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227ac90: xorps  xmm0,xmm0
    0x227ac93: movups XMMWORD PTR [rdi],xmm0
    0x227ac96: mov    QWORD PTR [rdi+0x10],0x0
    0x227ac9e: ret
    */
    xp2::unimplemented(0x227ac90);
}

// XP2 pending 0x227af10
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227af10: jmp    1f975d0 <std::__1::__vector_base<GameCore::Definition::AppealHousingChange const*, std::__1::allocator<GameCore::Definition::AppealHousingChange const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227af10);
}

// XP2 pending 0x228d950
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">>::push_back(const GameCore::Definition::AppealHousingChange * ref) {
    /* XP2 assembly
    0x228d950: push   rax
    0x228d951: mov    QWORD PTR [rsp],rsi
    0x228d955: mov    rax,QWORD PTR [rdi+0x8]
    0x228d959: cmp    rax,QWORD PTR [rdi+0x10]
    0x228d95d: jae    228d96d
    0x228d95f: mov    rcx,QWORD PTR [rsp]
    0x228d963: mov    QWORD PTR [rax],rcx
    0x228d966: add    QWORD PTR [rdi+0x8],0x8
    0x228d96b: pop    rax
    0x228d96c: ret
    0x228d96d: mov    rsi,rsp
    0x228d970: call   1f8be00 <void std::__1::vector<GameCore::Definition::AppealHousingChange const*, std::__1::allocator<GameCore::Definition::AppealHousingChange const*> >::__emplace_back_slow_path<GameCore::Definition::AppealHousingChange const*>(GameCore::Definition::AppealHousingChange const*&&)@plt>
    0x228d975: pop    rax
    0x228d976: ret
    */
    xp2::unimplemented(0x228d950);
}

// XP2 pending 0x228dbe0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">> && rhs) {
    /* XP2 assembly
    0x228dbe0: push   rbx
    0x228dbe1: mov    rbx,rdi
    0x228dbe4: cmp    rbx,rsi
    0x228dbe7: je     228dbf1
    0x228dbe9: mov    rdi,rbx
    0x228dbec: call   1f8a5a0 <std::__1::vector<GameCore::Definition::AppealHousingChange const*, std::__1::allocator<GameCore::Definition::AppealHousingChange const*> >::__move_assign(std::__1::vector<GameCore::Definition::AppealHousingChange const*, std::__1::allocator<GameCore::Definition::AppealHousingChange const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228dbf1: mov    rax,rbx
    0x228dbf4: pop    rbx
    0x228dbf5: ret
    */
    xp2::unimplemented(0x228dbe0);
}

// XP2 pending 0x288c6e0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">>::begin() const {
    /* XP2 assembly
    0x288c6e0: mov    rax,QWORD PTR [rdi]
    0x288c6e3: ret
    */
    xp2::unimplemented(0x288c6e0);
}

// XP2 pending 0x288c6f0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::AppealHousingChange">>::end() const {
    /* XP2 assembly
    0x288c6f0: mov    rax,QWORD PTR [rdi+0x8]
    0x288c6f4: ret
    */
    xp2::unimplemented(0x288c6f0);
}

// XP2 pending 0x2278770
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianAttackForce">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278770: xorps  xmm0,xmm0
    0x2278773: movups XMMWORD PTR [rdi],xmm0
    0x2278776: mov    QWORD PTR [rdi+0x10],0x0
    0x227877e: ret
    */
    xp2::unimplemented(0x2278770);
}

// XP2 pending 0x2278870
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianAttackForce">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278870: jmp    1e38bb0 <std::__1::__vector_base<GameCore::Definition::BarbarianAttackForce const*, std::__1::allocator<GameCore::Definition::BarbarianAttackForce const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2278870);
}

// XP2 pending 0x2283400
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianAttackForce">>::push_back(const GameCore::Definition::BarbarianAttackForce * ref) {
    /* XP2 assembly
    0x2283400: push   rax
    0x2283401: mov    QWORD PTR [rsp],rsi
    0x2283405: mov    rax,QWORD PTR [rdi+0x8]
    0x2283409: cmp    rax,QWORD PTR [rdi+0x10]
    0x228340d: jae    228341d
    0x228340f: mov    rcx,QWORD PTR [rsp]
    0x2283413: mov    QWORD PTR [rax],rcx
    0x2283416: add    QWORD PTR [rdi+0x8],0x8
    0x228341b: pop    rax
    0x228341c: ret
    0x228341d: mov    rsi,rsp
    0x2283420: call   1f71420 <void std::__1::vector<GameCore::Definition::BarbarianAttackForce const*, std::__1::allocator<GameCore::Definition::BarbarianAttackForce const*> >::__emplace_back_slow_path<GameCore::Definition::BarbarianAttackForce const*>(GameCore::Definition::BarbarianAttackForce const*&&)@plt>
    0x2283425: pop    rax
    0x2283426: ret
    */
    xp2::unimplemented(0x2283400);
}

// XP2 pending 0x2283680
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianAttackForce">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianAttackForce">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianAttackForce">> && rhs) {
    /* XP2 assembly
    0x2283680: push   rbx
    0x2283681: mov    rbx,rdi
    0x2283684: cmp    rbx,rsi
    0x2283687: je     2283691
    0x2283689: mov    rdi,rbx
    0x228368c: call   1e13640 <std::__1::vector<GameCore::Definition::BarbarianAttackForce const*, std::__1::allocator<GameCore::Definition::BarbarianAttackForce const*> >::__move_assign(std::__1::vector<GameCore::Definition::BarbarianAttackForce const*, std::__1::allocator<GameCore::Definition::BarbarianAttackForce const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2283691: mov    rax,rbx
    0x2283694: pop    rbx
    0x2283695: ret
    */
    xp2::unimplemented(0x2283680);
}

// XP2 pending 0x2829960
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianAttackForce">>::begin() const {
    /* XP2 assembly
    0x2829960: mov    rax,QWORD PTR [rdi]
    0x2829963: ret
    */
    xp2::unimplemented(0x2829960);
}

// XP2 pending 0x2829970
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianAttackForce">>::end() const {
    /* XP2 assembly
    0x2829970: mov    rax,QWORD PTR [rdi+0x8]
    0x2829974: ret
    */
    xp2::unimplemented(0x2829970);
}

// XP2 pending 0x2278780
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianTribeName">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278780: xorps  xmm0,xmm0
    0x2278783: movups XMMWORD PTR [rdi],xmm0
    0x2278786: mov    QWORD PTR [rdi+0x10],0x0
    0x227878e: ret
    */
    xp2::unimplemented(0x2278780);
}

// XP2 pending 0x2278860
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianTribeName">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278860: jmp    1e1f8b0 <std::__1::__vector_base<GameCore::Definition::BarbarianTribeName const*, std::__1::allocator<GameCore::Definition::BarbarianTribeName const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2278860);
}

// XP2 pending 0x2283800
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianTribeName">>::push_back(const GameCore::Definition::BarbarianTribeName * ref) {
    /* XP2 assembly
    0x2283800: push   rax
    0x2283801: mov    QWORD PTR [rsp],rsi
    0x2283805: mov    rax,QWORD PTR [rdi+0x8]
    0x2283809: cmp    rax,QWORD PTR [rdi+0x10]
    0x228380d: jae    228381d
    0x228380f: mov    rcx,QWORD PTR [rsp]
    0x2283813: mov    QWORD PTR [rax],rcx
    0x2283816: add    QWORD PTR [rdi+0x8],0x8
    0x228381b: pop    rax
    0x228381c: ret
    0x228381d: mov    rsi,rsp
    0x2283820: call   1faeaa0 <void std::__1::vector<GameCore::Definition::BarbarianTribeName const*, std::__1::allocator<GameCore::Definition::BarbarianTribeName const*> >::__emplace_back_slow_path<GameCore::Definition::BarbarianTribeName const*>(GameCore::Definition::BarbarianTribeName const*&&)@plt>
    0x2283825: pop    rax
    0x2283826: ret
    */
    xp2::unimplemented(0x2283800);
}

// XP2 pending 0x2283a90
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianTribeName">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianTribeName">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianTribeName">> && rhs) {
    /* XP2 assembly
    0x2283a90: push   rbx
    0x2283a91: mov    rbx,rdi
    0x2283a94: cmp    rbx,rsi
    0x2283a97: je     2283aa1
    0x2283a99: mov    rdi,rbx
    0x2283a9c: call   1fae180 <std::__1::vector<GameCore::Definition::BarbarianTribeName const*, std::__1::allocator<GameCore::Definition::BarbarianTribeName const*> >::__move_assign(std::__1::vector<GameCore::Definition::BarbarianTribeName const*, std::__1::allocator<GameCore::Definition::BarbarianTribeName const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2283aa1: mov    rax,rbx
    0x2283aa4: pop    rbx
    0x2283aa5: ret
    */
    xp2::unimplemented(0x2283a90);
}

// XP2 pending 0x2832fd0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianTribeName">>::begin() const {
    /* XP2 assembly
    0x2832fd0: mov    rax,QWORD PTR [rdi]
    0x2832fd3: ret
    */
    xp2::unimplemented(0x2832fd0);
}

// XP2 pending 0x2832fe0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BarbarianTribeName">>::end() const {
    /* XP2 assembly
    0x2832fe0: mov    rax,QWORD PTR [rdi+0x8]
    0x2832fe4: ret
    */
    xp2::unimplemented(0x2832fe0);
}

// XP2 pending 0x227b770
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b770: xorps  xmm0,xmm0
    0x227b773: movups XMMWORD PTR [rdi],xmm0
    0x227b776: mov    QWORD PTR [rdi+0x10],0x0
    0x227b77e: ret
    */
    xp2::unimplemented(0x227b770);
}

// XP2 pending 0x227b950
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b950: jmp    1e59f30 <std::__1::__vector_base<GameCore::Definition::BonusMinorStartingUnit const*, std::__1::allocator<GameCore::Definition::BonusMinorStartingUnit const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227b950);
}

// XP2 pending 0x2290cc0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">>::push_back(const GameCore::Definition::BonusMinorStartingUnit * ref) {
    /* XP2 assembly
    0x2290cc0: push   rax
    0x2290cc1: mov    QWORD PTR [rsp],rsi
    0x2290cc5: mov    rax,QWORD PTR [rdi+0x8]
    0x2290cc9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2290ccd: jae    2290cdd
    0x2290ccf: mov    rcx,QWORD PTR [rsp]
    0x2290cd3: mov    QWORD PTR [rax],rcx
    0x2290cd6: add    QWORD PTR [rdi+0x8],0x8
    0x2290cdb: pop    rax
    0x2290cdc: ret
    0x2290cdd: mov    rsi,rsp
    0x2290ce0: call   1e8c6f0 <void std::__1::vector<GameCore::Definition::BonusMinorStartingUnit const*, std::__1::allocator<GameCore::Definition::BonusMinorStartingUnit const*> >::__emplace_back_slow_path<GameCore::Definition::BonusMinorStartingUnit const*>(GameCore::Definition::BonusMinorStartingUnit const*&&)@plt>
    0x2290ce5: pop    rax
    0x2290ce6: ret
    */
    xp2::unimplemented(0x2290cc0);
}

// XP2 pending 0x2290f40
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">> && rhs) {
    /* XP2 assembly
    0x2290f40: push   rbx
    0x2290f41: mov    rbx,rdi
    0x2290f44: cmp    rbx,rsi
    0x2290f47: je     2290f51
    0x2290f49: mov    rdi,rbx
    0x2290f4c: call   1e67240 <std::__1::vector<GameCore::Definition::BonusMinorStartingUnit const*, std::__1::allocator<GameCore::Definition::BonusMinorStartingUnit const*> >::__move_assign(std::__1::vector<GameCore::Definition::BonusMinorStartingUnit const*, std::__1::allocator<GameCore::Definition::BonusMinorStartingUnit const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2290f51: mov    rax,rbx
    0x2290f54: pop    rbx
    0x2290f55: ret
    */
    xp2::unimplemented(0x2290f40);
}

// XP2 pending 0x2b2c3d0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">>::begin() const {
    /* XP2 assembly
    0x2b2c3d0: mov    rax,QWORD PTR [rdi]
    0x2b2c3d3: ret
    */
    xp2::unimplemented(0x2b2c3d0);
}

// XP2 pending 0x2b2c3e0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BonusMinorStartingUnit">>::end() const {
    /* XP2 assembly
    0x2b2c3e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2b2c3e4: ret
    */
    xp2::unimplemented(0x2b2c3e0);
}

// XP2 pending 0x1fcca10
const GameCore::Definition::Boost * DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Boost">>::At(uint32_t index) const {
    /* XP2 assembly
    0x1fcca10: mov    eax,esi
    0x1fcca12: mov    rcx,QWORD PTR [rdi+0x8]
    0x1fcca16: sub    rcx,QWORD PTR [rdi]
    0x1fcca19: sar    rcx,0x3
    0x1fcca1d: cmp    rcx,rax
    0x1fcca20: jbe    1fcca2a
    0x1fcca22: mov    rcx,QWORD PTR [rdi]
    0x1fcca25: mov    rax,QWORD PTR [rcx+rax*8]
    0x1fcca29: ret
    0x1fcca2a: xor    eax,eax
    0x1fcca2c: ret
    */
    xp2::unimplemented(0x1fcca10);
}

// XP2 pending 0x20dfd00
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Boost">>::begin() const {
    /* XP2 assembly
    0x20dfd00: mov    rax,QWORD PTR [rdi]
    0x20dfd03: ret
    */
    xp2::unimplemented(0x20dfd00);
}

// XP2 pending 0x20dfd10
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Boost">>::end() const {
    /* XP2 assembly
    0x20dfd10: mov    rax,QWORD PTR [rdi+0x8]
    0x20dfd14: ret
    */
    xp2::unimplemented(0x20dfd10);
}

// XP2 pending 0x2279b40
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Boost">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279b40: jmp    1e8d5c0 <std::__1::__vector_base<GameCore::Definition::Boost const*, std::__1::allocator<GameCore::Definition::Boost const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279b40);
}

// XP2 pending 0x2287db0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Boost">>::push_back(const GameCore::Definition::Boost * ref) {
    /* XP2 assembly
    0x2287db0: push   rax
    0x2287db1: mov    QWORD PTR [rsp],rsi
    0x2287db5: mov    rax,QWORD PTR [rdi+0x8]
    0x2287db9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2287dbd: jae    2287dcd
    0x2287dbf: mov    rcx,QWORD PTR [rsp]
    0x2287dc3: mov    QWORD PTR [rax],rcx
    0x2287dc6: add    QWORD PTR [rdi+0x8],0x8
    0x2287dcb: pop    rax
    0x2287dcc: ret
    0x2287dcd: mov    rsi,rsp
    0x2287dd0: call   1e50ab0 <void std::__1::vector<GameCore::Definition::Boost const*, std::__1::allocator<GameCore::Definition::Boost const*> >::__emplace_back_slow_path<GameCore::Definition::Boost const*>(GameCore::Definition::Boost const*&&)@plt>
    0x2287dd5: pop    rax
    0x2287dd6: ret
    */
    xp2::unimplemented(0x2287db0);
}

// XP2 pending 0x1fe26b0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building">>::begin() const {
    /* XP2 assembly
    0x1fe26b0: mov    rax,QWORD PTR [rdi]
    0x1fe26b3: ret
    */
    xp2::unimplemented(0x1fe26b0);
}

// XP2 pending 0x1fe26c0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building">>::end() const {
    /* XP2 assembly
    0x1fe26c0: mov    rax,QWORD PTR [rdi+0x8]
    0x1fe26c4: ret
    */
    xp2::unimplemented(0x1fe26c0);
}

// XP2 pending 0x21d5340
const GameCore::Definition::Building * DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building">>::At(uint32_t index) const {
    /* XP2 assembly
    0x21d5340: mov    eax,esi
    0x21d5342: mov    rcx,QWORD PTR [rdi+0x8]
    0x21d5346: sub    rcx,QWORD PTR [rdi]
    0x21d5349: sar    rcx,0x3
    0x21d534d: cmp    rcx,rax
    0x21d5350: jbe    21d535a
    0x21d5352: mov    rcx,QWORD PTR [rdi]
    0x21d5355: mov    rax,QWORD PTR [rcx+rax*8]
    0x21d5359: ret
    0x21d535a: xor    eax,eax
    0x21d535c: ret
    */
    xp2::unimplemented(0x21d5340);
}

// XP2 pending 0x22791b0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22791b0: jmp    1e27be0 <std::__1::__vector_base<GameCore::Definition::Building const*, std::__1::allocator<GameCore::Definition::Building const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22791b0);
}

// XP2 pending 0x2284a20
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building">>::push_back(const GameCore::Definition::Building * ref) {
    /* XP2 assembly
    0x2284a20: push   rax
    0x2284a21: mov    QWORD PTR [rsp],rsi
    0x2284a25: mov    rax,QWORD PTR [rdi+0x8]
    0x2284a29: cmp    rax,QWORD PTR [rdi+0x10]
    0x2284a2d: jae    2284a3d
    0x2284a2f: mov    rcx,QWORD PTR [rsp]
    0x2284a33: mov    QWORD PTR [rax],rcx
    0x2284a36: add    QWORD PTR [rdi+0x8],0x8
    0x2284a3b: pop    rax
    0x2284a3c: ret
    0x2284a3d: mov    rsi,rsp
    0x2284a40: call   1ec2560 <void std::__1::vector<GameCore::Definition::Building const*, std::__1::allocator<GameCore::Definition::Building const*> >::__emplace_back_slow_path<GameCore::Definition::Building const*>(GameCore::Definition::Building const*&&)@plt>
    0x2284a45: pop    rax
    0x2284a46: ret
    */
    xp2::unimplemented(0x2284a20);
}

// XP2 pending 0x2284ca0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building">> && rhs) {
    /* XP2 assembly
    0x2284ca0: push   rbx
    0x2284ca1: mov    rbx,rdi
    0x2284ca4: cmp    rbx,rsi
    0x2284ca7: je     2284cb1
    0x2284ca9: mov    rdi,rbx
    0x2284cac: call   1f62d60 <std::__1::vector<GameCore::Definition::Building const*, std::__1::allocator<GameCore::Definition::Building const*> >::__move_assign(std::__1::vector<GameCore::Definition::Building const*, std::__1::allocator<GameCore::Definition::Building const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2284cb1: mov    rax,rbx
    0x2284cb4: pop    rbx
    0x2284cb5: ret
    */
    xp2::unimplemented(0x2284ca0);
}

// XP2 pending 0x2278ef0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278ef0: xorps  xmm0,xmm0
    0x2278ef3: movups XMMWORD PTR [rdi],xmm0
    0x2278ef6: mov    QWORD PTR [rdi+0x10],0x0
    0x2278efe: ret
    */
    xp2::unimplemented(0x2278ef0);
}

// XP2 pending 0x22791a0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22791a0: jmp    1e4dda0 <std::__1::__vector_base<GameCore::Definition::BuildingReplace const*, std::__1::allocator<GameCore::Definition::BuildingReplace const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22791a0);
}

// XP2 pending 0x2285900
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::push_back(const GameCore::Definition::BuildingReplace * ref) {
    /* XP2 assembly
    0x2285900: push   rax
    0x2285901: mov    QWORD PTR [rsp],rsi
    0x2285905: mov    rax,QWORD PTR [rdi+0x8]
    0x2285909: cmp    rax,QWORD PTR [rdi+0x10]
    0x228590d: jae    228591d
    0x228590f: mov    rcx,QWORD PTR [rsp]
    0x2285913: mov    QWORD PTR [rax],rcx
    0x2285916: add    QWORD PTR [rdi+0x8],0x8
    0x228591b: pop    rax
    0x228591c: ret
    0x228591d: mov    rsi,rsp
    0x2285920: call   1f5c3b0 <void std::__1::vector<GameCore::Definition::BuildingReplace const*, std::__1::allocator<GameCore::Definition::BuildingReplace const*> >::__emplace_back_slow_path<GameCore::Definition::BuildingReplace const*>(GameCore::Definition::BuildingReplace const*&&)@plt>
    0x2285925: pop    rax
    0x2285926: ret
    */
    xp2::unimplemented(0x2285900);
}

// XP2 pending 0x2285b90
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BuildingReplace">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BuildingReplace">> && rhs) {
    /* XP2 assembly
    0x2285b90: push   rbx
    0x2285b91: mov    rbx,rdi
    0x2285b94: cmp    rbx,rsi
    0x2285b97: je     2285ba1
    0x2285b99: mov    rdi,rbx
    0x2285b9c: call   1e24c10 <std::__1::vector<GameCore::Definition::BuildingReplace const*, std::__1::allocator<GameCore::Definition::BuildingReplace const*> >::__move_assign(std::__1::vector<GameCore::Definition::BuildingReplace const*, std::__1::allocator<GameCore::Definition::BuildingReplace const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2285ba1: mov    rax,rbx
    0x2285ba4: pop    rbx
    0x2285ba5: ret
    */
    xp2::unimplemented(0x2285b90);
}

// XP2 pending 0x26ac1c0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::begin() const {
    /* XP2 assembly
    0x26ac1c0: mov    rax,QWORD PTR [rdi]
    0x26ac1c3: ret
    */
    xp2::unimplemented(0x26ac1c0);
}

// XP2 pending 0x26ac1d0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::BuildingReplace">>::end() const {
    /* XP2 assembly
    0x26ac1d0: mov    rax,QWORD PTR [rdi+0x8]
    0x26ac1d4: ret
    */
    xp2::unimplemented(0x26ac1d0);
}

// XP2 pending 0x2278ea0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278ea0: xorps  xmm0,xmm0
    0x2278ea3: movups XMMWORD PTR [rdi],xmm0
    0x2278ea6: mov    QWORD PTR [rdi+0x10],0x0
    0x2278eae: ret
    */
    xp2::unimplemented(0x2278ea0);
}

// XP2 pending 0x22791f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22791f0: jmp    1f51ed0 <std::__1::__vector_base<GameCore::Definition::Building_CitizenYieldChange const*, std::__1::allocator<GameCore::Definition::Building_CitizenYieldChange const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22791f0);
}

// XP2 pending 0x22846c0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">>::push_back(const GameCore::Definition::Building_CitizenYieldChange * ref) {
    /* XP2 assembly
    0x22846c0: push   rax
    0x22846c1: mov    QWORD PTR [rsp],rsi
    0x22846c5: mov    rax,QWORD PTR [rdi+0x8]
    0x22846c9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22846cd: jae    22846dd
    0x22846cf: mov    rcx,QWORD PTR [rsp]
    0x22846d3: mov    QWORD PTR [rax],rcx
    0x22846d6: add    QWORD PTR [rdi+0x8],0x8
    0x22846db: pop    rax
    0x22846dc: ret
    0x22846dd: mov    rsi,rsp
    0x22846e0: call   1ea6700 <void std::__1::vector<GameCore::Definition::Building_CitizenYieldChange const*, std::__1::allocator<GameCore::Definition::Building_CitizenYieldChange const*> >::__emplace_back_slow_path<GameCore::Definition::Building_CitizenYieldChange const*>(GameCore::Definition::Building_CitizenYieldChange const*&&)@plt>
    0x22846e5: pop    rax
    0x22846e6: ret
    */
    xp2::unimplemented(0x22846c0);
}

// XP2 pending 0x2284950
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">> && rhs) {
    /* XP2 assembly
    0x2284950: push   rbx
    0x2284951: mov    rbx,rdi
    0x2284954: cmp    rbx,rsi
    0x2284957: je     2284961
    0x2284959: mov    rdi,rbx
    0x228495c: call   1e17440 <std::__1::vector<GameCore::Definition::Building_CitizenYieldChange const*, std::__1::allocator<GameCore::Definition::Building_CitizenYieldChange const*> >::__move_assign(std::__1::vector<GameCore::Definition::Building_CitizenYieldChange const*, std::__1::allocator<GameCore::Definition::Building_CitizenYieldChange const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2284961: mov    rax,rbx
    0x2284964: pop    rbx
    0x2284965: ret
    */
    xp2::unimplemented(0x2284950);
}

// XP2 pending 0x2bf6970
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">>::begin() const {
    /* XP2 assembly
    0x2bf6970: mov    rax,QWORD PTR [rdi]
    0x2bf6973: ret
    */
    xp2::unimplemented(0x2bf6970);
}

// XP2 pending 0x2bf6980
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_CitizenYieldChange">>::end() const {
    /* XP2 assembly
    0x2bf6980: mov    rax,QWORD PTR [rdi+0x8]
    0x2bf6984: ret
    */
    xp2::unimplemented(0x2bf6980);
}

// XP2 pending 0x21d5280
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::begin() const {
    /* XP2 assembly
    0x21d5280: mov    rax,QWORD PTR [rdi]
    0x21d5283: ret
    */
    xp2::unimplemented(0x21d5280);
}

// XP2 pending 0x21d5290
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::end() const {
    /* XP2 assembly
    0x21d5290: mov    rax,QWORD PTR [rdi+0x8]
    0x21d5294: ret
    */
    xp2::unimplemented(0x21d5290);
}

// XP2 pending 0x2278ec0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278ec0: xorps  xmm0,xmm0
    0x2278ec3: movups XMMWORD PTR [rdi],xmm0
    0x2278ec6: mov    QWORD PTR [rdi+0x10],0x0
    0x2278ece: ret
    */
    xp2::unimplemented(0x2278ec0);
}

// XP2 pending 0x22791e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22791e0: jmp    1e3ac50 <std::__1::__vector_base<GameCore::Definition::Building_GreatPersonPoint const*, std::__1::allocator<GameCore::Definition::Building_GreatPersonPoint const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22791e0);
}

// XP2 pending 0x2284d90
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::push_back(const GameCore::Definition::Building_GreatPersonPoint * ref) {
    /* XP2 assembly
    0x2284d90: push   rax
    0x2284d91: mov    QWORD PTR [rsp],rsi
    0x2284d95: mov    rax,QWORD PTR [rdi+0x8]
    0x2284d99: cmp    rax,QWORD PTR [rdi+0x10]
    0x2284d9d: jae    2284dad
    0x2284d9f: mov    rcx,QWORD PTR [rsp]
    0x2284da3: mov    QWORD PTR [rax],rcx
    0x2284da6: add    QWORD PTR [rdi+0x8],0x8
    0x2284dab: pop    rax
    0x2284dac: ret
    0x2284dad: mov    rsi,rsp
    0x2284db0: call   1f53bc0 <void std::__1::vector<GameCore::Definition::Building_GreatPersonPoint const*, std::__1::allocator<GameCore::Definition::Building_GreatPersonPoint const*> >::__emplace_back_slow_path<GameCore::Definition::Building_GreatPersonPoint const*>(GameCore::Definition::Building_GreatPersonPoint const*&&)@plt>
    0x2284db5: pop    rax
    0x2284db6: ret
    */
    xp2::unimplemented(0x2284d90);
}

// XP2 pending 0x2285020
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatPersonPoint">> && rhs) {
    /* XP2 assembly
    0x2285020: push   rbx
    0x2285021: mov    rbx,rdi
    0x2285024: cmp    rbx,rsi
    0x2285027: je     2285031
    0x2285029: mov    rdi,rbx
    0x228502c: call   1f35e40 <std::__1::vector<GameCore::Definition::Building_GreatPersonPoint const*, std::__1::allocator<GameCore::Definition::Building_GreatPersonPoint const*> >::__move_assign(std::__1::vector<GameCore::Definition::Building_GreatPersonPoint const*, std::__1::allocator<GameCore::Definition::Building_GreatPersonPoint const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2285031: mov    rax,rbx
    0x2285034: pop    rbx
    0x2285035: ret
    */
    xp2::unimplemented(0x2285020);
}

// XP2 pending 0x2059740
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">>::begin() const {
    /* XP2 assembly
    0x2059740: mov    rax,QWORD PTR [rdi]
    0x2059743: ret
    */
    xp2::unimplemented(0x2059740);
}

// XP2 pending 0x2059750
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">>::end() const {
    /* XP2 assembly
    0x2059750: mov    rax,QWORD PTR [rdi+0x8]
    0x2059754: ret
    */
    xp2::unimplemented(0x2059750);
}

// XP2 pending 0x2278ed0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278ed0: xorps  xmm0,xmm0
    0x2278ed3: movups XMMWORD PTR [rdi],xmm0
    0x2278ed6: mov    QWORD PTR [rdi+0x10],0x0
    0x2278ede: ret
    */
    xp2::unimplemented(0x2278ed0);
}

// XP2 pending 0x22791d0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22791d0: jmp    1e9b040 <std::__1::__vector_base<GameCore::Definition::Building_GreatWork const*, std::__1::allocator<GameCore::Definition::Building_GreatWork const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22791d0);
}

// XP2 pending 0x2285110
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">>::push_back(const GameCore::Definition::Building_GreatWork * ref) {
    /* XP2 assembly
    0x2285110: push   rax
    0x2285111: mov    QWORD PTR [rsp],rsi
    0x2285115: mov    rax,QWORD PTR [rdi+0x8]
    0x2285119: cmp    rax,QWORD PTR [rdi+0x10]
    0x228511d: jae    228512d
    0x228511f: mov    rcx,QWORD PTR [rsp]
    0x2285123: mov    QWORD PTR [rax],rcx
    0x2285126: add    QWORD PTR [rdi+0x8],0x8
    0x228512b: pop    rax
    0x228512c: ret
    0x228512d: mov    rsi,rsp
    0x2285130: call   1f31660 <void std::__1::vector<GameCore::Definition::Building_GreatWork const*, std::__1::allocator<GameCore::Definition::Building_GreatWork const*> >::__emplace_back_slow_path<GameCore::Definition::Building_GreatWork const*>(GameCore::Definition::Building_GreatWork const*&&)@plt>
    0x2285135: pop    rax
    0x2285136: ret
    */
    xp2::unimplemented(0x2285110);
}

// XP2 pending 0x22853a0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_GreatWork">> && rhs) {
    /* XP2 assembly
    0x22853a0: push   rbx
    0x22853a1: mov    rbx,rdi
    0x22853a4: cmp    rbx,rsi
    0x22853a7: je     22853b1
    0x22853a9: mov    rdi,rbx
    0x22853ac: call   1e4b680 <std::__1::vector<GameCore::Definition::Building_GreatWork const*, std::__1::allocator<GameCore::Definition::Building_GreatWork const*> >::__move_assign(std::__1::vector<GameCore::Definition::Building_GreatWork const*, std::__1::allocator<GameCore::Definition::Building_GreatWork const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22853b1: mov    rax,rbx
    0x22853b4: pop    rbx
    0x22853b5: ret
    */
    xp2::unimplemented(0x22853a0);
}

// XP2 pending 0x20dd990
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">>::begin() const {
    /* XP2 assembly
    0x20dd990: mov    rax,QWORD PTR [rdi]
    0x20dd993: ret
    */
    xp2::unimplemented(0x20dd990);
}

// XP2 pending 0x20dd9a0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">>::end() const {
    /* XP2 assembly
    0x20dd9a0: mov    rax,QWORD PTR [rdi+0x8]
    0x20dd9a4: ret
    */
    xp2::unimplemented(0x20dd9a0);
}

// XP2 pending 0x2278f40
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278f40: xorps  xmm0,xmm0
    0x2278f43: movups XMMWORD PTR [rdi],xmm0
    0x2278f46: mov    QWORD PTR [rdi+0x10],0x0
    0x2278f4e: ret
    */
    xp2::unimplemented(0x2278f40);
}

// XP2 pending 0x2279150
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279150: jmp    1eaf0d0 <std::__1::__vector_base<GameCore::Definition::Building_YieldChange const*, std::__1::allocator<GameCore::Definition::Building_YieldChange const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279150);
}

// XP2 pending 0x22869f0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">>::push_back(const GameCore::Definition::Building_YieldChange * ref) {
    /* XP2 assembly
    0x22869f0: push   rax
    0x22869f1: mov    QWORD PTR [rsp],rsi
    0x22869f5: mov    rax,QWORD PTR [rdi+0x8]
    0x22869f9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22869fd: jae    2286a0d
    0x22869ff: mov    rcx,QWORD PTR [rsp]
    0x2286a03: mov    QWORD PTR [rax],rcx
    0x2286a06: add    QWORD PTR [rdi+0x8],0x8
    0x2286a0b: pop    rax
    0x2286a0c: ret
    0x2286a0d: mov    rsi,rsp
    0x2286a10: call   1e78cc0 <void std::__1::vector<GameCore::Definition::Building_YieldChange const*, std::__1::allocator<GameCore::Definition::Building_YieldChange const*> >::__emplace_back_slow_path<GameCore::Definition::Building_YieldChange const*>(GameCore::Definition::Building_YieldChange const*&&)@plt>
    0x2286a15: pop    rax
    0x2286a16: ret
    */
    xp2::unimplemented(0x22869f0);
}

// XP2 pending 0x2286c80
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldChange">> && rhs) {
    /* XP2 assembly
    0x2286c80: push   rbx
    0x2286c81: mov    rbx,rdi
    0x2286c84: cmp    rbx,rsi
    0x2286c87: je     2286c91
    0x2286c89: mov    rdi,rbx
    0x2286c8c: call   1e21a10 <std::__1::vector<GameCore::Definition::Building_YieldChange const*, std::__1::allocator<GameCore::Definition::Building_YieldChange const*> >::__move_assign(std::__1::vector<GameCore::Definition::Building_YieldChange const*, std::__1::allocator<GameCore::Definition::Building_YieldChange const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2286c91: mov    rax,rbx
    0x2286c94: pop    rbx
    0x2286c95: ret
    */
    xp2::unimplemented(0x2286c80);
}

// XP2 pending 0x2278f50
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278f50: xorps  xmm0,xmm0
    0x2278f53: movups XMMWORD PTR [rdi],xmm0
    0x2278f56: mov    QWORD PTR [rdi+0x10],0x0
    0x2278f5e: ret
    */
    xp2::unimplemented(0x2278f50);
}

// XP2 pending 0x2279140
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279140: jmp    1f4e450 <std::__1::__vector_base<GameCore::Definition::Building_YieldDistrictCopy const*, std::__1::allocator<GameCore::Definition::Building_YieldDistrictCopy const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279140);
}

// XP2 pending 0x2286d70
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">>::push_back(const GameCore::Definition::Building_YieldDistrictCopy * ref) {
    /* XP2 assembly
    0x2286d70: push   rax
    0x2286d71: mov    QWORD PTR [rsp],rsi
    0x2286d75: mov    rax,QWORD PTR [rdi+0x8]
    0x2286d79: cmp    rax,QWORD PTR [rdi+0x10]
    0x2286d7d: jae    2286d8d
    0x2286d7f: mov    rcx,QWORD PTR [rsp]
    0x2286d83: mov    QWORD PTR [rax],rcx
    0x2286d86: add    QWORD PTR [rdi+0x8],0x8
    0x2286d8b: pop    rax
    0x2286d8c: ret
    0x2286d8d: mov    rsi,rsp
    0x2286d90: call   1e0d660 <void std::__1::vector<GameCore::Definition::Building_YieldDistrictCopy const*, std::__1::allocator<GameCore::Definition::Building_YieldDistrictCopy const*> >::__emplace_back_slow_path<GameCore::Definition::Building_YieldDistrictCopy const*>(GameCore::Definition::Building_YieldDistrictCopy const*&&)@plt>
    0x2286d95: pop    rax
    0x2286d96: ret
    */
    xp2::unimplemented(0x2286d70);
}

// XP2 pending 0x2287000
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">> && rhs) {
    /* XP2 assembly
    0x2287000: push   rbx
    0x2287001: mov    rbx,rdi
    0x2287004: cmp    rbx,rsi
    0x2287007: je     2287011
    0x2287009: mov    rdi,rbx
    0x228700c: call   1e7b880 <std::__1::vector<GameCore::Definition::Building_YieldDistrictCopy const*, std::__1::allocator<GameCore::Definition::Building_YieldDistrictCopy const*> >::__move_assign(std::__1::vector<GameCore::Definition::Building_YieldDistrictCopy const*, std::__1::allocator<GameCore::Definition::Building_YieldDistrictCopy const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2287011: mov    rax,rbx
    0x2287014: pop    rbx
    0x2287015: ret
    */
    xp2::unimplemented(0x2287000);
}

// XP2 pending 0x2869a50
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">>::begin() const {
    /* XP2 assembly
    0x2869a50: mov    rax,QWORD PTR [rdi]
    0x2869a53: ret
    */
    xp2::unimplemented(0x2869a50);
}

// XP2 pending 0x2869a60
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopy">>::end() const {
    /* XP2 assembly
    0x2869a60: mov    rax,QWORD PTR [rdi+0x8]
    0x2869a64: ret
    */
    xp2::unimplemented(0x2869a60);
}

// XP2 pending 0x2278f60
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278f60: xorps  xmm0,xmm0
    0x2278f63: movups XMMWORD PTR [rdi],xmm0
    0x2278f66: mov    QWORD PTR [rdi+0x10],0x0
    0x2278f6e: ret
    */
    xp2::unimplemented(0x2278f60);
}

// XP2 pending 0x2279130
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279130: jmp    1e949f0 <std::__1::__vector_base<GameCore::Definition::Building_YieldPerEra const*, std::__1::allocator<GameCore::Definition::Building_YieldPerEra const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279130);
}

// XP2 pending 0x22870f0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">>::push_back(const GameCore::Definition::Building_YieldPerEra * ref) {
    /* XP2 assembly
    0x22870f0: push   rax
    0x22870f1: mov    QWORD PTR [rsp],rsi
    0x22870f5: mov    rax,QWORD PTR [rdi+0x8]
    0x22870f9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22870fd: jae    228710d
    0x22870ff: mov    rcx,QWORD PTR [rsp]
    0x2287103: mov    QWORD PTR [rax],rcx
    0x2287106: add    QWORD PTR [rdi+0x8],0x8
    0x228710b: pop    rax
    0x228710c: ret
    0x228710d: mov    rsi,rsp
    0x2287110: call   1e2b140 <void std::__1::vector<GameCore::Definition::Building_YieldPerEra const*, std::__1::allocator<GameCore::Definition::Building_YieldPerEra const*> >::__emplace_back_slow_path<GameCore::Definition::Building_YieldPerEra const*>(GameCore::Definition::Building_YieldPerEra const*&&)@plt>
    0x2287115: pop    rax
    0x2287116: ret
    */
    xp2::unimplemented(0x22870f0);
}

// XP2 pending 0x2287380
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Building_YieldPerEra">> && rhs) {
    /* XP2 assembly
    0x2287380: push   rbx
    0x2287381: mov    rbx,rdi
    0x2287384: cmp    rbx,rsi
    0x2287387: je     2287391
    0x2287389: mov    rdi,rbx
    0x228738c: call   1e50d70 <std::__1::vector<GameCore::Definition::Building_YieldPerEra const*, std::__1::allocator<GameCore::Definition::Building_YieldPerEra const*> >::__move_assign(std::__1::vector<GameCore::Definition::Building_YieldPerEra const*, std::__1::allocator<GameCore::Definition::Building_YieldPerEra const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2287391: mov    rax,rbx
    0x2287394: pop    rbx
    0x2287395: ret
    */
    xp2::unimplemented(0x2287380);
}

// XP2 pending 0x2279d30
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CityName">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279d30: xorps  xmm0,xmm0
    0x2279d33: movups XMMWORD PTR [rdi],xmm0
    0x2279d36: mov    QWORD PTR [rdi+0x10],0x0
    0x2279d3e: ret
    */
    xp2::unimplemented(0x2279d30);
}

// XP2 pending 0x2279eb0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CityName">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279eb0: jmp    1e0d410 <std::__1::__vector_base<GameCore::Definition::CityName const*, std::__1::allocator<GameCore::Definition::CityName const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279eb0);
}

// XP2 pending 0x2289ae0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CityName">>::push_back(const GameCore::Definition::CityName * ref) {
    /* XP2 assembly
    0x2289ae0: push   rax
    0x2289ae1: mov    QWORD PTR [rsp],rsi
    0x2289ae5: mov    rax,QWORD PTR [rdi+0x8]
    0x2289ae9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2289aed: jae    2289afd
    0x2289aef: mov    rcx,QWORD PTR [rsp]
    0x2289af3: mov    QWORD PTR [rax],rcx
    0x2289af6: add    QWORD PTR [rdi+0x8],0x8
    0x2289afb: pop    rax
    0x2289afc: ret
    0x2289afd: mov    rsi,rsp
    0x2289b00: call   1e10a80 <void std::__1::vector<GameCore::Definition::CityName const*, std::__1::allocator<GameCore::Definition::CityName const*> >::__emplace_back_slow_path<GameCore::Definition::CityName const*>(GameCore::Definition::CityName const*&&)@plt>
    0x2289b05: pop    rax
    0x2289b06: ret
    */
    xp2::unimplemented(0x2289ae0);
}

// XP2 pending 0x2289d70
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CityName">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CityName">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CityName">> && rhs) {
    /* XP2 assembly
    0x2289d70: push   rbx
    0x2289d71: mov    rbx,rdi
    0x2289d74: cmp    rbx,rsi
    0x2289d77: je     2289d81
    0x2289d79: mov    rdi,rbx
    0x2289d7c: call   1e10c60 <std::__1::vector<GameCore::Definition::CityName const*, std::__1::allocator<GameCore::Definition::CityName const*> >::__move_assign(std::__1::vector<GameCore::Definition::CityName const*, std::__1::allocator<GameCore::Definition::CityName const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2289d81: mov    rax,rbx
    0x2289d84: pop    rbx
    0x2289d85: ret
    */
    xp2::unimplemented(0x2289d70);
}

// XP2 pending 0x20e0140
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civic">>::begin() const {
    /* XP2 assembly
    0x20e0140: mov    rax,QWORD PTR [rdi]
    0x20e0143: ret
    */
    xp2::unimplemented(0x20e0140);
}

// XP2 pending 0x20e0150
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civic">>::end() const {
    /* XP2 assembly
    0x20e0150: mov    rax,QWORD PTR [rdi+0x8]
    0x20e0154: ret
    */
    xp2::unimplemented(0x20e0150);
}

// XP2 pending 0x227b780
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civic">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b780: xorps  xmm0,xmm0
    0x227b783: movups XMMWORD PTR [rdi],xmm0
    0x227b786: mov    QWORD PTR [rdi+0x10],0x0
    0x227b78e: ret
    */
    xp2::unimplemented(0x227b780);
}

// XP2 pending 0x227b940
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civic">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b940: jmp    1f7c670 <std::__1::__vector_base<GameCore::Definition::Civic const*, std::__1::allocator<GameCore::Definition::Civic const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227b940);
}

// XP2 pending 0x2290fe0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civic">>::push_back(const GameCore::Definition::Civic * ref) {
    /* XP2 assembly
    0x2290fe0: push   rax
    0x2290fe1: mov    QWORD PTR [rsp],rsi
    0x2290fe5: mov    rax,QWORD PTR [rdi+0x8]
    0x2290fe9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2290fed: jae    2290ffd
    0x2290fef: mov    rcx,QWORD PTR [rsp]
    0x2290ff3: mov    QWORD PTR [rax],rcx
    0x2290ff6: add    QWORD PTR [rdi+0x8],0x8
    0x2290ffb: pop    rax
    0x2290ffc: ret
    0x2290ffd: mov    rsi,rsp
    0x2291000: call   1f43ea0 <void std::__1::vector<GameCore::Definition::Civic const*, std::__1::allocator<GameCore::Definition::Civic const*> >::__emplace_back_slow_path<GameCore::Definition::Civic const*>(GameCore::Definition::Civic const*&&)@plt>
    0x2291005: pop    rax
    0x2291006: ret
    */
    xp2::unimplemented(0x2290fe0);
}

// XP2 pending 0x2291260
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civic">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civic">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civic">> && rhs) {
    /* XP2 assembly
    0x2291260: push   rbx
    0x2291261: mov    rbx,rdi
    0x2291264: cmp    rbx,rsi
    0x2291267: je     2291271
    0x2291269: mov    rdi,rbx
    0x229126c: call   1f18fa0 <std::__1::vector<GameCore::Definition::Civic const*, std::__1::allocator<GameCore::Definition::Civic const*> >::__move_assign(std::__1::vector<GameCore::Definition::Civic const*, std::__1::allocator<GameCore::Definition::Civic const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2291271: mov    rax,rbx
    0x2291274: pop    rbx
    0x2291275: ret
    */
    xp2::unimplemented(0x2291260);
}

// XP2 pending 0x2279af0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CivicPrereq">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279af0: jmp    1e8e120 <std::__1::__vector_base<GameCore::Definition::CivicPrereq const*, std::__1::allocator<GameCore::Definition::CivicPrereq const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279af0);
}

// XP2 pending 0x2288f20
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CivicPrereq">>::push_back(const GameCore::Definition::CivicPrereq * ref) {
    /* XP2 assembly
    0x2288f20: push   rax
    0x2288f21: mov    QWORD PTR [rsp],rsi
    0x2288f25: mov    rax,QWORD PTR [rdi+0x8]
    0x2288f29: cmp    rax,QWORD PTR [rdi+0x10]
    0x2288f2d: jae    2288f3d
    0x2288f2f: mov    rcx,QWORD PTR [rsp]
    0x2288f33: mov    QWORD PTR [rax],rcx
    0x2288f36: add    QWORD PTR [rdi+0x8],0x8
    0x2288f3b: pop    rax
    0x2288f3c: ret
    0x2288f3d: mov    rsi,rsp
    0x2288f40: call   1f08ca0 <void std::__1::vector<GameCore::Definition::CivicPrereq const*, std::__1::allocator<GameCore::Definition::CivicPrereq const*> >::__emplace_back_slow_path<GameCore::Definition::CivicPrereq const*>(GameCore::Definition::CivicPrereq const*&&)@plt>
    0x2288f45: pop    rax
    0x2288f46: ret
    */
    xp2::unimplemented(0x2288f20);
}

// XP2 pending 0x25200e0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CivicPrereq">>::begin() const {
    /* XP2 assembly
    0x25200e0: mov    rax,QWORD PTR [rdi]
    0x25200e3: ret
    */
    xp2::unimplemented(0x25200e0);
}

// XP2 pending 0x25200f0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CivicPrereq">>::end() const {
    /* XP2 assembly
    0x25200f0: mov    rax,QWORD PTR [rdi+0x8]
    0x25200f4: ret
    */
    xp2::unimplemented(0x25200f0);
}

// XP2 pending 0x21043b0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civilization">>::begin() const {
    /* XP2 assembly
    0x21043b0: mov    rax,QWORD PTR [rdi]
    0x21043b3: ret
    */
    xp2::unimplemented(0x21043b0);
}

// XP2 pending 0x21043c0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civilization">>::end() const {
    /* XP2 assembly
    0x21043c0: mov    rax,QWORD PTR [rdi+0x8]
    0x21043c4: ret
    */
    xp2::unimplemented(0x21043c0);
}

// XP2 pending 0x227db10
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civilization">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227db10: xorps  xmm0,xmm0
    0x227db13: movups XMMWORD PTR [rdi],xmm0
    0x227db16: mov    QWORD PTR [rdi+0x10],0x0
    0x227db1e: ret
    */
    xp2::unimplemented(0x227db10);
}

// XP2 pending 0x227dbe0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civilization">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227dbe0: jmp    1eb22d0 <std::__1::__vector_base<GameCore::Definition::Civilization const*, std::__1::allocator<GameCore::Definition::Civilization const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227dbe0);
}

// XP2 pending 0x22990c0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civilization">>::push_back(const GameCore::Definition::Civilization * ref) {
    /* XP2 assembly
    0x22990c0: push   rax
    0x22990c1: mov    QWORD PTR [rsp],rsi
    0x22990c5: mov    rax,QWORD PTR [rdi+0x8]
    0x22990c9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22990cd: jae    22990dd
    0x22990cf: mov    rcx,QWORD PTR [rsp]
    0x22990d3: mov    QWORD PTR [rax],rcx
    0x22990d6: add    QWORD PTR [rdi+0x8],0x8
    0x22990db: pop    rax
    0x22990dc: ret
    0x22990dd: mov    rsi,rsp
    0x22990e0: call   1f43160 <void std::__1::vector<GameCore::Definition::Civilization const*, std::__1::allocator<GameCore::Definition::Civilization const*> >::__emplace_back_slow_path<GameCore::Definition::Civilization const*>(GameCore::Definition::Civilization const*&&)@plt>
    0x22990e5: pop    rax
    0x22990e6: ret
    */
    xp2::unimplemented(0x22990c0);
}

// XP2 pending 0x2299340
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civilization">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civilization">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Civilization">> && rhs) {
    /* XP2 assembly
    0x2299340: push   rbx
    0x2299341: mov    rbx,rdi
    0x2299344: cmp    rbx,rsi
    0x2299347: je     2299351
    0x2299349: mov    rdi,rbx
    0x229934c: call   1ebc090 <std::__1::vector<GameCore::Definition::Civilization const*, std::__1::allocator<GameCore::Definition::Civilization const*> >::__move_assign(std::__1::vector<GameCore::Definition::Civilization const*, std::__1::allocator<GameCore::Definition::Civilization const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2299351: mov    rax,rbx
    0x2299354: pop    rbx
    0x2299355: ret
    */
    xp2::unimplemented(0x2299340);
}

// XP2 pending 0x2279d20
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279d20: xorps  xmm0,xmm0
    0x2279d23: movups XMMWORD PTR [rdi],xmm0
    0x2279d26: mov    QWORD PTR [rdi+0x10],0x0
    0x2279d2e: ret
    */
    xp2::unimplemented(0x2279d20);
}

// XP2 pending 0x2279ec0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279ec0: jmp    1f556c0 <std::__1::__vector_base<GameCore::Definition::CivilizationCitizenName const*, std::__1::allocator<GameCore::Definition::CivilizationCitizenName const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279ec0);
}

// XP2 pending 0x2289760
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">>::push_back(const GameCore::Definition::CivilizationCitizenName * ref) {
    /* XP2 assembly
    0x2289760: push   rax
    0x2289761: mov    QWORD PTR [rsp],rsi
    0x2289765: mov    rax,QWORD PTR [rdi+0x8]
    0x2289769: cmp    rax,QWORD PTR [rdi+0x10]
    0x228976d: jae    228977d
    0x228976f: mov    rcx,QWORD PTR [rsp]
    0x2289773: mov    QWORD PTR [rax],rcx
    0x2289776: add    QWORD PTR [rdi+0x8],0x8
    0x228977b: pop    rax
    0x228977c: ret
    0x228977d: mov    rsi,rsp
    0x2289780: call   1e37c50 <void std::__1::vector<GameCore::Definition::CivilizationCitizenName const*, std::__1::allocator<GameCore::Definition::CivilizationCitizenName const*> >::__emplace_back_slow_path<GameCore::Definition::CivilizationCitizenName const*>(GameCore::Definition::CivilizationCitizenName const*&&)@plt>
    0x2289785: pop    rax
    0x2289786: ret
    */
    xp2::unimplemented(0x2289760);
}

// XP2 pending 0x22899f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CivilizationCitizenName">> && rhs) {
    /* XP2 assembly
    0x22899f0: push   rbx
    0x22899f1: mov    rbx,rdi
    0x22899f4: cmp    rbx,rsi
    0x22899f7: je     2289a01
    0x22899f9: mov    rdi,rbx
    0x22899fc: call   1ebfed0 <std::__1::vector<GameCore::Definition::CivilizationCitizenName const*, std::__1::allocator<GameCore::Definition::CivilizationCitizenName const*> >::__move_assign(std::__1::vector<GameCore::Definition::CivilizationCitizenName const*, std::__1::allocator<GameCore::Definition::CivilizationCitizenName const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2289a01: mov    rax,rbx
    0x2289a04: pop    rbx
    0x2289a05: ret
    */
    xp2::unimplemented(0x22899f0);
}

// XP2 pending 0x227a200
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227a200: xorps  xmm0,xmm0
    0x227a203: movups XMMWORD PTR [rdi],xmm0
    0x227a206: mov    QWORD PTR [rdi+0x10],0x0
    0x227a20e: ret
    */
    xp2::unimplemented(0x227a200);
}

// XP2 pending 0x227a2d0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227a2d0: jmp    1fa2680 <std::__1::__vector_base<GameCore::Definition::CommemorationModifiers const*, std::__1::allocator<GameCore::Definition::CommemorationModifiers const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227a2d0);
}

// XP2 pending 0x228b3e0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">>::push_back(const GameCore::Definition::CommemorationModifiers * ref) {
    /* XP2 assembly
    0x228b3e0: push   rax
    0x228b3e1: mov    QWORD PTR [rsp],rsi
    0x228b3e5: mov    rax,QWORD PTR [rdi+0x8]
    0x228b3e9: cmp    rax,QWORD PTR [rdi+0x10]
    0x228b3ed: jae    228b3fd
    0x228b3ef: mov    rcx,QWORD PTR [rsp]
    0x228b3f3: mov    QWORD PTR [rax],rcx
    0x228b3f6: add    QWORD PTR [rdi+0x8],0x8
    0x228b3fb: pop    rax
    0x228b3fc: ret
    0x228b3fd: mov    rsi,rsp
    0x228b400: call   1e0d140 <void std::__1::vector<GameCore::Definition::CommemorationModifiers const*, std::__1::allocator<GameCore::Definition::CommemorationModifiers const*> >::__emplace_back_slow_path<GameCore::Definition::CommemorationModifiers const*>(GameCore::Definition::CommemorationModifiers const*&&)@plt>
    0x228b405: pop    rax
    0x228b406: ret
    */
    xp2::unimplemented(0x228b3e0);
}

// XP2 pending 0x228b670
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CommemorationModifiers">> && rhs) {
    /* XP2 assembly
    0x228b670: push   rbx
    0x228b671: mov    rbx,rdi
    0x228b674: cmp    rbx,rsi
    0x228b677: je     228b681
    0x228b679: mov    rdi,rbx
    0x228b67c: call   1edf910 <std::__1::vector<GameCore::Definition::CommemorationModifiers const*, std::__1::allocator<GameCore::Definition::CommemorationModifiers const*> >::__move_assign(std::__1::vector<GameCore::Definition::CommemorationModifiers const*, std::__1::allocator<GameCore::Definition::CommemorationModifiers const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228b681: mov    rax,rbx
    0x228b684: pop    rbx
    0x228b685: ret
    */
    xp2::unimplemented(0x228b670);
}

// XP2 pending 0x227a210
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227a210: xorps  xmm0,xmm0
    0x227a213: movups XMMWORD PTR [rdi],xmm0
    0x227a216: mov    QWORD PTR [rdi+0x10],0x0
    0x227a21e: ret
    */
    xp2::unimplemented(0x227a210);
}

// XP2 pending 0x227a2c0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227a2c0: jmp    1e525f0 <std::__1::__vector_base<GameCore::Definition::ComplimentModifiers const*, std::__1::allocator<GameCore::Definition::ComplimentModifiers const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227a2c0);
}

// XP2 pending 0x228b760
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">>::push_back(const GameCore::Definition::ComplimentModifiers * ref) {
    /* XP2 assembly
    0x228b760: push   rax
    0x228b761: mov    QWORD PTR [rsp],rsi
    0x228b765: mov    rax,QWORD PTR [rdi+0x8]
    0x228b769: cmp    rax,QWORD PTR [rdi+0x10]
    0x228b76d: jae    228b77d
    0x228b76f: mov    rcx,QWORD PTR [rsp]
    0x228b773: mov    QWORD PTR [rax],rcx
    0x228b776: add    QWORD PTR [rdi+0x8],0x8
    0x228b77b: pop    rax
    0x228b77c: ret
    0x228b77d: mov    rsi,rsp
    0x228b780: call   1f8f3a0 <void std::__1::vector<GameCore::Definition::ComplimentModifiers const*, std::__1::allocator<GameCore::Definition::ComplimentModifiers const*> >::__emplace_back_slow_path<GameCore::Definition::ComplimentModifiers const*>(GameCore::Definition::ComplimentModifiers const*&&)@plt>
    0x228b785: pop    rax
    0x228b786: ret
    */
    xp2::unimplemented(0x228b760);
}

// XP2 pending 0x228b9f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ComplimentModifiers">> && rhs) {
    /* XP2 assembly
    0x228b9f0: push   rbx
    0x228b9f1: mov    rbx,rdi
    0x228b9f4: cmp    rbx,rsi
    0x228b9f7: je     228ba01
    0x228b9f9: mov    rdi,rbx
    0x228b9fc: call   1ea53b0 <std::__1::vector<GameCore::Definition::ComplimentModifiers const*, std::__1::allocator<GameCore::Definition::ComplimentModifiers const*> >::__move_assign(std::__1::vector<GameCore::Definition::ComplimentModifiers const*, std::__1::allocator<GameCore::Definition::ComplimentModifiers const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228ba01: mov    rax,rbx
    0x228ba04: pop    rbx
    0x228ba05: ret
    */
    xp2::unimplemented(0x228b9f0);
}

// XP2 pending 0x203bbb0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CongressAiChange">>::begin() const {
    /* XP2 assembly
    0x203bbb0: mov    rax,QWORD PTR [rdi]
    0x203bbb3: ret
    */
    xp2::unimplemented(0x203bbb0);
}

// XP2 pending 0x203bbc0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CongressAiChange">>::end() const {
    /* XP2 assembly
    0x203bbc0: mov    rax,QWORD PTR [rdi+0x8]
    0x203bbc4: ret
    */
    xp2::unimplemented(0x203bbc0);
}

// XP2 pending 0x227abb0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CongressAiChange">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227abb0: xorps  xmm0,xmm0
    0x227abb3: movups XMMWORD PTR [rdi],xmm0
    0x227abb6: mov    QWORD PTR [rdi+0x10],0x0
    0x227abbe: ret
    */
    xp2::unimplemented(0x227abb0);
}

// XP2 pending 0x227ac40
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CongressAiChange">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227ac40: jmp    1f293d0 <std::__1::__vector_base<GameCore::Definition::CongressAiChange const*, std::__1::allocator<GameCore::Definition::CongressAiChange const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227ac40);
}

// XP2 pending 0x228ce40
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CongressAiChange">>::push_back(const GameCore::Definition::CongressAiChange * ref) {
    /* XP2 assembly
    0x228ce40: push   rax
    0x228ce41: mov    QWORD PTR [rsp],rsi
    0x228ce45: mov    rax,QWORD PTR [rdi+0x8]
    0x228ce49: cmp    rax,QWORD PTR [rdi+0x10]
    0x228ce4d: jae    228ce5d
    0x228ce4f: mov    rcx,QWORD PTR [rsp]
    0x228ce53: mov    QWORD PTR [rax],rcx
    0x228ce56: add    QWORD PTR [rdi+0x8],0x8
    0x228ce5b: pop    rax
    0x228ce5c: ret
    0x228ce5d: mov    rsi,rsp
    0x228ce60: call   1e221e0 <void std::__1::vector<GameCore::Definition::CongressAiChange const*, std::__1::allocator<GameCore::Definition::CongressAiChange const*> >::__emplace_back_slow_path<GameCore::Definition::CongressAiChange const*>(GameCore::Definition::CongressAiChange const*&&)@plt>
    0x228ce65: pop    rax
    0x228ce66: ret
    */
    xp2::unimplemented(0x228ce40);
}

// XP2 pending 0x228d0c0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CongressAiChange">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CongressAiChange">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::CongressAiChange">> && rhs) {
    /* XP2 assembly
    0x228d0c0: push   rbx
    0x228d0c1: mov    rbx,rdi
    0x228d0c4: cmp    rbx,rsi
    0x228d0c7: je     228d0d1
    0x228d0c9: mov    rdi,rbx
    0x228d0cc: call   1ed9be0 <std::__1::vector<GameCore::Definition::CongressAiChange const*, std::__1::allocator<GameCore::Definition::CongressAiChange const*> >::__move_assign(std::__1::vector<GameCore::Definition::CongressAiChange const*, std::__1::allocator<GameCore::Definition::CongressAiChange const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228d0d1: mov    rax,rbx
    0x228d0d4: pop    rbx
    0x228d0d5: ret
    */
    xp2::unimplemented(0x228d0c0);
}

// XP2 pending 0x206de70
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticAction">>::begin() const {
    /* XP2 assembly
    0x206de70: mov    rax,QWORD PTR [rdi]
    0x206de73: ret
    */
    xp2::unimplemented(0x206de70);
}

// XP2 pending 0x206de80
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticAction">>::end() const {
    /* XP2 assembly
    0x206de80: mov    rax,QWORD PTR [rdi+0x8]
    0x206de84: ret
    */
    xp2::unimplemented(0x206de80);
}

// XP2 pending 0x206f210
uint32_t DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticAction">>::GetCount() const {
    /* XP2 assembly
    0x206f210: mov    rax,QWORD PTR [rdi+0x8]
    0x206f214: sub    rax,QWORD PTR [rdi]
    0x206f217: shr    rax,0x3
    0x206f21b: ret
    */
    xp2::unimplemented(0x206f210);
}

// XP2 pending 0x206f220
const GameCore::Definition::DiplomaticAction * DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticAction">>::At(uint32_t index) const {
    /* XP2 assembly
    0x206f220: mov    eax,esi
    0x206f222: mov    rcx,QWORD PTR [rdi+0x8]
    0x206f226: sub    rcx,QWORD PTR [rdi]
    0x206f229: sar    rcx,0x3
    0x206f22d: cmp    rcx,rax
    0x206f230: jbe    206f23a
    0x206f232: mov    rcx,QWORD PTR [rdi]
    0x206f235: mov    rax,QWORD PTR [rcx+rax*8]
    0x206f239: ret
    0x206f23a: xor    eax,eax
    0x206f23c: ret
    */
    xp2::unimplemented(0x206f220);
}

// XP2 pending 0x2278560
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticAction">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278560: xorps  xmm0,xmm0
    0x2278563: movups XMMWORD PTR [rdi],xmm0
    0x2278566: mov    QWORD PTR [rdi+0x10],0x0
    0x227856e: ret
    */
    xp2::unimplemented(0x2278560);
}

// XP2 pending 0x22785d0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticAction">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22785d0: jmp    1f55070 <std::__1::__vector_base<GameCore::Definition::DiplomaticAction const*, std::__1::allocator<GameCore::Definition::DiplomaticAction const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22785d0);
}

// XP2 pending 0x2282fd0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticAction">>::push_back(const GameCore::Definition::DiplomaticAction * ref) {
    /* XP2 assembly
    0x2282fd0: push   rax
    0x2282fd1: mov    QWORD PTR [rsp],rsi
    0x2282fd5: mov    rax,QWORD PTR [rdi+0x8]
    0x2282fd9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2282fdd: jae    2282fed
    0x2282fdf: mov    rcx,QWORD PTR [rsp]
    0x2282fe3: mov    QWORD PTR [rax],rcx
    0x2282fe6: add    QWORD PTR [rdi+0x8],0x8
    0x2282feb: pop    rax
    0x2282fec: ret
    0x2282fed: mov    rsi,rsp
    0x2282ff0: call   1eed220 <void std::__1::vector<GameCore::Definition::DiplomaticAction const*, std::__1::allocator<GameCore::Definition::DiplomaticAction const*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticAction const*>(GameCore::Definition::DiplomaticAction const*&&)@plt>
    0x2282ff5: pop    rax
    0x2282ff6: ret
    */
    xp2::unimplemented(0x2282fd0);
}

// XP2 pending 0x2283250
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticAction">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticAction">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticAction">> && rhs) {
    /* XP2 assembly
    0x2283250: push   rbx
    0x2283251: mov    rbx,rdi
    0x2283254: cmp    rbx,rsi
    0x2283257: je     2283261
    0x2283259: mov    rdi,rbx
    0x228325c: call   1ea7ea0 <std::__1::vector<GameCore::Definition::DiplomaticAction const*, std::__1::allocator<GameCore::Definition::DiplomaticAction const*> >::__move_assign(std::__1::vector<GameCore::Definition::DiplomaticAction const*, std::__1::allocator<GameCore::Definition::DiplomaticAction const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2283261: mov    rax,rbx
    0x2283264: pop    rbx
    0x2283265: ret
    */
    xp2::unimplemented(0x2283250);
}

// XP2 pending 0x2096e40
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">>::begin() const {
    /* XP2 assembly
    0x2096e40: mov    rax,QWORD PTR [rdi]
    0x2096e43: ret
    */
    xp2::unimplemented(0x2096e40);
}

// XP2 pending 0x2096e50
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">>::end() const {
    /* XP2 assembly
    0x2096e50: mov    rax,QWORD PTR [rdi+0x8]
    0x2096e54: ret
    */
    xp2::unimplemented(0x2096e50);
}

// XP2 pending 0x227a060
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227a060: xorps  xmm0,xmm0
    0x227a063: movups XMMWORD PTR [rdi],xmm0
    0x227a066: mov    QWORD PTR [rdi+0x10],0x0
    0x227a06e: ret
    */
    xp2::unimplemented(0x227a060);
}

// XP2 pending 0x227a0c0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227a0c0: jmp    1e56a90 <std::__1::__vector_base<GameCore::Definition::DiplomaticStartState const*, std::__1::allocator<GameCore::Definition::DiplomaticStartState const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227a0c0);
}

// XP2 pending 0x228b040
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">>::push_back(const GameCore::Definition::DiplomaticStartState * ref) {
    /* XP2 assembly
    0x228b040: push   rax
    0x228b041: mov    QWORD PTR [rsp],rsi
    0x228b045: mov    rax,QWORD PTR [rdi+0x8]
    0x228b049: cmp    rax,QWORD PTR [rdi+0x10]
    0x228b04d: jae    228b05d
    0x228b04f: mov    rcx,QWORD PTR [rsp]
    0x228b053: mov    QWORD PTR [rax],rcx
    0x228b056: add    QWORD PTR [rdi+0x8],0x8
    0x228b05b: pop    rax
    0x228b05c: ret
    0x228b05d: mov    rsi,rsp
    0x228b060: call   1ed8bd0 <void std::__1::vector<GameCore::Definition::DiplomaticStartState const*, std::__1::allocator<GameCore::Definition::DiplomaticStartState const*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticStartState const*>(GameCore::Definition::DiplomaticStartState const*&&)@plt>
    0x228b065: pop    rax
    0x228b066: ret
    */
    xp2::unimplemented(0x228b040);
}

// XP2 pending 0x228b2d0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStartState">> && rhs) {
    /* XP2 assembly
    0x228b2d0: push   rbx
    0x228b2d1: mov    rbx,rdi
    0x228b2d4: cmp    rbx,rsi
    0x228b2d7: je     228b2e1
    0x228b2d9: mov    rdi,rbx
    0x228b2dc: call   1e07d10 <std::__1::vector<GameCore::Definition::DiplomaticStartState const*, std::__1::allocator<GameCore::Definition::DiplomaticStartState const*> >::__move_assign(std::__1::vector<GameCore::Definition::DiplomaticStartState const*, std::__1::allocator<GameCore::Definition::DiplomaticStartState const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228b2e1: mov    rax,rbx
    0x228b2e4: pop    rbx
    0x228b2e5: ret
    */
    xp2::unimplemented(0x228b2d0);
}

// XP2 pending 0x2096f40
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticState">>::begin() const {
    /* XP2 assembly
    0x2096f40: mov    rax,QWORD PTR [rdi]
    0x2096f43: ret
    */
    xp2::unimplemented(0x2096f40);
}

// XP2 pending 0x2096f50
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticState">>::end() const {
    /* XP2 assembly
    0x2096f50: mov    rax,QWORD PTR [rdi+0x8]
    0x2096f54: ret
    */
    xp2::unimplemented(0x2096f50);
}

// XP2 pending 0x2097250
uint32_t DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticState">>::GetCount() const {
    /* XP2 assembly
    0x2097250: mov    rax,QWORD PTR [rdi+0x8]
    0x2097254: sub    rax,QWORD PTR [rdi]
    0x2097257: shr    rax,0x3
    0x209725b: ret
    */
    xp2::unimplemented(0x2097250);
}

// XP2 pending 0x2097260
bool DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticState">>::Contains(const GameCore::Definition::DiplomaticState * ref) const {
    /* XP2 assembly
    0x2097260: mov    rax,QWORD PTR [rdi]
    0x2097263: mov    rcx,QWORD PTR [rdi+0x8]
    0x2097267: cmp    rax,rcx
    0x209726a: je     2097281
    0x209726c: nop    DWORD PTR [rax+0x0]
    0x2097270: cmp    QWORD PTR [rax],rsi
    0x2097273: je     2097284
    0x2097275: add    rax,0x8
    0x2097279: cmp    rcx,rax
    0x209727c: jne    2097270
    0x209727e: xor    eax,eax
    0x2097280: ret
    0x2097281: xor    eax,eax
    0x2097283: ret
    0x2097284: mov    al,0x1
    0x2097286: ret
    */
    xp2::unimplemented(0x2097260);
}

// XP2 pending 0x227a630
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticState">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227a630: xorps  xmm0,xmm0
    0x227a633: movups XMMWORD PTR [rdi],xmm0
    0x227a636: mov    QWORD PTR [rdi+0x10],0x0
    0x227a63e: ret
    */
    xp2::unimplemented(0x227a630);
}

// XP2 pending 0x227a6f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticState">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227a6f0: jmp    1e213a0 <std::__1::__vector_base<GameCore::Definition::DiplomaticState const*, std::__1::allocator<GameCore::Definition::DiplomaticState const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227a6f0);
}

// XP2 pending 0x228bd40
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticState">>::push_back(const GameCore::Definition::DiplomaticState * ref) {
    /* XP2 assembly
    0x228bd40: push   rax
    0x228bd41: mov    QWORD PTR [rsp],rsi
    0x228bd45: mov    rax,QWORD PTR [rdi+0x8]
    0x228bd49: cmp    rax,QWORD PTR [rdi+0x10]
    0x228bd4d: jae    228bd5d
    0x228bd4f: mov    rcx,QWORD PTR [rsp]
    0x228bd53: mov    QWORD PTR [rax],rcx
    0x228bd56: add    QWORD PTR [rdi+0x8],0x8
    0x228bd5b: pop    rax
    0x228bd5c: ret
    0x228bd5d: mov    rsi,rsp
    0x228bd60: call   1ee2800 <void std::__1::vector<GameCore::Definition::DiplomaticState const*, std::__1::allocator<GameCore::Definition::DiplomaticState const*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticState const*>(GameCore::Definition::DiplomaticState const*&&)@plt>
    0x228bd65: pop    rax
    0x228bd66: ret
    */
    xp2::unimplemented(0x228bd40);
}

// XP2 pending 0x228bfd0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticState">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticState">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticState">> && rhs) {
    /* XP2 assembly
    0x228bfd0: push   rbx
    0x228bfd1: mov    rbx,rdi
    0x228bfd4: cmp    rbx,rsi
    0x228bfd7: je     228bfe1
    0x228bfd9: mov    rdi,rbx
    0x228bfdc: call   1ec7f30 <std::__1::vector<GameCore::Definition::DiplomaticState const*, std::__1::allocator<GameCore::Definition::DiplomaticState const*> >::__move_assign(std::__1::vector<GameCore::Definition::DiplomaticState const*, std::__1::allocator<GameCore::Definition::DiplomaticState const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228bfe1: mov    rax,rbx
    0x228bfe4: pop    rbx
    0x228bfe5: ret
    */
    xp2::unimplemented(0x228bfd0);
}

// XP2 pending 0x208c4b0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">>::begin() const {
    /* XP2 assembly
    0x208c4b0: mov    rax,QWORD PTR [rdi]
    0x208c4b3: ret
    */
    xp2::unimplemented(0x208c4b0);
}

// XP2 pending 0x208c4c0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateAction>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">>::end() const {
    /* XP2 assembly
    0x208c4c0: mov    rax,QWORD PTR [rdi+0x8]
    0x208c4c4: ret
    */
    xp2::unimplemented(0x208c4c0);
}

// XP2 pending 0x227a840
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227a840: xorps  xmm0,xmm0
    0x227a843: movups XMMWORD PTR [rdi],xmm0
    0x227a846: mov    QWORD PTR [rdi+0x10],0x0
    0x227a84e: ret
    */
    xp2::unimplemented(0x227a840);
}

// XP2 pending 0x227a8d0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227a8d0: jmp    1e7aed0 <std::__1::__vector_base<GameCore::Definition::DiplomaticStateAction const*, std::__1::allocator<GameCore::Definition::DiplomaticStateAction const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227a8d0);
}

// XP2 pending 0x228c270
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">>::push_back(const GameCore::Definition::DiplomaticStateAction * ref) {
    /* XP2 assembly
    0x228c270: push   rax
    0x228c271: mov    QWORD PTR [rsp],rsi
    0x228c275: mov    rax,QWORD PTR [rdi+0x8]
    0x228c279: cmp    rax,QWORD PTR [rdi+0x10]
    0x228c27d: jae    228c28d
    0x228c27f: mov    rcx,QWORD PTR [rsp]
    0x228c283: mov    QWORD PTR [rax],rcx
    0x228c286: add    QWORD PTR [rdi+0x8],0x8
    0x228c28b: pop    rax
    0x228c28c: ret
    0x228c28d: mov    rsi,rsp
    0x228c290: call   1fb4340 <void std::__1::vector<GameCore::Definition::DiplomaticStateAction const*, std::__1::allocator<GameCore::Definition::DiplomaticStateAction const*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticStateAction const*>(GameCore::Definition::DiplomaticStateAction const*&&)@plt>
    0x228c295: pop    rax
    0x228c296: ret
    */
    xp2::unimplemented(0x228c270);
}

// XP2 pending 0x228c500
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateAction">> && rhs) {
    /* XP2 assembly
    0x228c500: push   rbx
    0x228c501: mov    rbx,rdi
    0x228c504: cmp    rbx,rsi
    0x228c507: je     228c511
    0x228c509: mov    rdi,rbx
    0x228c50c: call   1eee2a0 <std::__1::vector<GameCore::Definition::DiplomaticStateAction const*, std::__1::allocator<GameCore::Definition::DiplomaticStateAction const*> >::__move_assign(std::__1::vector<GameCore::Definition::DiplomaticStateAction const*, std::__1::allocator<GameCore::Definition::DiplomaticStateAction const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228c511: mov    rax,rbx
    0x228c514: pop    rbx
    0x228c515: ret
    */
    xp2::unimplemented(0x228c500);
}

// XP2 pending 0x2097090
uint32_t DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::GetCount() const {
    /* XP2 assembly
    0x2097090: mov    rax,QWORD PTR [rdi+0x8]
    0x2097094: sub    rax,QWORD PTR [rdi]
    0x2097097: shr    rax,0x3
    0x209709b: ret
    */
    xp2::unimplemented(0x2097090);
}

// XP2 pending 0x2097130
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::begin() const {
    /* XP2 assembly
    0x2097130: mov    rax,QWORD PTR [rdi]
    0x2097133: ret
    */
    xp2::unimplemented(0x2097130);
}

// XP2 pending 0x2097140
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStateTransition>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::end() const {
    /* XP2 assembly
    0x2097140: mov    rax,QWORD PTR [rdi+0x8]
    0x2097144: ret
    */
    xp2::unimplemented(0x2097140);
}

// XP2 pending 0x227a850
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227a850: xorps  xmm0,xmm0
    0x227a853: movups XMMWORD PTR [rdi],xmm0
    0x227a856: mov    QWORD PTR [rdi+0x10],0x0
    0x227a85e: ret
    */
    xp2::unimplemented(0x227a850);
}

// XP2 pending 0x227a8e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227a8e0: jmp    1f864f0 <std::__1::__vector_base<GameCore::Definition::DiplomaticStateTransition const*, std::__1::allocator<GameCore::Definition::DiplomaticStateTransition const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227a8e0);
}

// XP2 pending 0x228c5f0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::push_back(const GameCore::Definition::DiplomaticStateTransition * ref) {
    /* XP2 assembly
    0x228c5f0: push   rax
    0x228c5f1: mov    QWORD PTR [rsp],rsi
    0x228c5f5: mov    rax,QWORD PTR [rdi+0x8]
    0x228c5f9: cmp    rax,QWORD PTR [rdi+0x10]
    0x228c5fd: jae    228c60d
    0x228c5ff: mov    rcx,QWORD PTR [rsp]
    0x228c603: mov    QWORD PTR [rax],rcx
    0x228c606: add    QWORD PTR [rdi+0x8],0x8
    0x228c60b: pop    rax
    0x228c60c: ret
    0x228c60d: mov    rsi,rsp
    0x228c610: call   1e91ec0 <void std::__1::vector<GameCore::Definition::DiplomaticStateTransition const*, std::__1::allocator<GameCore::Definition::DiplomaticStateTransition const*> >::__emplace_back_slow_path<GameCore::Definition::DiplomaticStateTransition const*>(GameCore::Definition::DiplomaticStateTransition const*&&)@plt>
    0x228c615: pop    rax
    0x228c616: ret
    */
    xp2::unimplemented(0x228c5f0);
}

// XP2 pending 0x228c880
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DiplomaticStateTransition">> && rhs) {
    /* XP2 assembly
    0x228c880: push   rbx
    0x228c881: mov    rbx,rdi
    0x228c884: cmp    rbx,rsi
    0x228c887: je     228c891
    0x228c889: mov    rdi,rbx
    0x228c88c: call   1e1eda0 <std::__1::vector<GameCore::Definition::DiplomaticStateTransition const*, std::__1::allocator<GameCore::Definition::DiplomaticStateTransition const*> >::__move_assign(std::__1::vector<GameCore::Definition::DiplomaticStateTransition const*, std::__1::allocator<GameCore::Definition::DiplomaticStateTransition const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228c891: mov    rax,rbx
    0x228c894: pop    rbx
    0x228c895: ret
    */
    xp2::unimplemented(0x228c880);
}

// XP2 pending 0x203bb80
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Discussion">>::begin() const {
    /* XP2 assembly
    0x203bb80: mov    rax,QWORD PTR [rdi]
    0x203bb83: ret
    */
    xp2::unimplemented(0x203bb80);
}

// XP2 pending 0x203bb90
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Discussion">>::end() const {
    /* XP2 assembly
    0x203bb90: mov    rax,QWORD PTR [rdi+0x8]
    0x203bb94: ret
    */
    xp2::unimplemented(0x203bb90);
}

// XP2 pending 0x227b440
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Discussion">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b440: xorps  xmm0,xmm0
    0x227b443: movups XMMWORD PTR [rdi],xmm0
    0x227b446: mov    QWORD PTR [rdi+0x10],0x0
    0x227b44e: ret
    */
    xp2::unimplemented(0x227b440);
}

// XP2 pending 0x227b4e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Discussion">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b4e0: jmp    1e492c0 <std::__1::__vector_base<GameCore::Definition::Discussion const*, std::__1::allocator<GameCore::Definition::Discussion const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227b4e0);
}

// XP2 pending 0x2290530
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Discussion">>::push_back(const GameCore::Definition::Discussion * ref) {
    /* XP2 assembly
    0x2290530: push   rax
    0x2290531: mov    QWORD PTR [rsp],rsi
    0x2290535: mov    rax,QWORD PTR [rdi+0x8]
    0x2290539: cmp    rax,QWORD PTR [rdi+0x10]
    0x229053d: jae    229054d
    0x229053f: mov    rcx,QWORD PTR [rsp]
    0x2290543: mov    QWORD PTR [rax],rcx
    0x2290546: add    QWORD PTR [rdi+0x8],0x8
    0x229054b: pop    rax
    0x229054c: ret
    0x229054d: mov    rsi,rsp
    0x2290550: call   1f5e0a0 <void std::__1::vector<GameCore::Definition::Discussion const*, std::__1::allocator<GameCore::Definition::Discussion const*> >::__emplace_back_slow_path<GameCore::Definition::Discussion const*>(GameCore::Definition::Discussion const*&&)@plt>
    0x2290555: pop    rax
    0x2290556: ret
    */
    xp2::unimplemented(0x2290530);
}

// XP2 pending 0x22907b0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Discussion">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Discussion">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Discussion">> && rhs) {
    /* XP2 assembly
    0x22907b0: push   rbx
    0x22907b1: mov    rbx,rdi
    0x22907b4: cmp    rbx,rsi
    0x22907b7: je     22907c1
    0x22907b9: mov    rdi,rbx
    0x22907bc: call   1f03aa0 <std::__1::vector<GameCore::Definition::Discussion const*, std::__1::allocator<GameCore::Definition::Discussion const*> >::__move_assign(std::__1::vector<GameCore::Definition::Discussion const*, std::__1::allocator<GameCore::Definition::Discussion const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22907c1: mov    rax,rbx
    0x22907c4: pop    rbx
    0x22907c5: ret
    */
    xp2::unimplemented(0x22907b0);
}

// XP2 pending 0x21d5640
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District">>::begin() const {
    /* XP2 assembly
    0x21d5640: mov    rax,QWORD PTR [rdi]
    0x21d5643: ret
    */
    xp2::unimplemented(0x21d5640);
}

// XP2 pending 0x21d5650
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District">>::end() const {
    /* XP2 assembly
    0x21d5650: mov    rax,QWORD PTR [rdi+0x8]
    0x21d5654: ret
    */
    xp2::unimplemented(0x21d5650);
}

// XP2 pending 0x2279b30
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279b30: jmp    1f65ec0 <std::__1::__vector_base<GameCore::Definition::District const*, std::__1::allocator<GameCore::Definition::District const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279b30);
}

// XP2 pending 0x2288100
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District">>::push_back(const GameCore::Definition::District * ref) {
    /* XP2 assembly
    0x2288100: push   rax
    0x2288101: mov    QWORD PTR [rsp],rsi
    0x2288105: mov    rax,QWORD PTR [rdi+0x8]
    0x2288109: cmp    rax,QWORD PTR [rdi+0x10]
    0x228810d: jae    228811d
    0x228810f: mov    rcx,QWORD PTR [rsp]
    0x2288113: mov    QWORD PTR [rax],rcx
    0x2288116: add    QWORD PTR [rdi+0x8],0x8
    0x228811b: pop    rax
    0x228811c: ret
    0x228811d: mov    rsi,rsp
    0x2288120: call   1f1cba0 <void std::__1::vector<GameCore::Definition::District const*, std::__1::allocator<GameCore::Definition::District const*> >::__emplace_back_slow_path<GameCore::Definition::District const*>(GameCore::Definition::District const*&&)@plt>
    0x2288125: pop    rax
    0x2288126: ret
    */
    xp2::unimplemented(0x2288100);
}

// XP2 pending 0x2288380
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District">> && rhs) {
    /* XP2 assembly
    0x2288380: push   rbx
    0x2288381: mov    rbx,rdi
    0x2288384: cmp    rbx,rsi
    0x2288387: je     2288391
    0x2288389: mov    rdi,rbx
    0x228838c: call   1e79fa0 <std::__1::vector<GameCore::Definition::District const*, std::__1::allocator<GameCore::Definition::District const*> >::__move_assign(std::__1::vector<GameCore::Definition::District const*, std::__1::allocator<GameCore::Definition::District const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2288391: mov    rax,rbx
    0x2288394: pop    rbx
    0x2288395: ret
    */
    xp2::unimplemented(0x2288380);
}

// XP2 pending 0x20dd930
uint32_t DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DistrictReplace">>::GetCount() const {
    /* XP2 assembly
    0x20dd930: mov    rax,QWORD PTR [rdi+0x8]
    0x20dd934: sub    rax,QWORD PTR [rdi]
    0x20dd937: shr    rax,0x3
    0x20dd93b: ret
    */
    xp2::unimplemented(0x20dd930);
}

// XP2 pending 0x20dd940
const GameCore::Definition::DistrictReplace * DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DistrictReplace">>::At(uint32_t index) const {
    /* XP2 assembly
    0x20dd940: mov    eax,esi
    0x20dd942: mov    rcx,QWORD PTR [rdi+0x8]
    0x20dd946: sub    rcx,QWORD PTR [rdi]
    0x20dd949: sar    rcx,0x3
    0x20dd94d: cmp    rcx,rax
    0x20dd950: jbe    20dd95a
    0x20dd952: mov    rcx,QWORD PTR [rdi]
    0x20dd955: mov    rax,QWORD PTR [rcx+rax*8]
    0x20dd959: ret
    0x20dd95a: xor    eax,eax
    0x20dd95c: ret
    */
    xp2::unimplemented(0x20dd940);
}

// XP2 pending 0x20f3290
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DistrictReplace">>::begin() const {
    /* XP2 assembly
    0x20f3290: mov    rax,QWORD PTR [rdi]
    0x20f3293: ret
    */
    xp2::unimplemented(0x20f3290);
}

// XP2 pending 0x20f32a0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DistrictReplace">>::end() const {
    /* XP2 assembly
    0x20f32a0: mov    rax,QWORD PTR [rdi+0x8]
    0x20f32a4: ret
    */
    xp2::unimplemented(0x20f32a0);
}

// XP2 pending 0x227ad00
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DistrictReplace">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227ad00: xorps  xmm0,xmm0
    0x227ad03: movups XMMWORD PTR [rdi],xmm0
    0x227ad06: mov    QWORD PTR [rdi+0x10],0x0
    0x227ad0e: ret
    */
    xp2::unimplemented(0x227ad00);
}

// XP2 pending 0x227aea0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DistrictReplace">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227aea0: jmp    1ef3730 <std::__1::__vector_base<GameCore::Definition::DistrictReplace const*, std::__1::allocator<GameCore::Definition::DistrictReplace const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227aea0);
}

// XP2 pending 0x228f200
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DistrictReplace">>::push_back(const GameCore::Definition::DistrictReplace * ref) {
    /* XP2 assembly
    0x228f200: push   rax
    0x228f201: mov    QWORD PTR [rsp],rsi
    0x228f205: mov    rax,QWORD PTR [rdi+0x8]
    0x228f209: cmp    rax,QWORD PTR [rdi+0x10]
    0x228f20d: jae    228f21d
    0x228f20f: mov    rcx,QWORD PTR [rsp]
    0x228f213: mov    QWORD PTR [rax],rcx
    0x228f216: add    QWORD PTR [rdi+0x8],0x8
    0x228f21b: pop    rax
    0x228f21c: ret
    0x228f21d: mov    rsi,rsp
    0x228f220: call   1e79440 <void std::__1::vector<GameCore::Definition::DistrictReplace const*, std::__1::allocator<GameCore::Definition::DistrictReplace const*> >::__emplace_back_slow_path<GameCore::Definition::DistrictReplace const*>(GameCore::Definition::DistrictReplace const*&&)@plt>
    0x228f225: pop    rax
    0x228f226: ret
    */
    xp2::unimplemented(0x228f200);
}

// XP2 pending 0x228f490
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DistrictReplace">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DistrictReplace">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::DistrictReplace">> && rhs) {
    /* XP2 assembly
    0x228f490: push   rbx
    0x228f491: mov    rbx,rdi
    0x228f494: cmp    rbx,rsi
    0x228f497: je     228f4a1
    0x228f499: mov    rdi,rbx
    0x228f49c: call   1fb00d0 <std::__1::vector<GameCore::Definition::DistrictReplace const*, std::__1::allocator<GameCore::Definition::DistrictReplace const*> >::__move_assign(std::__1::vector<GameCore::Definition::DistrictReplace const*, std::__1::allocator<GameCore::Definition::DistrictReplace const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228f4a1: mov    rax,rbx
    0x228f4a4: pop    rbx
    0x228f4a5: ret
    */
    xp2::unimplemented(0x228f490);
}

// XP2 pending 0x21d5800
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::begin() const {
    /* XP2 assembly
    0x21d5800: mov    rax,QWORD PTR [rdi]
    0x21d5803: ret
    */
    xp2::unimplemented(0x21d5800);
}

// XP2 pending 0x21d5810
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::end() const {
    /* XP2 assembly
    0x21d5810: mov    rax,QWORD PTR [rdi+0x8]
    0x21d5814: ret
    */
    xp2::unimplemented(0x21d5810);
}

// XP2 pending 0x227ac80
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227ac80: xorps  xmm0,xmm0
    0x227ac83: movups XMMWORD PTR [rdi],xmm0
    0x227ac86: mov    QWORD PTR [rdi+0x10],0x0
    0x227ac8e: ret
    */
    xp2::unimplemented(0x227ac80);
}

// XP2 pending 0x227af20
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227af20: jmp    1f3df40 <std::__1::__vector_base<GameCore::Definition::District_Adjacency const*, std::__1::allocator<GameCore::Definition::District_Adjacency const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227af20);
}

// XP2 pending 0x228d5d0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::push_back(const GameCore::Definition::District_Adjacency * ref) {
    /* XP2 assembly
    0x228d5d0: push   rax
    0x228d5d1: mov    QWORD PTR [rsp],rsi
    0x228d5d5: mov    rax,QWORD PTR [rdi+0x8]
    0x228d5d9: cmp    rax,QWORD PTR [rdi+0x10]
    0x228d5dd: jae    228d5ed
    0x228d5df: mov    rcx,QWORD PTR [rsp]
    0x228d5e3: mov    QWORD PTR [rax],rcx
    0x228d5e6: add    QWORD PTR [rdi+0x8],0x8
    0x228d5eb: pop    rax
    0x228d5ec: ret
    0x228d5ed: mov    rsi,rsp
    0x228d5f0: call   1efa400 <void std::__1::vector<GameCore::Definition::District_Adjacency const*, std::__1::allocator<GameCore::Definition::District_Adjacency const*> >::__emplace_back_slow_path<GameCore::Definition::District_Adjacency const*>(GameCore::Definition::District_Adjacency const*&&)@plt>
    0x228d5f5: pop    rax
    0x228d5f6: ret
    */
    xp2::unimplemented(0x228d5d0);
}

// XP2 pending 0x228d860
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_Adjacency">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_Adjacency">> && rhs) {
    /* XP2 assembly
    0x228d860: push   rbx
    0x228d861: mov    rbx,rdi
    0x228d864: cmp    rbx,rsi
    0x228d867: je     228d871
    0x228d869: mov    rdi,rbx
    0x228d86c: call   1e3b630 <std::__1::vector<GameCore::Definition::District_Adjacency const*, std::__1::allocator<GameCore::Definition::District_Adjacency const*> >::__move_assign(std::__1::vector<GameCore::Definition::District_Adjacency const*, std::__1::allocator<GameCore::Definition::District_Adjacency const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228d871: mov    rax,rbx
    0x228d874: pop    rbx
    0x228d875: ret
    */
    xp2::unimplemented(0x228d860);
}

// XP2 pending 0x290b490
uint32_t DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_Adjacency">>::GetCount() const {
    /* XP2 assembly
    0x290b490: mov    rax,QWORD PTR [rdi+0x8]
    0x290b494: sub    rax,QWORD PTR [rdi]
    0x290b497: shr    rax,0x3
    0x290b49b: ret
    */
    xp2::unimplemented(0x290b490);
}

// XP2 pending 0x227aca0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227aca0: xorps  xmm0,xmm0
    0x227aca3: movups XMMWORD PTR [rdi],xmm0
    0x227aca6: mov    QWORD PTR [rdi+0x10],0x0
    0x227acae: ret
    */
    xp2::unimplemented(0x227aca0);
}

// XP2 pending 0x227af00
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227af00: jmp    1e3ba60 <std::__1::__vector_base<GameCore::Definition::District_CitizenGreatPersonPoint const*, std::__1::allocator<GameCore::Definition::District_CitizenGreatPersonPoint const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227af00);
}

// XP2 pending 0x228dd00
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">>::push_back(const GameCore::Definition::District_CitizenGreatPersonPoint * ref) {
    /* XP2 assembly
    0x228dd00: push   rax
    0x228dd01: mov    QWORD PTR [rsp],rsi
    0x228dd05: mov    rax,QWORD PTR [rdi+0x8]
    0x228dd09: cmp    rax,QWORD PTR [rdi+0x10]
    0x228dd0d: jae    228dd1d
    0x228dd0f: mov    rcx,QWORD PTR [rsp]
    0x228dd13: mov    QWORD PTR [rax],rcx
    0x228dd16: add    QWORD PTR [rdi+0x8],0x8
    0x228dd1b: pop    rax
    0x228dd1c: ret
    0x228dd1d: mov    rsi,rsp
    0x228dd20: call   1e8a440 <void std::__1::vector<GameCore::Definition::District_CitizenGreatPersonPoint const*, std::__1::allocator<GameCore::Definition::District_CitizenGreatPersonPoint const*> >::__emplace_back_slow_path<GameCore::Definition::District_CitizenGreatPersonPoint const*>(GameCore::Definition::District_CitizenGreatPersonPoint const*&&)@plt>
    0x228dd25: pop    rax
    0x228dd26: ret
    */
    xp2::unimplemented(0x228dd00);
}

// XP2 pending 0x228df90
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_CitizenGreatPersonPoint">> && rhs) {
    /* XP2 assembly
    0x228df90: push   rbx
    0x228df91: mov    rbx,rdi
    0x228df94: cmp    rbx,rsi
    0x228df97: je     228dfa1
    0x228df99: mov    rdi,rbx
    0x228df9c: call   1f1bef0 <std::__1::vector<GameCore::Definition::District_CitizenGreatPersonPoint const*, std::__1::allocator<GameCore::Definition::District_CitizenGreatPersonPoint const*> >::__move_assign(std::__1::vector<GameCore::Definition::District_CitizenGreatPersonPoint const*, std::__1::allocator<GameCore::Definition::District_CitizenGreatPersonPoint const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228dfa1: mov    rax,rbx
    0x228dfa4: pop    rbx
    0x228dfa5: ret
    */
    xp2::unimplemented(0x228df90);
}

// XP2 pending 0x227acb0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227acb0: xorps  xmm0,xmm0
    0x227acb3: movups XMMWORD PTR [rdi],xmm0
    0x227acb6: mov    QWORD PTR [rdi+0x10],0x0
    0x227acbe: ret
    */
    xp2::unimplemented(0x227acb0);
}

// XP2 pending 0x227aef0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227aef0: jmp    1f122a0 <std::__1::__vector_base<GameCore::Definition::District_CitizenYieldChange const*, std::__1::allocator<GameCore::Definition::District_CitizenYieldChange const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227aef0);
}

// XP2 pending 0x228e080
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">>::push_back(const GameCore::Definition::District_CitizenYieldChange * ref) {
    /* XP2 assembly
    0x228e080: push   rax
    0x228e081: mov    QWORD PTR [rsp],rsi
    0x228e085: mov    rax,QWORD PTR [rdi+0x8]
    0x228e089: cmp    rax,QWORD PTR [rdi+0x10]
    0x228e08d: jae    228e09d
    0x228e08f: mov    rcx,QWORD PTR [rsp]
    0x228e093: mov    QWORD PTR [rax],rcx
    0x228e096: add    QWORD PTR [rdi+0x8],0x8
    0x228e09b: pop    rax
    0x228e09c: ret
    0x228e09d: mov    rsi,rsp
    0x228e0a0: call   1f41ca0 <void std::__1::vector<GameCore::Definition::District_CitizenYieldChange const*, std::__1::allocator<GameCore::Definition::District_CitizenYieldChange const*> >::__emplace_back_slow_path<GameCore::Definition::District_CitizenYieldChange const*>(GameCore::Definition::District_CitizenYieldChange const*&&)@plt>
    0x228e0a5: pop    rax
    0x228e0a6: ret
    */
    xp2::unimplemented(0x228e080);
}

// XP2 pending 0x228e310
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">> && rhs) {
    /* XP2 assembly
    0x228e310: push   rbx
    0x228e311: mov    rbx,rdi
    0x228e314: cmp    rbx,rsi
    0x228e317: je     228e321
    0x228e319: mov    rdi,rbx
    0x228e31c: call   1ebae50 <std::__1::vector<GameCore::Definition::District_CitizenYieldChange const*, std::__1::allocator<GameCore::Definition::District_CitizenYieldChange const*> >::__move_assign(std::__1::vector<GameCore::Definition::District_CitizenYieldChange const*, std::__1::allocator<GameCore::Definition::District_CitizenYieldChange const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228e321: mov    rax,rbx
    0x228e324: pop    rbx
    0x228e325: ret
    */
    xp2::unimplemented(0x228e310);
}

// XP2 pending 0x2bf6920
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">>::begin() const {
    /* XP2 assembly
    0x2bf6920: mov    rax,QWORD PTR [rdi]
    0x2bf6923: ret
    */
    xp2::unimplemented(0x2bf6920);
}

// XP2 pending 0x2bf6930
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_CitizenYieldChange">>::end() const {
    /* XP2 assembly
    0x2bf6930: mov    rax,QWORD PTR [rdi+0x8]
    0x2bf6934: ret
    */
    xp2::unimplemented(0x2bf6930);
}

// XP2 pending 0x21d5930
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::begin() const {
    /* XP2 assembly
    0x21d5930: mov    rax,QWORD PTR [rdi]
    0x21d5933: ret
    */
    xp2::unimplemented(0x21d5930);
}

// XP2 pending 0x21d5940
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::end() const {
    /* XP2 assembly
    0x21d5940: mov    rax,QWORD PTR [rdi+0x8]
    0x21d5944: ret
    */
    xp2::unimplemented(0x21d5940);
}

// XP2 pending 0x227acd0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227acd0: xorps  xmm0,xmm0
    0x227acd3: movups XMMWORD PTR [rdi],xmm0
    0x227acd6: mov    QWORD PTR [rdi+0x10],0x0
    0x227acde: ret
    */
    xp2::unimplemented(0x227acd0);
}

// XP2 pending 0x227aed0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227aed0: jmp    1e8bd00 <std::__1::__vector_base<GameCore::Definition::District_GreatPersonPoint const*, std::__1::allocator<GameCore::Definition::District_GreatPersonPoint const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227aed0);
}

// XP2 pending 0x228e780
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::push_back(const GameCore::Definition::District_GreatPersonPoint * ref) {
    /* XP2 assembly
    0x228e780: push   rax
    0x228e781: mov    QWORD PTR [rsp],rsi
    0x228e785: mov    rax,QWORD PTR [rdi+0x8]
    0x228e789: cmp    rax,QWORD PTR [rdi+0x10]
    0x228e78d: jae    228e79d
    0x228e78f: mov    rcx,QWORD PTR [rsp]
    0x228e793: mov    QWORD PTR [rax],rcx
    0x228e796: add    QWORD PTR [rdi+0x8],0x8
    0x228e79b: pop    rax
    0x228e79c: ret
    0x228e79d: mov    rsi,rsp
    0x228e7a0: call   1ed3680 <void std::__1::vector<GameCore::Definition::District_GreatPersonPoint const*, std::__1::allocator<GameCore::Definition::District_GreatPersonPoint const*> >::__emplace_back_slow_path<GameCore::Definition::District_GreatPersonPoint const*>(GameCore::Definition::District_GreatPersonPoint const*&&)@plt>
    0x228e7a5: pop    rax
    0x228e7a6: ret
    */
    xp2::unimplemented(0x228e780);
}

// XP2 pending 0x228ea10
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_GreatPersonPoint">> && rhs) {
    /* XP2 assembly
    0x228ea10: push   rbx
    0x228ea11: mov    rbx,rdi
    0x228ea14: cmp    rbx,rsi
    0x228ea17: je     228ea21
    0x228ea19: mov    rdi,rbx
    0x228ea1c: call   1e2f980 <std::__1::vector<GameCore::Definition::District_GreatPersonPoint const*, std::__1::allocator<GameCore::Definition::District_GreatPersonPoint const*> >::__move_assign(std::__1::vector<GameCore::Definition::District_GreatPersonPoint const*, std::__1::allocator<GameCore::Definition::District_GreatPersonPoint const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228ea21: mov    rax,rbx
    0x228ea24: pop    rbx
    0x228ea25: ret
    */
    xp2::unimplemented(0x228ea10);
}

// XP2 pending 0x227ad10
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227ad10: xorps  xmm0,xmm0
    0x227ad13: movups XMMWORD PTR [rdi],xmm0
    0x227ad16: mov    QWORD PTR [rdi+0x10],0x0
    0x227ad1e: ret
    */
    xp2::unimplemented(0x227ad10);
}

// XP2 pending 0x227ae90
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227ae90: jmp    1e2b7a0 <std::__1::__vector_base<GameCore::Definition::District_TradeRouteYield const*, std::__1::allocator<GameCore::Definition::District_TradeRouteYield const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227ae90);
}

// XP2 pending 0x228f610
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">>::push_back(const GameCore::Definition::District_TradeRouteYield * ref) {
    /* XP2 assembly
    0x228f610: push   rax
    0x228f611: mov    QWORD PTR [rsp],rsi
    0x228f615: mov    rax,QWORD PTR [rdi+0x8]
    0x228f619: cmp    rax,QWORD PTR [rdi+0x10]
    0x228f61d: jae    228f62d
    0x228f61f: mov    rcx,QWORD PTR [rsp]
    0x228f623: mov    QWORD PTR [rax],rcx
    0x228f626: add    QWORD PTR [rdi+0x8],0x8
    0x228f62b: pop    rax
    0x228f62c: ret
    0x228f62d: mov    rsi,rsp
    0x228f630: call   1e737f0 <void std::__1::vector<GameCore::Definition::District_TradeRouteYield const*, std::__1::allocator<GameCore::Definition::District_TradeRouteYield const*> >::__emplace_back_slow_path<GameCore::Definition::District_TradeRouteYield const*>(GameCore::Definition::District_TradeRouteYield const*&&)@plt>
    0x228f635: pop    rax
    0x228f636: ret
    */
    xp2::unimplemented(0x228f610);
}

// XP2 pending 0x228f8a0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::District_TradeRouteYield">> && rhs) {
    /* XP2 assembly
    0x228f8a0: push   rbx
    0x228f8a1: mov    rbx,rdi
    0x228f8a4: cmp    rbx,rsi
    0x228f8a7: je     228f8b1
    0x228f8a9: mov    rdi,rbx
    0x228f8ac: call   1f1ff00 <std::__1::vector<GameCore::Definition::District_TradeRouteYield const*, std::__1::allocator<GameCore::Definition::District_TradeRouteYield const*> >::__move_assign(std::__1::vector<GameCore::Definition::District_TradeRouteYield const*, std::__1::allocator<GameCore::Definition::District_TradeRouteYield const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228f8b1: mov    rax,rbx
    0x228f8b4: pop    rbx
    0x228f8b5: ret
    */
    xp2::unimplemented(0x228f8a0);
}

// XP2 pending 0x227b320
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b320: xorps  xmm0,xmm0
    0x227b323: movups XMMWORD PTR [rdi],xmm0
    0x227b326: mov    QWORD PTR [rdi+0x10],0x0
    0x227b32e: ret
    */
    xp2::unimplemented(0x227b320);
}

// XP2 pending 0x227b3f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b3f0: jmp    1e9ffa0 <std::__1::__vector_base<GameCore::Definition::EmergencyBuff const*, std::__1::allocator<GameCore::Definition::EmergencyBuff const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227b3f0);
}

// XP2 pending 0x228fd30
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">>::push_back(const GameCore::Definition::EmergencyBuff * ref) {
    /* XP2 assembly
    0x228fd30: push   rax
    0x228fd31: mov    QWORD PTR [rsp],rsi
    0x228fd35: mov    rax,QWORD PTR [rdi+0x8]
    0x228fd39: cmp    rax,QWORD PTR [rdi+0x10]
    0x228fd3d: jae    228fd4d
    0x228fd3f: mov    rcx,QWORD PTR [rsp]
    0x228fd43: mov    QWORD PTR [rax],rcx
    0x228fd46: add    QWORD PTR [rdi+0x8],0x8
    0x228fd4b: pop    rax
    0x228fd4c: ret
    0x228fd4d: mov    rsi,rsp
    0x228fd50: call   1eda0f0 <void std::__1::vector<GameCore::Definition::EmergencyBuff const*, std::__1::allocator<GameCore::Definition::EmergencyBuff const*> >::__emplace_back_slow_path<GameCore::Definition::EmergencyBuff const*>(GameCore::Definition::EmergencyBuff const*&&)@plt>
    0x228fd55: pop    rax
    0x228fd56: ret
    */
    xp2::unimplemented(0x228fd30);
}

// XP2 pending 0x228ffc0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">> && rhs) {
    /* XP2 assembly
    0x228ffc0: push   rbx
    0x228ffc1: mov    rbx,rdi
    0x228ffc4: cmp    rbx,rsi
    0x228ffc7: je     228ffd1
    0x228ffc9: mov    rdi,rbx
    0x228ffcc: call   1eb8810 <std::__1::vector<GameCore::Definition::EmergencyBuff const*, std::__1::allocator<GameCore::Definition::EmergencyBuff const*> >::__move_assign(std::__1::vector<GameCore::Definition::EmergencyBuff const*, std::__1::allocator<GameCore::Definition::EmergencyBuff const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228ffd1: mov    rax,rbx
    0x228ffd4: pop    rbx
    0x228ffd5: ret
    */
    xp2::unimplemented(0x228ffc0);
}

// XP2 pending 0x272e900
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">>::begin() const {
    /* XP2 assembly
    0x272e900: mov    rax,QWORD PTR [rdi]
    0x272e903: ret
    */
    xp2::unimplemented(0x272e900);
}

// XP2 pending 0x272e910
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyBuff">>::end() const {
    /* XP2 assembly
    0x272e910: mov    rax,QWORD PTR [rdi+0x8]
    0x272e914: ret
    */
    xp2::unimplemented(0x272e910);
}

// XP2 pending 0x227b330
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyReward">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b330: xorps  xmm0,xmm0
    0x227b333: movups XMMWORD PTR [rdi],xmm0
    0x227b336: mov    QWORD PTR [rdi+0x10],0x0
    0x227b33e: ret
    */
    xp2::unimplemented(0x227b330);
}

// XP2 pending 0x227b3e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyReward">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b3e0: jmp    1f7ad20 <std::__1::__vector_base<GameCore::Definition::EmergencyReward const*, std::__1::allocator<GameCore::Definition::EmergencyReward const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227b3e0);
}

// XP2 pending 0x22901d0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyReward">>::push_back(const GameCore::Definition::EmergencyReward * ref) {
    /* XP2 assembly
    0x22901d0: push   rax
    0x22901d1: mov    QWORD PTR [rsp],rsi
    0x22901d5: mov    rax,QWORD PTR [rdi+0x8]
    0x22901d9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22901dd: jae    22901ed
    0x22901df: mov    rcx,QWORD PTR [rsp]
    0x22901e3: mov    QWORD PTR [rax],rcx
    0x22901e6: add    QWORD PTR [rdi+0x8],0x8
    0x22901eb: pop    rax
    0x22901ec: ret
    0x22901ed: mov    rsi,rsp
    0x22901f0: call   1eabee0 <void std::__1::vector<GameCore::Definition::EmergencyReward const*, std::__1::allocator<GameCore::Definition::EmergencyReward const*> >::__emplace_back_slow_path<GameCore::Definition::EmergencyReward const*>(GameCore::Definition::EmergencyReward const*&&)@plt>
    0x22901f5: pop    rax
    0x22901f6: ret
    */
    xp2::unimplemented(0x22901d0);
}

// XP2 pending 0x2290460
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyReward">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyReward">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyReward">> && rhs) {
    /* XP2 assembly
    0x2290460: push   rbx
    0x2290461: mov    rbx,rdi
    0x2290464: cmp    rbx,rsi
    0x2290467: je     2290471
    0x2290469: mov    rdi,rbx
    0x229046c: call   1e84060 <std::__1::vector<GameCore::Definition::EmergencyReward const*, std::__1::allocator<GameCore::Definition::EmergencyReward const*> >::__move_assign(std::__1::vector<GameCore::Definition::EmergencyReward const*, std::__1::allocator<GameCore::Definition::EmergencyReward const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2290471: mov    rax,rbx
    0x2290474: pop    rbx
    0x2290475: ret
    */
    xp2::unimplemented(0x2290460);
}

// XP2 pending 0x272e960
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyReward">>::begin() const {
    /* XP2 assembly
    0x272e960: mov    rax,QWORD PTR [rdi]
    0x272e963: ret
    */
    xp2::unimplemented(0x272e960);
}

// XP2 pending 0x272e970
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyReward">>::end() const {
    /* XP2 assembly
    0x272e970: mov    rax,QWORD PTR [rdi+0x8]
    0x272e974: ret
    */
    xp2::unimplemented(0x272e970);
}

// XP2 pending 0x206ddf0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyScoreSource">>::begin() const {
    /* XP2 assembly
    0x206ddf0: mov    rax,QWORD PTR [rdi]
    0x206ddf3: ret
    */
    xp2::unimplemented(0x206ddf0);
}

// XP2 pending 0x206de00
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyScoreSource">>::end() const {
    /* XP2 assembly
    0x206de00: mov    rax,QWORD PTR [rdi+0x8]
    0x206de04: ret
    */
    xp2::unimplemented(0x206de00);
}

// XP2 pending 0x227b450
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyScoreSource">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b450: xorps  xmm0,xmm0
    0x227b453: movups XMMWORD PTR [rdi],xmm0
    0x227b456: mov    QWORD PTR [rdi+0x10],0x0
    0x227b45e: ret
    */
    xp2::unimplemented(0x227b450);
}

// XP2 pending 0x227b4d0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyScoreSource">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b4d0: jmp    1ee6980 <std::__1::__vector_base<GameCore::Definition::EmergencyScoreSource const*, std::__1::allocator<GameCore::Definition::EmergencyScoreSource const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227b4d0);
}

// XP2 pending 0x22908d0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyScoreSource">>::push_back(const GameCore::Definition::EmergencyScoreSource * ref) {
    /* XP2 assembly
    0x22908d0: push   rax
    0x22908d1: mov    QWORD PTR [rsp],rsi
    0x22908d5: mov    rax,QWORD PTR [rdi+0x8]
    0x22908d9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22908dd: jae    22908ed
    0x22908df: mov    rcx,QWORD PTR [rsp]
    0x22908e3: mov    QWORD PTR [rax],rcx
    0x22908e6: add    QWORD PTR [rdi+0x8],0x8
    0x22908eb: pop    rax
    0x22908ec: ret
    0x22908ed: mov    rsi,rsp
    0x22908f0: call   1f45ec0 <void std::__1::vector<GameCore::Definition::EmergencyScoreSource const*, std::__1::allocator<GameCore::Definition::EmergencyScoreSource const*> >::__emplace_back_slow_path<GameCore::Definition::EmergencyScoreSource const*>(GameCore::Definition::EmergencyScoreSource const*&&)@plt>
    0x22908f5: pop    rax
    0x22908f6: ret
    */
    xp2::unimplemented(0x22908d0);
}

// XP2 pending 0x2290b60
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyScoreSource">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyScoreSource">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::EmergencyScoreSource">> && rhs) {
    /* XP2 assembly
    0x2290b60: push   rbx
    0x2290b61: mov    rbx,rdi
    0x2290b64: cmp    rbx,rsi
    0x2290b67: je     2290b71
    0x2290b69: mov    rdi,rbx
    0x2290b6c: call   1f8f690 <std::__1::vector<GameCore::Definition::EmergencyScoreSource const*, std::__1::allocator<GameCore::Definition::EmergencyScoreSource const*> >::__move_assign(std::__1::vector<GameCore::Definition::EmergencyScoreSource const*, std::__1::allocator<GameCore::Definition::EmergencyScoreSource const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2290b71: mov    rax,rbx
    0x2290b74: pop    rbx
    0x2290b75: ret
    */
    xp2::unimplemented(0x2290b60);
}

// XP2 pending 0x227acc0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227acc0: xorps  xmm0,xmm0
    0x227acc3: movups XMMWORD PTR [rdi],xmm0
    0x227acc6: mov    QWORD PTR [rdi+0x10],0x0
    0x227acce: ret
    */
    xp2::unimplemented(0x227acc0);
}

// XP2 pending 0x227aee0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227aee0: jmp    1e4b1c0 <std::__1::__vector_base<GameCore::Definition::ExcludedDistrict const*, std::__1::allocator<GameCore::Definition::ExcludedDistrict const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227aee0);
}

// XP2 pending 0x228e400
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">>::push_back(const GameCore::Definition::ExcludedDistrict * ref) {
    /* XP2 assembly
    0x228e400: push   rax
    0x228e401: mov    QWORD PTR [rsp],rsi
    0x228e405: mov    rax,QWORD PTR [rdi+0x8]
    0x228e409: cmp    rax,QWORD PTR [rdi+0x10]
    0x228e40d: jae    228e41d
    0x228e40f: mov    rcx,QWORD PTR [rsp]
    0x228e413: mov    QWORD PTR [rax],rcx
    0x228e416: add    QWORD PTR [rdi+0x8],0x8
    0x228e41b: pop    rax
    0x228e41c: ret
    0x228e41d: mov    rsi,rsp
    0x228e420: call   1fab3b0 <void std::__1::vector<GameCore::Definition::ExcludedDistrict const*, std::__1::allocator<GameCore::Definition::ExcludedDistrict const*> >::__emplace_back_slow_path<GameCore::Definition::ExcludedDistrict const*>(GameCore::Definition::ExcludedDistrict const*&&)@plt>
    0x228e425: pop    rax
    0x228e426: ret
    */
    xp2::unimplemented(0x228e400);
}

// XP2 pending 0x228e690
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">> && rhs) {
    /* XP2 assembly
    0x228e690: push   rbx
    0x228e691: mov    rbx,rdi
    0x228e694: cmp    rbx,rsi
    0x228e697: je     228e6a1
    0x228e699: mov    rdi,rbx
    0x228e69c: call   1eff9c0 <std::__1::vector<GameCore::Definition::ExcludedDistrict const*, std::__1::allocator<GameCore::Definition::ExcludedDistrict const*> >::__move_assign(std::__1::vector<GameCore::Definition::ExcludedDistrict const*, std::__1::allocator<GameCore::Definition::ExcludedDistrict const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228e6a1: mov    rax,rbx
    0x228e6a4: pop    rbx
    0x228e6a5: ret
    */
    xp2::unimplemented(0x228e690);
}

// XP2 pending 0x2ae4800
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">>::begin() const {
    /* XP2 assembly
    0x2ae4800: mov    rax,QWORD PTR [rdi]
    0x2ae4803: ret
    */
    xp2::unimplemented(0x2ae4800);
}

// XP2 pending 0x2ae4810
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedDistrict">>::end() const {
    /* XP2 assembly
    0x2ae4810: mov    rax,QWORD PTR [rdi+0x8]
    0x2ae4814: ret
    */
    xp2::unimplemented(0x2ae4810);
}

// XP2 pending 0x227cb80
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227cb80: xorps  xmm0,xmm0
    0x227cb83: movups XMMWORD PTR [rdi],xmm0
    0x227cb86: mov    QWORD PTR [rdi+0x10],0x0
    0x227cb8e: ret
    */
    xp2::unimplemented(0x227cb80);
}

// XP2 pending 0x227cc20
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227cc20: jmp    1e56280 <std::__1::__vector_base<GameCore::Definition::ExcludedGreatPersonClass const*, std::__1::allocator<GameCore::Definition::ExcludedGreatPersonClass const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227cc20);
}

// XP2 pending 0x2295bf0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">>::push_back(const GameCore::Definition::ExcludedGreatPersonClass * ref) {
    /* XP2 assembly
    0x2295bf0: push   rax
    0x2295bf1: mov    QWORD PTR [rsp],rsi
    0x2295bf5: mov    rax,QWORD PTR [rdi+0x8]
    0x2295bf9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2295bfd: jae    2295c0d
    0x2295bff: mov    rcx,QWORD PTR [rsp]
    0x2295c03: mov    QWORD PTR [rax],rcx
    0x2295c06: add    QWORD PTR [rdi+0x8],0x8
    0x2295c0b: pop    rax
    0x2295c0c: ret
    0x2295c0d: mov    rsi,rsp
    0x2295c10: call   1e367a0 <void std::__1::vector<GameCore::Definition::ExcludedGreatPersonClass const*, std::__1::allocator<GameCore::Definition::ExcludedGreatPersonClass const*> >::__emplace_back_slow_path<GameCore::Definition::ExcludedGreatPersonClass const*>(GameCore::Definition::ExcludedGreatPersonClass const*&&)@plt>
    0x2295c15: pop    rax
    0x2295c16: ret
    */
    xp2::unimplemented(0x2295bf0);
}

// XP2 pending 0x2295e70
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">> && rhs) {
    /* XP2 assembly
    0x2295e70: push   rbx
    0x2295e71: mov    rbx,rdi
    0x2295e74: cmp    rbx,rsi
    0x2295e77: je     2295e81
    0x2295e79: mov    rdi,rbx
    0x2295e7c: call   1f1d590 <std::__1::vector<GameCore::Definition::ExcludedGreatPersonClass const*, std::__1::allocator<GameCore::Definition::ExcludedGreatPersonClass const*> >::__move_assign(std::__1::vector<GameCore::Definition::ExcludedGreatPersonClass const*, std::__1::allocator<GameCore::Definition::ExcludedGreatPersonClass const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2295e81: mov    rax,rbx
    0x2295e84: pop    rbx
    0x2295e85: ret
    */
    xp2::unimplemented(0x2295e70);
}

// XP2 pending 0x29d3cd0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">>::begin() const {
    /* XP2 assembly
    0x29d3cd0: mov    rax,QWORD PTR [rdi]
    0x29d3cd3: ret
    */
    xp2::unimplemented(0x29d3cd0);
}

// XP2 pending 0x29d3ce0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ExcludedGreatPersonClass">>::end() const {
    /* XP2 assembly
    0x29d3ce0: mov    rax,QWORD PTR [rdi+0x8]
    0x29d3ce4: ret
    */
    xp2::unimplemented(0x29d3ce0);
}

// XP2 pending 0x21d54c0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature">>::begin() const {
    /* XP2 assembly
    0x21d54c0: mov    rax,QWORD PTR [rdi]
    0x21d54c3: ret
    */
    xp2::unimplemented(0x21d54c0);
}

// XP2 pending 0x21d54d0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature">>::end() const {
    /* XP2 assembly
    0x21d54d0: mov    rax,QWORD PTR [rdi+0x8]
    0x21d54d4: ret
    */
    xp2::unimplemented(0x21d54d0);
}

// XP2 pending 0x2278f00
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278f00: xorps  xmm0,xmm0
    0x2278f03: movups XMMWORD PTR [rdi],xmm0
    0x2278f06: mov    QWORD PTR [rdi+0x10],0x0
    0x2278f0e: ret
    */
    xp2::unimplemented(0x2278f00);
}

// XP2 pending 0x2279170
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279170: jmp    1e968c0 <std::__1::__vector_base<GameCore::Definition::Feature const*, std::__1::allocator<GameCore::Definition::Feature const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279170);
}

// XP2 pending 0x2285c60
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature">>::push_back(const GameCore::Definition::Feature * ref) {
    /* XP2 assembly
    0x2285c60: push   rax
    0x2285c61: mov    QWORD PTR [rsp],rsi
    0x2285c65: mov    rax,QWORD PTR [rdi+0x8]
    0x2285c69: cmp    rax,QWORD PTR [rdi+0x10]
    0x2285c6d: jae    2285c7d
    0x2285c6f: mov    rcx,QWORD PTR [rsp]
    0x2285c73: mov    QWORD PTR [rax],rcx
    0x2285c76: add    QWORD PTR [rdi+0x8],0x8
    0x2285c7b: pop    rax
    0x2285c7c: ret
    0x2285c7d: mov    rsi,rsp
    0x2285c80: call   1f731b0 <void std::__1::vector<GameCore::Definition::Feature const*, std::__1::allocator<GameCore::Definition::Feature const*> >::__emplace_back_slow_path<GameCore::Definition::Feature const*>(GameCore::Definition::Feature const*&&)@plt>
    0x2285c85: pop    rax
    0x2285c86: ret
    */
    xp2::unimplemented(0x2285c60);
}

// XP2 pending 0x2285ee0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature">> && rhs) {
    /* XP2 assembly
    0x2285ee0: push   rbx
    0x2285ee1: mov    rbx,rdi
    0x2285ee4: cmp    rbx,rsi
    0x2285ee7: je     2285ef1
    0x2285ee9: mov    rdi,rbx
    0x2285eec: call   1fafc40 <std::__1::vector<GameCore::Definition::Feature const*, std::__1::allocator<GameCore::Definition::Feature const*> >::__move_assign(std::__1::vector<GameCore::Definition::Feature const*, std::__1::allocator<GameCore::Definition::Feature const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2285ef1: mov    rax,rbx
    0x2285ef4: pop    rbx
    0x2285ef5: ret
    */
    xp2::unimplemented(0x2285ee0);
}

// XP2 pending 0x227bca0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227bca0: xorps  xmm0,xmm0
    0x227bca3: movups XMMWORD PTR [rdi],xmm0
    0x227bca6: mov    QWORD PTR [rdi+0x10],0x0
    0x227bcae: ret
    */
    xp2::unimplemented(0x227bca0);
}

// XP2 pending 0x227be20
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227be20: jmp    1e13d70 <std::__1::__vector_base<GameCore::Definition::Feature_AdjacentYield const*, std::__1::allocator<GameCore::Definition::Feature_AdjacentYield const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227be20);
}

// XP2 pending 0x2292aa0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">>::push_back(const GameCore::Definition::Feature_AdjacentYield * ref) {
    /* XP2 assembly
    0x2292aa0: push   rax
    0x2292aa1: mov    QWORD PTR [rsp],rsi
    0x2292aa5: mov    rax,QWORD PTR [rdi+0x8]
    0x2292aa9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2292aad: jae    2292abd
    0x2292aaf: mov    rcx,QWORD PTR [rsp]
    0x2292ab3: mov    QWORD PTR [rax],rcx
    0x2292ab6: add    QWORD PTR [rdi+0x8],0x8
    0x2292abb: pop    rax
    0x2292abc: ret
    0x2292abd: mov    rsi,rsp
    0x2292ac0: call   1e01e70 <void std::__1::vector<GameCore::Definition::Feature_AdjacentYield const*, std::__1::allocator<GameCore::Definition::Feature_AdjacentYield const*> >::__emplace_back_slow_path<GameCore::Definition::Feature_AdjacentYield const*>(GameCore::Definition::Feature_AdjacentYield const*&&)@plt>
    0x2292ac5: pop    rax
    0x2292ac6: ret
    */
    xp2::unimplemented(0x2292aa0);
}

// XP2 pending 0x2292d30
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">> && rhs) {
    /* XP2 assembly
    0x2292d30: push   rbx
    0x2292d31: mov    rbx,rdi
    0x2292d34: cmp    rbx,rsi
    0x2292d37: je     2292d41
    0x2292d39: mov    rdi,rbx
    0x2292d3c: call   1f14b60 <std::__1::vector<GameCore::Definition::Feature_AdjacentYield const*, std::__1::allocator<GameCore::Definition::Feature_AdjacentYield const*> >::__move_assign(std::__1::vector<GameCore::Definition::Feature_AdjacentYield const*, std::__1::allocator<GameCore::Definition::Feature_AdjacentYield const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2292d41: mov    rax,rbx
    0x2292d44: pop    rbx
    0x2292d45: ret
    */
    xp2::unimplemented(0x2292d30);
}

// XP2 pending 0x2bf6aa0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">>::begin() const {
    /* XP2 assembly
    0x2bf6aa0: mov    rax,QWORD PTR [rdi]
    0x2bf6aa3: ret
    */
    xp2::unimplemented(0x2bf6aa0);
}

// XP2 pending 0x2bf6ab0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_AdjacentYield">>::end() const {
    /* XP2 assembly
    0x2bf6ab0: mov    rax,QWORD PTR [rdi+0x8]
    0x2bf6ab4: ret
    */
    xp2::unimplemented(0x2bf6ab0);
}

// XP2 pending 0x21d6790
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_Remove">>::begin() const {
    /* XP2 assembly
    0x21d6790: mov    rax,QWORD PTR [rdi]
    0x21d6793: ret
    */
    xp2::unimplemented(0x21d6790);
}

// XP2 pending 0x21d67a0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_Remove">>::end() const {
    /* XP2 assembly
    0x21d67a0: mov    rax,QWORD PTR [rdi+0x8]
    0x21d67a4: ret
    */
    xp2::unimplemented(0x21d67a0);
}

// XP2 pending 0x227bcb0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_Remove">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227bcb0: xorps  xmm0,xmm0
    0x227bcb3: movups XMMWORD PTR [rdi],xmm0
    0x227bcb6: mov    QWORD PTR [rdi+0x10],0x0
    0x227bcbe: ret
    */
    xp2::unimplemented(0x227bcb0);
}

// XP2 pending 0x227be10
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_Remove">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227be10: jmp    1f19270 <std::__1::__vector_base<GameCore::Definition::Feature_Remove const*, std::__1::allocator<GameCore::Definition::Feature_Remove const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227be10);
}

// XP2 pending 0x2292e20
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_Remove">>::push_back(const GameCore::Definition::Feature_Remove * ref) {
    /* XP2 assembly
    0x2292e20: push   rax
    0x2292e21: mov    QWORD PTR [rsp],rsi
    0x2292e25: mov    rax,QWORD PTR [rdi+0x8]
    0x2292e29: cmp    rax,QWORD PTR [rdi+0x10]
    0x2292e2d: jae    2292e3d
    0x2292e2f: mov    rcx,QWORD PTR [rsp]
    0x2292e33: mov    QWORD PTR [rax],rcx
    0x2292e36: add    QWORD PTR [rdi+0x8],0x8
    0x2292e3b: pop    rax
    0x2292e3c: ret
    0x2292e3d: mov    rsi,rsp
    0x2292e40: call   1e41600 <void std::__1::vector<GameCore::Definition::Feature_Remove const*, std::__1::allocator<GameCore::Definition::Feature_Remove const*> >::__emplace_back_slow_path<GameCore::Definition::Feature_Remove const*>(GameCore::Definition::Feature_Remove const*&&)@plt>
    0x2292e45: pop    rax
    0x2292e46: ret
    */
    xp2::unimplemented(0x2292e20);
}

// XP2 pending 0x22930b0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_Remove">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_Remove">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_Remove">> && rhs) {
    /* XP2 assembly
    0x22930b0: push   rbx
    0x22930b1: mov    rbx,rdi
    0x22930b4: cmp    rbx,rsi
    0x22930b7: je     22930c1
    0x22930b9: mov    rdi,rbx
    0x22930bc: call   1e86790 <std::__1::vector<GameCore::Definition::Feature_Remove const*, std::__1::allocator<GameCore::Definition::Feature_Remove const*> >::__move_assign(std::__1::vector<GameCore::Definition::Feature_Remove const*, std::__1::allocator<GameCore::Definition::Feature_Remove const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22930c1: mov    rax,rbx
    0x22930c4: pop    rbx
    0x22930c5: ret
    */
    xp2::unimplemented(0x22930b0);
}

// XP2 pending 0x227bcc0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_UnitMovement">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227bcc0: xorps  xmm0,xmm0
    0x227bcc3: movups XMMWORD PTR [rdi],xmm0
    0x227bcc6: mov    QWORD PTR [rdi+0x10],0x0
    0x227bcce: ret
    */
    xp2::unimplemented(0x227bcc0);
}

// XP2 pending 0x227be00
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_UnitMovement">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227be00: jmp    1f158f0 <std::__1::__vector_base<GameCore::Definition::Feature_UnitMovement const*, std::__1::allocator<GameCore::Definition::Feature_UnitMovement const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227be00);
}

// XP2 pending 0x2293260
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_UnitMovement">>::push_back(const GameCore::Definition::Feature_UnitMovement * ref) {
    /* XP2 assembly
    0x2293260: push   rax
    0x2293261: mov    QWORD PTR [rsp],rsi
    0x2293265: mov    rax,QWORD PTR [rdi+0x8]
    0x2293269: cmp    rax,QWORD PTR [rdi+0x10]
    0x229326d: jae    229327d
    0x229326f: mov    rcx,QWORD PTR [rsp]
    0x2293273: mov    QWORD PTR [rax],rcx
    0x2293276: add    QWORD PTR [rdi+0x8],0x8
    0x229327b: pop    rax
    0x229327c: ret
    0x229327d: mov    rsi,rsp
    0x2293280: call   1e902f0 <void std::__1::vector<GameCore::Definition::Feature_UnitMovement const*, std::__1::allocator<GameCore::Definition::Feature_UnitMovement const*> >::__emplace_back_slow_path<GameCore::Definition::Feature_UnitMovement const*>(GameCore::Definition::Feature_UnitMovement const*&&)@plt>
    0x2293285: pop    rax
    0x2293286: ret
    */
    xp2::unimplemented(0x2293260);
}

// XP2 pending 0x22934f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_UnitMovement">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_UnitMovement">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_UnitMovement">> && rhs) {
    /* XP2 assembly
    0x22934f0: push   rbx
    0x22934f1: mov    rbx,rdi
    0x22934f4: cmp    rbx,rsi
    0x22934f7: je     2293501
    0x22934f9: mov    rdi,rbx
    0x22934fc: call   1e0e0d0 <std::__1::vector<GameCore::Definition::Feature_UnitMovement const*, std::__1::allocator<GameCore::Definition::Feature_UnitMovement const*> >::__move_assign(std::__1::vector<GameCore::Definition::Feature_UnitMovement const*, std::__1::allocator<GameCore::Definition::Feature_UnitMovement const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2293501: mov    rax,rbx
    0x2293504: pop    rbx
    0x2293505: ret
    */
    xp2::unimplemented(0x22934f0);
}

// XP2 pending 0x21d6730
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::begin() const {
    /* XP2 assembly
    0x21d6730: mov    rax,QWORD PTR [rdi]
    0x21d6733: ret
    */
    xp2::unimplemented(0x21d6730);
}

// XP2 pending 0x21d6740
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::end() const {
    /* XP2 assembly
    0x21d6740: mov    rax,QWORD PTR [rdi+0x8]
    0x21d6744: ret
    */
    xp2::unimplemented(0x21d6740);
}

// XP2 pending 0x227bcd0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227bcd0: xorps  xmm0,xmm0
    0x227bcd3: movups XMMWORD PTR [rdi],xmm0
    0x227bcd6: mov    QWORD PTR [rdi+0x10],0x0
    0x227bcde: ret
    */
    xp2::unimplemented(0x227bcd0);
}

// XP2 pending 0x227bdf0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227bdf0: jmp    1e6c830 <std::__1::__vector_base<GameCore::Definition::Feature_YieldChange const*, std::__1::allocator<GameCore::Definition::Feature_YieldChange const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227bdf0);
}

// XP2 pending 0x2293610
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::push_back(const GameCore::Definition::Feature_YieldChange * ref) {
    /* XP2 assembly
    0x2293610: push   rax
    0x2293611: mov    QWORD PTR [rsp],rsi
    0x2293615: mov    rax,QWORD PTR [rdi+0x8]
    0x2293619: cmp    rax,QWORD PTR [rdi+0x10]
    0x229361d: jae    229362d
    0x229361f: mov    rcx,QWORD PTR [rsp]
    0x2293623: mov    QWORD PTR [rax],rcx
    0x2293626: add    QWORD PTR [rdi+0x8],0x8
    0x229362b: pop    rax
    0x229362c: ret
    0x229362d: mov    rsi,rsp
    0x2293630: call   1e653c0 <void std::__1::vector<GameCore::Definition::Feature_YieldChange const*, std::__1::allocator<GameCore::Definition::Feature_YieldChange const*> >::__emplace_back_slow_path<GameCore::Definition::Feature_YieldChange const*>(GameCore::Definition::Feature_YieldChange const*&&)@plt>
    0x2293635: pop    rax
    0x2293636: ret
    */
    xp2::unimplemented(0x2293610);
}

// XP2 pending 0x22938a0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Feature_YieldChange">> && rhs) {
    /* XP2 assembly
    0x22938a0: push   rbx
    0x22938a1: mov    rbx,rdi
    0x22938a4: cmp    rbx,rsi
    0x22938a7: je     22938b1
    0x22938a9: mov    rdi,rbx
    0x22938ac: call   1f130d0 <std::__1::vector<GameCore::Definition::Feature_YieldChange const*, std::__1::allocator<GameCore::Definition::Feature_YieldChange const*> >::__move_assign(std::__1::vector<GameCore::Definition::Feature_YieldChange const*, std::__1::allocator<GameCore::Definition::Feature_YieldChange const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22938b1: mov    rax,rbx
    0x22938b4: pop    rbx
    0x22938b5: ret
    */
    xp2::unimplemented(0x22938a0);
}

// XP2 pending 0x227c220
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c220: xorps  xmm0,xmm0
    0x227c223: movups XMMWORD PTR [rdi],xmm0
    0x227c226: mov    QWORD PTR [rdi+0x10],0x0
    0x227c22e: ret
    */
    xp2::unimplemented(0x227c220);
}

// XP2 pending 0x227c290
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c290: jmp    1e6c7f0 <std::__1::__vector_base<GameCore::Definition::GameSpeed_Duration const*, std::__1::allocator<GameCore::Definition::GameSpeed_Duration const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227c290);
}

// XP2 pending 0x2294200
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">>::push_back(const GameCore::Definition::GameSpeed_Duration * ref) {
    /* XP2 assembly
    0x2294200: push   rax
    0x2294201: mov    QWORD PTR [rsp],rsi
    0x2294205: mov    rax,QWORD PTR [rdi+0x8]
    0x2294209: cmp    rax,QWORD PTR [rdi+0x10]
    0x229420d: jae    229421d
    0x229420f: mov    rcx,QWORD PTR [rsp]
    0x2294213: mov    QWORD PTR [rax],rcx
    0x2294216: add    QWORD PTR [rdi+0x8],0x8
    0x229421b: pop    rax
    0x229421c: ret
    0x229421d: mov    rsi,rsp
    0x2294220: call   1e9bec0 <void std::__1::vector<GameCore::Definition::GameSpeed_Duration const*, std::__1::allocator<GameCore::Definition::GameSpeed_Duration const*> >::__emplace_back_slow_path<GameCore::Definition::GameSpeed_Duration const*>(GameCore::Definition::GameSpeed_Duration const*&&)@plt>
    0x2294225: pop    rax
    0x2294226: ret
    */
    xp2::unimplemented(0x2294200);
}

// XP2 pending 0x2294490
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">> && rhs) {
    /* XP2 assembly
    0x2294490: push   rbx
    0x2294491: mov    rbx,rdi
    0x2294494: cmp    rbx,rsi
    0x2294497: je     22944a1
    0x2294499: mov    rdi,rbx
    0x229449c: call   1ed0020 <std::__1::vector<GameCore::Definition::GameSpeed_Duration const*, std::__1::allocator<GameCore::Definition::GameSpeed_Duration const*> >::__move_assign(std::__1::vector<GameCore::Definition::GameSpeed_Duration const*, std::__1::allocator<GameCore::Definition::GameSpeed_Duration const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22944a1: mov    rax,rbx
    0x22944a4: pop    rbx
    0x22944a5: ret
    */
    xp2::unimplemented(0x2294490);
}

// XP2 pending 0x2be59e0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">>::begin() const {
    /* XP2 assembly
    0x2be59e0: mov    rax,QWORD PTR [rdi]
    0x2be59e3: ret
    */
    xp2::unimplemented(0x2be59e0);
}

// XP2 pending 0x2be59f0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Duration">>::end() const {
    /* XP2 assembly
    0x2be59f0: mov    rax,QWORD PTR [rdi+0x8]
    0x2be59f4: ret
    */
    xp2::unimplemented(0x2be59f0);
}

// XP2 pending 0x227c0e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Scaling">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c0e0: xorps  xmm0,xmm0
    0x227c0e3: movups XMMWORD PTR [rdi],xmm0
    0x227c0e6: mov    QWORD PTR [rdi+0x10],0x0
    0x227c0ee: ret
    */
    xp2::unimplemented(0x227c0e0);
}

// XP2 pending 0x227c180
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Scaling">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c180: jmp    1e1dcd0 <std::__1::__vector_base<GameCore::Definition::GameSpeed_Scaling const*, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227c180);
}

// XP2 pending 0x2293ae0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Scaling">>::push_back(const GameCore::Definition::GameSpeed_Scaling * ref) {
    /* XP2 assembly
    0x2293ae0: push   rax
    0x2293ae1: mov    QWORD PTR [rsp],rsi
    0x2293ae5: mov    rax,QWORD PTR [rdi+0x8]
    0x2293ae9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2293aed: jae    2293afd
    0x2293aef: mov    rcx,QWORD PTR [rsp]
    0x2293af3: mov    QWORD PTR [rax],rcx
    0x2293af6: add    QWORD PTR [rdi+0x8],0x8
    0x2293afb: pop    rax
    0x2293afc: ret
    0x2293afd: mov    rsi,rsp
    0x2293b00: call   1f4bae0 <void std::__1::vector<GameCore::Definition::GameSpeed_Scaling const*, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling const*> >::__emplace_back_slow_path<GameCore::Definition::GameSpeed_Scaling const*>(GameCore::Definition::GameSpeed_Scaling const*&&)@plt>
    0x2293b05: pop    rax
    0x2293b06: ret
    */
    xp2::unimplemented(0x2293ae0);
}

// XP2 pending 0x2293d70
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Scaling">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Scaling">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Scaling">> && rhs) {
    /* XP2 assembly
    0x2293d70: push   rbx
    0x2293d71: mov    rbx,rdi
    0x2293d74: cmp    rbx,rsi
    0x2293d77: je     2293d81
    0x2293d79: mov    rdi,rbx
    0x2293d7c: call   1f62cc0 <std::__1::vector<GameCore::Definition::GameSpeed_Scaling const*, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling const*> >::__move_assign(std::__1::vector<GameCore::Definition::GameSpeed_Scaling const*, std::__1::allocator<GameCore::Definition::GameSpeed_Scaling const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2293d81: mov    rax,rbx
    0x2293d84: pop    rbx
    0x2293d85: ret
    */
    xp2::unimplemented(0x2293d70);
}

// XP2 pending 0x2be59a0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Scaling">>::begin() const {
    /* XP2 assembly
    0x2be59a0: mov    rax,QWORD PTR [rdi]
    0x2be59a3: ret
    */
    xp2::unimplemented(0x2be59a0);
}

// XP2 pending 0x2be59b0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Scaling">>::end() const {
    /* XP2 assembly
    0x2be59b0: mov    rax,QWORD PTR [rdi+0x8]
    0x2be59b4: ret
    */
    xp2::unimplemented(0x2be59b0);
}

// XP2 pending 0x227c0f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c0f0: xorps  xmm0,xmm0
    0x227c0f3: movups XMMWORD PTR [rdi],xmm0
    0x227c0f6: mov    QWORD PTR [rdi+0x10],0x0
    0x227c0fe: ret
    */
    xp2::unimplemented(0x227c0f0);
}

// XP2 pending 0x227c170
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c170: jmp    1e35a60 <std::__1::__vector_base<GameCore::Definition::GameSpeed_Turn const*, std::__1::allocator<GameCore::Definition::GameSpeed_Turn const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227c170);
}

// XP2 pending 0x2293e60
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">>::push_back(const GameCore::Definition::GameSpeed_Turn * ref) {
    /* XP2 assembly
    0x2293e60: push   rax
    0x2293e61: mov    QWORD PTR [rsp],rsi
    0x2293e65: mov    rax,QWORD PTR [rdi+0x8]
    0x2293e69: cmp    rax,QWORD PTR [rdi+0x10]
    0x2293e6d: jae    2293e7d
    0x2293e6f: mov    rcx,QWORD PTR [rsp]
    0x2293e73: mov    QWORD PTR [rax],rcx
    0x2293e76: add    QWORD PTR [rdi+0x8],0x8
    0x2293e7b: pop    rax
    0x2293e7c: ret
    0x2293e7d: mov    rsi,rsp
    0x2293e80: call   1efc9a0 <void std::__1::vector<GameCore::Definition::GameSpeed_Turn const*, std::__1::allocator<GameCore::Definition::GameSpeed_Turn const*> >::__emplace_back_slow_path<GameCore::Definition::GameSpeed_Turn const*>(GameCore::Definition::GameSpeed_Turn const*&&)@plt>
    0x2293e85: pop    rax
    0x2293e86: ret
    */
    xp2::unimplemented(0x2293e60);
}

// XP2 pending 0x22940f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">> && rhs) {
    /* XP2 assembly
    0x22940f0: push   rbx
    0x22940f1: mov    rbx,rdi
    0x22940f4: cmp    rbx,rsi
    0x22940f7: je     2294101
    0x22940f9: mov    rdi,rbx
    0x22940fc: call   1f8dcd0 <std::__1::vector<GameCore::Definition::GameSpeed_Turn const*, std::__1::allocator<GameCore::Definition::GameSpeed_Turn const*> >::__move_assign(std::__1::vector<GameCore::Definition::GameSpeed_Turn const*, std::__1::allocator<GameCore::Definition::GameSpeed_Turn const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2294101: mov    rax,rbx
    0x2294104: pop    rbx
    0x2294105: ret
    */
    xp2::unimplemented(0x22940f0);
}

// XP2 pending 0x2667980
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">>::begin() const {
    /* XP2 assembly
    0x2667980: mov    rax,QWORD PTR [rdi]
    0x2667983: ret
    */
    xp2::unimplemented(0x2667980);
}

// XP2 pending 0x2667990
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GameSpeed_Turn">>::end() const {
    /* XP2 assembly
    0x2667990: mov    rax,QWORD PTR [rdi+0x8]
    0x2667994: ret
    */
    xp2::unimplemented(0x2667990);
}

// XP2 pending 0x227c310
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GoodyHutSubType">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c310: xorps  xmm0,xmm0
    0x227c313: movups XMMWORD PTR [rdi],xmm0
    0x227c316: mov    QWORD PTR [rdi+0x10],0x0
    0x227c31e: ret
    */
    xp2::unimplemented(0x227c310);
}

// XP2 pending 0x227c380
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GoodyHutSubType">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c380: jmp    1e4d690 <std::__1::__vector_base<GameCore::Definition::GoodyHutSubType const*, std::__1::allocator<GameCore::Definition::GoodyHutSubType const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227c380);
}

// XP2 pending 0x2294680
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GoodyHutSubType">>::push_back(const GameCore::Definition::GoodyHutSubType * ref) {
    /* XP2 assembly
    0x2294680: push   rax
    0x2294681: mov    QWORD PTR [rsp],rsi
    0x2294685: mov    rax,QWORD PTR [rdi+0x8]
    0x2294689: cmp    rax,QWORD PTR [rdi+0x10]
    0x229468d: jae    229469d
    0x229468f: mov    rcx,QWORD PTR [rsp]
    0x2294693: mov    QWORD PTR [rax],rcx
    0x2294696: add    QWORD PTR [rdi+0x8],0x8
    0x229469b: pop    rax
    0x229469c: ret
    0x229469d: mov    rsi,rsp
    0x22946a0: call   1e313a0 <void std::__1::vector<GameCore::Definition::GoodyHutSubType const*, std::__1::allocator<GameCore::Definition::GoodyHutSubType const*> >::__emplace_back_slow_path<GameCore::Definition::GoodyHutSubType const*>(GameCore::Definition::GoodyHutSubType const*&&)@plt>
    0x22946a5: pop    rax
    0x22946a6: ret
    */
    xp2::unimplemented(0x2294680);
}

// XP2 pending 0x2294910
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GoodyHutSubType">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GoodyHutSubType">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GoodyHutSubType">> && rhs) {
    /* XP2 assembly
    0x2294910: push   rbx
    0x2294911: mov    rbx,rdi
    0x2294914: cmp    rbx,rsi
    0x2294917: je     2294921
    0x2294919: mov    rdi,rbx
    0x229491c: call   1f4a310 <std::__1::vector<GameCore::Definition::GoodyHutSubType const*, std::__1::allocator<GameCore::Definition::GoodyHutSubType const*> >::__move_assign(std::__1::vector<GameCore::Definition::GoodyHutSubType const*, std::__1::allocator<GameCore::Definition::GoodyHutSubType const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2294921: mov    rax,rbx
    0x2294924: pop    rbx
    0x2294925: ret
    */
    xp2::unimplemented(0x2294910);
}

// XP2 pending 0x20363e0
uint32_t DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government">>::GetCount() const {
    /* XP2 assembly
    0x20363e0: mov    rax,QWORD PTR [rdi+0x8]
    0x20363e4: sub    rax,QWORD PTR [rdi]
    0x20363e7: shr    rax,0x3
    0x20363eb: ret
    */
    xp2::unimplemented(0x20363e0);
}

// XP2 pending 0x20363f0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government">>::begin() const {
    /* XP2 assembly
    0x20363f0: mov    rax,QWORD PTR [rdi]
    0x20363f3: ret
    */
    xp2::unimplemented(0x20363f0);
}

// XP2 pending 0x2036400
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government">>::end() const {
    /* XP2 assembly
    0x2036400: mov    rax,QWORD PTR [rdi+0x8]
    0x2036404: ret
    */
    xp2::unimplemented(0x2036400);
}

// XP2 pending 0x2279b20
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279b20: jmp    1facad0 <std::__1::__vector_base<GameCore::Definition::Government const*, std::__1::allocator<GameCore::Definition::Government const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279b20);
}

// XP2 pending 0x22884a0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government">>::push_back(const GameCore::Definition::Government * ref) {
    /* XP2 assembly
    0x22884a0: push   rax
    0x22884a1: mov    QWORD PTR [rsp],rsi
    0x22884a5: mov    rax,QWORD PTR [rdi+0x8]
    0x22884a9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22884ad: jae    22884bd
    0x22884af: mov    rcx,QWORD PTR [rsp]
    0x22884b3: mov    QWORD PTR [rax],rcx
    0x22884b6: add    QWORD PTR [rdi+0x8],0x8
    0x22884bb: pop    rax
    0x22884bc: ret
    0x22884bd: mov    rsi,rsp
    0x22884c0: call   1eccbb0 <void std::__1::vector<GameCore::Definition::Government const*, std::__1::allocator<GameCore::Definition::Government const*> >::__emplace_back_slow_path<GameCore::Definition::Government const*>(GameCore::Definition::Government const*&&)@plt>
    0x22884c5: pop    rax
    0x22884c6: ret
    */
    xp2::unimplemented(0x22884a0);
}

// XP2 pending 0x2288730
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government">> && rhs) {
    /* XP2 assembly
    0x2288730: push   rbx
    0x2288731: mov    rbx,rdi
    0x2288734: cmp    rbx,rsi
    0x2288737: je     2288741
    0x2288739: mov    rdi,rbx
    0x228873c: call   1f59e90 <std::__1::vector<GameCore::Definition::Government const*, std::__1::allocator<GameCore::Definition::Government const*> >::__move_assign(std::__1::vector<GameCore::Definition::Government const*, std::__1::allocator<GameCore::Definition::Government const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2288741: mov    rax,rbx
    0x2288744: pop    rbx
    0x2288745: ret
    */
    xp2::unimplemented(0x2288730);
}

// XP2 pending 0x21d5b80
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">>::begin() const {
    /* XP2 assembly
    0x21d5b80: mov    rax,QWORD PTR [rdi]
    0x21d5b83: ret
    */
    xp2::unimplemented(0x21d5b80);
}

// XP2 pending 0x21d5b90
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">>::end() const {
    /* XP2 assembly
    0x21d5b90: mov    rax,QWORD PTR [rdi+0x8]
    0x21d5b94: ret
    */
    xp2::unimplemented(0x21d5b90);
}

// XP2 pending 0x227c4c0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c4c0: xorps  xmm0,xmm0
    0x227c4c3: movups XMMWORD PTR [rdi],xmm0
    0x227c4c6: mov    QWORD PTR [rdi+0x10],0x0
    0x227c4ce: ret
    */
    xp2::unimplemented(0x227c4c0);
}

// XP2 pending 0x227c580
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c580: jmp    1fb2b70 <std::__1::__vector_base<GameCore::Definition::Government_SlotCount const*, std::__1::allocator<GameCore::Definition::Government_SlotCount const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227c580);
}

// XP2 pending 0x2294a20
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">>::push_back(const GameCore::Definition::Government_SlotCount * ref) {
    /* XP2 assembly
    0x2294a20: push   rax
    0x2294a21: mov    QWORD PTR [rsp],rsi
    0x2294a25: mov    rax,QWORD PTR [rdi+0x8]
    0x2294a29: cmp    rax,QWORD PTR [rdi+0x10]
    0x2294a2d: jae    2294a3d
    0x2294a2f: mov    rcx,QWORD PTR [rsp]
    0x2294a33: mov    QWORD PTR [rax],rcx
    0x2294a36: add    QWORD PTR [rdi+0x8],0x8
    0x2294a3b: pop    rax
    0x2294a3c: ret
    0x2294a3d: mov    rsi,rsp
    0x2294a40: call   1e8e6a0 <void std::__1::vector<GameCore::Definition::Government_SlotCount const*, std::__1::allocator<GameCore::Definition::Government_SlotCount const*> >::__emplace_back_slow_path<GameCore::Definition::Government_SlotCount const*>(GameCore::Definition::Government_SlotCount const*&&)@plt>
    0x2294a45: pop    rax
    0x2294a46: ret
    */
    xp2::unimplemented(0x2294a20);
}

// XP2 pending 0x2294cb0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Government_SlotCount">> && rhs) {
    /* XP2 assembly
    0x2294cb0: push   rbx
    0x2294cb1: mov    rbx,rdi
    0x2294cb4: cmp    rbx,rsi
    0x2294cb7: je     2294cc1
    0x2294cb9: mov    rdi,rbx
    0x2294cbc: call   1f5d0a0 <std::__1::vector<GameCore::Definition::Government_SlotCount const*, std::__1::allocator<GameCore::Definition::Government_SlotCount const*> >::__move_assign(std::__1::vector<GameCore::Definition::Government_SlotCount const*, std::__1::allocator<GameCore::Definition::Government_SlotCount const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2294cc1: mov    rax,rbx
    0x2294cc4: pop    rbx
    0x2294cc5: ret
    */
    xp2::unimplemented(0x2294cb0);
}

// XP2 pending 0x21d5ce0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Governor">>::begin() const {
    /* XP2 assembly
    0x21d5ce0: mov    rax,QWORD PTR [rdi]
    0x21d5ce3: ret
    */
    xp2::unimplemented(0x21d5ce0);
}

// XP2 pending 0x21d5cf0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Governor">>::end() const {
    /* XP2 assembly
    0x21d5cf0: mov    rax,QWORD PTR [rdi+0x8]
    0x21d5cf4: ret
    */
    xp2::unimplemented(0x21d5cf0);
}

// XP2 pending 0x227c8f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Governor">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c8f0: xorps  xmm0,xmm0
    0x227c8f3: movups XMMWORD PTR [rdi],xmm0
    0x227c8f6: mov    QWORD PTR [rdi+0x10],0x0
    0x227c8fe: ret
    */
    xp2::unimplemented(0x227c8f0);
}

// XP2 pending 0x227c970
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Governor">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c970: jmp    1eb4f20 <std::__1::__vector_base<GameCore::Definition::Governor const*, std::__1::allocator<GameCore::Definition::Governor const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227c970);
}

// XP2 pending 0x22956b0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Governor">>::push_back(const GameCore::Definition::Governor * ref) {
    /* XP2 assembly
    0x22956b0: push   rax
    0x22956b1: mov    QWORD PTR [rsp],rsi
    0x22956b5: mov    rax,QWORD PTR [rdi+0x8]
    0x22956b9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22956bd: jae    22956cd
    0x22956bf: mov    rcx,QWORD PTR [rsp]
    0x22956c3: mov    QWORD PTR [rax],rcx
    0x22956c6: add    QWORD PTR [rdi+0x8],0x8
    0x22956cb: pop    rax
    0x22956cc: ret
    0x22956cd: mov    rsi,rsp
    0x22956d0: call   1e13900 <void std::__1::vector<GameCore::Definition::Governor const*, std::__1::allocator<GameCore::Definition::Governor const*> >::__emplace_back_slow_path<GameCore::Definition::Governor const*>(GameCore::Definition::Governor const*&&)@plt>
    0x22956d5: pop    rax
    0x22956d6: ret
    */
    xp2::unimplemented(0x22956b0);
}

// XP2 pending 0x2295930
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Governor">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Governor">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Governor">> && rhs) {
    /* XP2 assembly
    0x2295930: push   rbx
    0x2295931: mov    rbx,rdi
    0x2295934: cmp    rbx,rsi
    0x2295937: je     2295941
    0x2295939: mov    rdi,rbx
    0x229593c: call   1f7f630 <std::__1::vector<GameCore::Definition::Governor const*, std::__1::allocator<GameCore::Definition::Governor const*> >::__move_assign(std::__1::vector<GameCore::Definition::Governor const*, std::__1::allocator<GameCore::Definition::Governor const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2295941: mov    rax,rbx
    0x2295944: pop    rbx
    0x2295945: ret
    */
    xp2::unimplemented(0x2295930);
}

// XP2 pending 0x2119300
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GovernorPromotion">>::begin() const {
    /* XP2 assembly
    0x2119300: mov    rax,QWORD PTR [rdi]
    0x2119303: ret
    */
    xp2::unimplemented(0x2119300);
}

// XP2 pending 0x2119310
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GovernorPromotion">>::end() const {
    /* XP2 assembly
    0x2119310: mov    rax,QWORD PTR [rdi+0x8]
    0x2119314: ret
    */
    xp2::unimplemented(0x2119310);
}

// XP2 pending 0x227c740
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GovernorPromotion">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c740: xorps  xmm0,xmm0
    0x227c743: movups XMMWORD PTR [rdi],xmm0
    0x227c746: mov    QWORD PTR [rdi+0x10],0x0
    0x227c74e: ret
    */
    xp2::unimplemented(0x227c740);
}

// XP2 pending 0x227c800
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GovernorPromotion">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c800: jmp    1e173a0 <std::__1::__vector_base<GameCore::Definition::GovernorPromotion const*, std::__1::allocator<GameCore::Definition::GovernorPromotion const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227c800);
}

// XP2 pending 0x2294f90
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GovernorPromotion">>::push_back(const GameCore::Definition::GovernorPromotion * ref) {
    /* XP2 assembly
    0x2294f90: push   rax
    0x2294f91: mov    QWORD PTR [rsp],rsi
    0x2294f95: mov    rax,QWORD PTR [rdi+0x8]
    0x2294f99: cmp    rax,QWORD PTR [rdi+0x10]
    0x2294f9d: jae    2294fad
    0x2294f9f: mov    rcx,QWORD PTR [rsp]
    0x2294fa3: mov    QWORD PTR [rax],rcx
    0x2294fa6: add    QWORD PTR [rdi+0x8],0x8
    0x2294fab: pop    rax
    0x2294fac: ret
    0x2294fad: mov    rsi,rsp
    0x2294fb0: call   1ed0a70 <void std::__1::vector<GameCore::Definition::GovernorPromotion const*, std::__1::allocator<GameCore::Definition::GovernorPromotion const*> >::__emplace_back_slow_path<GameCore::Definition::GovernorPromotion const*>(GameCore::Definition::GovernorPromotion const*&&)@plt>
    0x2294fb5: pop    rax
    0x2294fb6: ret
    */
    xp2::unimplemented(0x2294f90);
}

// XP2 pending 0x2295220
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GovernorPromotion">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GovernorPromotion">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GovernorPromotion">> && rhs) {
    /* XP2 assembly
    0x2295220: push   rbx
    0x2295221: mov    rbx,rdi
    0x2295224: cmp    rbx,rsi
    0x2295227: je     2295231
    0x2295229: mov    rdi,rbx
    0x229522c: call   1f7a030 <std::__1::vector<GameCore::Definition::GovernorPromotion const*, std::__1::allocator<GameCore::Definition::GovernorPromotion const*> >::__move_assign(std::__1::vector<GameCore::Definition::GovernorPromotion const*, std::__1::allocator<GameCore::Definition::GovernorPromotion const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2295231: mov    rax,rbx
    0x2295234: pop    rbx
    0x2295235: ret
    */
    xp2::unimplemented(0x2295220);
}

// XP2 pending 0x203b8d0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork">>::begin() const {
    /* XP2 assembly
    0x203b8d0: mov    rax,QWORD PTR [rdi]
    0x203b8d3: ret
    */
    xp2::unimplemented(0x203b8d0);
}

// XP2 pending 0x203b8e0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork">>::end() const {
    /* XP2 assembly
    0x203b8e0: mov    rax,QWORD PTR [rdi+0x8]
    0x203b8e4: ret
    */
    xp2::unimplemented(0x203b8e0);
}

// XP2 pending 0x227cc50
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227cc50: xorps  xmm0,xmm0
    0x227cc53: movups XMMWORD PTR [rdi],xmm0
    0x227cc56: mov    QWORD PTR [rdi+0x10],0x0
    0x227cc5e: ret
    */
    xp2::unimplemented(0x227cc50);
}

// XP2 pending 0x227cd70
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227cd70: jmp    1f64840 <std::__1::__vector_base<GameCore::Definition::GreatWork const*, std::__1::allocator<GameCore::Definition::GreatWork const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227cd70);
}

// XP2 pending 0x2296100
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork">>::push_back(const GameCore::Definition::GreatWork * ref) {
    /* XP2 assembly
    0x2296100: push   rax
    0x2296101: mov    QWORD PTR [rsp],rsi
    0x2296105: mov    rax,QWORD PTR [rdi+0x8]
    0x2296109: cmp    rax,QWORD PTR [rdi+0x10]
    0x229610d: jae    229611d
    0x229610f: mov    rcx,QWORD PTR [rsp]
    0x2296113: mov    QWORD PTR [rax],rcx
    0x2296116: add    QWORD PTR [rdi+0x8],0x8
    0x229611b: pop    rax
    0x229611c: ret
    0x229611d: mov    rsi,rsp
    0x2296120: call   1edbc30 <void std::__1::vector<GameCore::Definition::GreatWork const*, std::__1::allocator<GameCore::Definition::GreatWork const*> >::__emplace_back_slow_path<GameCore::Definition::GreatWork const*>(GameCore::Definition::GreatWork const*&&)@plt>
    0x2296125: pop    rax
    0x2296126: ret
    */
    xp2::unimplemented(0x2296100);
}

// XP2 pending 0x2296390
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork">> && rhs) {
    /* XP2 assembly
    0x2296390: push   rbx
    0x2296391: mov    rbx,rdi
    0x2296394: cmp    rbx,rsi
    0x2296397: je     22963a1
    0x2296399: mov    rdi,rbx
    0x229639c: call   1f85f60 <std::__1::vector<GameCore::Definition::GreatWork const*, std::__1::allocator<GameCore::Definition::GreatWork const*> >::__move_assign(std::__1::vector<GameCore::Definition::GreatWork const*, std::__1::allocator<GameCore::Definition::GreatWork const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22963a1: mov    rax,rbx
    0x22963a4: pop    rbx
    0x22963a5: ret
    */
    xp2::unimplemented(0x2296390);
}

// XP2 pending 0x21d5310
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWorkObjectType">>::begin() const {
    /* XP2 assembly
    0x21d5310: mov    rax,QWORD PTR [rdi]
    0x21d5313: ret
    */
    xp2::unimplemented(0x21d5310);
}

// XP2 pending 0x21d5320
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWorkObjectType">>::end() const {
    /* XP2 assembly
    0x21d5320: mov    rax,QWORD PTR [rdi+0x8]
    0x21d5324: ret
    */
    xp2::unimplemented(0x21d5320);
}

// XP2 pending 0x2279590
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWorkObjectType">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279590: xorps  xmm0,xmm0
    0x2279593: movups XMMWORD PTR [rdi],xmm0
    0x2279596: mov    QWORD PTR [rdi+0x10],0x0
    0x227959e: ret
    */
    xp2::unimplemented(0x2279590);
}

// XP2 pending 0x2279600
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWorkObjectType">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279600: jmp    1e3a400 <std::__1::__vector_base<GameCore::Definition::GreatWorkObjectType const*, std::__1::allocator<GameCore::Definition::GreatWorkObjectType const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279600);
}

// XP2 pending 0x2287730
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWorkObjectType">>::push_back(const GameCore::Definition::GreatWorkObjectType * ref) {
    /* XP2 assembly
    0x2287730: push   rax
    0x2287731: mov    QWORD PTR [rsp],rsi
    0x2287735: mov    rax,QWORD PTR [rdi+0x8]
    0x2287739: cmp    rax,QWORD PTR [rdi+0x10]
    0x228773d: jae    228774d
    0x228773f: mov    rcx,QWORD PTR [rsp]
    0x2287743: mov    QWORD PTR [rax],rcx
    0x2287746: add    QWORD PTR [rdi+0x8],0x8
    0x228774b: pop    rax
    0x228774c: ret
    0x228774d: mov    rsi,rsp
    0x2287750: call   1f93fb0 <void std::__1::vector<GameCore::Definition::GreatWorkObjectType const*, std::__1::allocator<GameCore::Definition::GreatWorkObjectType const*> >::__emplace_back_slow_path<GameCore::Definition::GreatWorkObjectType const*>(GameCore::Definition::GreatWorkObjectType const*&&)@plt>
    0x2287755: pop    rax
    0x2287756: ret
    */
    xp2::unimplemented(0x2287730);
}

// XP2 pending 0x22879c0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWorkObjectType">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWorkObjectType">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWorkObjectType">> && rhs) {
    /* XP2 assembly
    0x22879c0: push   rbx
    0x22879c1: mov    rbx,rdi
    0x22879c4: cmp    rbx,rsi
    0x22879c7: je     22879d1
    0x22879c9: mov    rdi,rbx
    0x22879cc: call   1f21a20 <std::__1::vector<GameCore::Definition::GreatWorkObjectType const*, std::__1::allocator<GameCore::Definition::GreatWorkObjectType const*> >::__move_assign(std::__1::vector<GameCore::Definition::GreatWorkObjectType const*, std::__1::allocator<GameCore::Definition::GreatWorkObjectType const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22879d1: mov    rax,rbx
    0x22879d4: pop    rbx
    0x22879d5: ret
    */
    xp2::unimplemented(0x22879c0);
}

// XP2 pending 0x20592d0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">>::begin() const {
    /* XP2 assembly
    0x20592d0: mov    rax,QWORD PTR [rdi]
    0x20592d3: ret
    */
    xp2::unimplemented(0x20592d0);
}

// XP2 pending 0x20592e0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork_YieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">>::end() const {
    /* XP2 assembly
    0x20592e0: mov    rax,QWORD PTR [rdi+0x8]
    0x20592e4: ret
    */
    xp2::unimplemented(0x20592e0);
}

// XP2 pending 0x227cda0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227cda0: xorps  xmm0,xmm0
    0x227cda3: movups XMMWORD PTR [rdi],xmm0
    0x227cda6: mov    QWORD PTR [rdi+0x10],0x0
    0x227cdae: ret
    */
    xp2::unimplemented(0x227cda0);
}

// XP2 pending 0x227ce50
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227ce50: jmp    1f50e70 <std::__1::__vector_base<GameCore::Definition::GreatWork_YieldChange const*, std::__1::allocator<GameCore::Definition::GreatWork_YieldChange const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227ce50);
}

// XP2 pending 0x2296560
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">>::push_back(const GameCore::Definition::GreatWork_YieldChange * ref) {
    /* XP2 assembly
    0x2296560: push   rax
    0x2296561: mov    QWORD PTR [rsp],rsi
    0x2296565: mov    rax,QWORD PTR [rdi+0x8]
    0x2296569: cmp    rax,QWORD PTR [rdi+0x10]
    0x229656d: jae    229657d
    0x229656f: mov    rcx,QWORD PTR [rsp]
    0x2296573: mov    QWORD PTR [rax],rcx
    0x2296576: add    QWORD PTR [rdi+0x8],0x8
    0x229657b: pop    rax
    0x229657c: ret
    0x229657d: mov    rsi,rsp
    0x2296580: call   1e10ff0 <void std::__1::vector<GameCore::Definition::GreatWork_YieldChange const*, std::__1::allocator<GameCore::Definition::GreatWork_YieldChange const*> >::__emplace_back_slow_path<GameCore::Definition::GreatWork_YieldChange const*>(GameCore::Definition::GreatWork_YieldChange const*&&)@plt>
    0x2296585: pop    rax
    0x2296586: ret
    */
    xp2::unimplemented(0x2296560);
}

// XP2 pending 0x22967f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::GreatWork_YieldChange">> && rhs) {
    /* XP2 assembly
    0x22967f0: push   rbx
    0x22967f1: mov    rbx,rdi
    0x22967f4: cmp    rbx,rsi
    0x22967f7: je     2296801
    0x22967f9: mov    rdi,rbx
    0x22967fc: call   1f8cb40 <std::__1::vector<GameCore::Definition::GreatWork_YieldChange const*, std::__1::allocator<GameCore::Definition::GreatWork_YieldChange const*> >::__move_assign(std::__1::vector<GameCore::Definition::GreatWork_YieldChange const*, std::__1::allocator<GameCore::Definition::GreatWork_YieldChange const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2296801: mov    rax,rbx
    0x2296804: pop    rbx
    0x2296805: ret
    */
    xp2::unimplemented(0x22967f0);
}

// XP2 pending 0x21d62e0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement">>::begin() const {
    /* XP2 assembly
    0x21d62e0: mov    rax,QWORD PTR [rdi]
    0x21d62e3: ret
    */
    xp2::unimplemented(0x21d62e0);
}

// XP2 pending 0x21d62f0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement">>::end() const {
    /* XP2 assembly
    0x21d62f0: mov    rax,QWORD PTR [rdi+0x8]
    0x21d62f4: ret
    */
    xp2::unimplemented(0x21d62f0);
}

// XP2 pending 0x2280b90
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280b90: jmp    1f63050 <std::__1::__vector_base<GameCore::Definition::Improvement const*, std::__1::allocator<GameCore::Definition::Improvement const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2280b90);
}

// XP2 pending 0x2321fd0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement">>::push_back(const GameCore::Definition::Improvement * ref) {
    /* XP2 assembly
    0x2321fd0: push   rax
    0x2321fd1: mov    QWORD PTR [rsp],rsi
    0x2321fd5: mov    rax,QWORD PTR [rdi+0x8]
    0x2321fd9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2321fdd: jae    2321fed
    0x2321fdf: mov    rcx,QWORD PTR [rsp]
    0x2321fe3: mov    QWORD PTR [rax],rcx
    0x2321fe6: add    QWORD PTR [rdi+0x8],0x8
    0x2321feb: pop    rax
    0x2321fec: ret
    0x2321fed: mov    rsi,rsp
    0x2321ff0: call   1e98c00 <void std::__1::vector<GameCore::Definition::Improvement const*, std::__1::allocator<GameCore::Definition::Improvement const*> >::__emplace_back_slow_path<GameCore::Definition::Improvement const*>(GameCore::Definition::Improvement const*&&)@plt>
    0x2321ff5: pop    rax
    0x2321ff6: ret
    */
    xp2::unimplemented(0x2321fd0);
}

// XP2 pending 0x2322250
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement">> && rhs) {
    /* XP2 assembly
    0x2322250: push   rbx
    0x2322251: mov    rbx,rdi
    0x2322254: cmp    rbx,rsi
    0x2322257: je     2322261
    0x2322259: mov    rdi,rbx
    0x232225c: call   1e36180 <std::__1::vector<GameCore::Definition::Improvement const*, std::__1::allocator<GameCore::Definition::Improvement const*> >::__move_assign(std::__1::vector<GameCore::Definition::Improvement const*, std::__1::allocator<GameCore::Definition::Improvement const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2322261: mov    rax,rbx
    0x2322264: pop    rbx
    0x2322265: ret
    */
    xp2::unimplemented(0x2322250);
}

// XP2 pending 0x21d5dd0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">>::begin() const {
    /* XP2 assembly
    0x21d5dd0: mov    rax,QWORD PTR [rdi]
    0x21d5dd3: ret
    */
    xp2::unimplemented(0x21d5dd0);
}

// XP2 pending 0x21d5de0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">>::end() const {
    /* XP2 assembly
    0x21d5de0: mov    rax,QWORD PTR [rdi+0x8]
    0x21d5de4: ret
    */
    xp2::unimplemented(0x21d5de0);
}

// XP2 pending 0x227d2d0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d2d0: xorps  xmm0,xmm0
    0x227d2d3: movups XMMWORD PTR [rdi],xmm0
    0x227d2d6: mov    QWORD PTR [rdi+0x10],0x0
    0x227d2de: ret
    */
    xp2::unimplemented(0x227d2d0);
}

// XP2 pending 0x227d510
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d510: jmp    1ec2150 <std::__1::__vector_base<GameCore::Definition::Improvement_Adjacency const*, std::__1::allocator<GameCore::Definition::Improvement_Adjacency const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227d510);
}

// XP2 pending 0x2296cf0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">>::push_back(const GameCore::Definition::Improvement_Adjacency * ref) {
    /* XP2 assembly
    0x2296cf0: push   rax
    0x2296cf1: mov    QWORD PTR [rsp],rsi
    0x2296cf5: mov    rax,QWORD PTR [rdi+0x8]
    0x2296cf9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2296cfd: jae    2296d0d
    0x2296cff: mov    rcx,QWORD PTR [rsp]
    0x2296d03: mov    QWORD PTR [rax],rcx
    0x2296d06: add    QWORD PTR [rdi+0x8],0x8
    0x2296d0b: pop    rax
    0x2296d0c: ret
    0x2296d0d: mov    rsi,rsp
    0x2296d10: call   1e82500 <void std::__1::vector<GameCore::Definition::Improvement_Adjacency const*, std::__1::allocator<GameCore::Definition::Improvement_Adjacency const*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_Adjacency const*>(GameCore::Definition::Improvement_Adjacency const*&&)@plt>
    0x2296d15: pop    rax
    0x2296d16: ret
    */
    xp2::unimplemented(0x2296cf0);
}

// XP2 pending 0x2296f80
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_Adjacency">> && rhs) {
    /* XP2 assembly
    0x2296f80: push   rbx
    0x2296f81: mov    rbx,rdi
    0x2296f84: cmp    rbx,rsi
    0x2296f87: je     2296f91
    0x2296f89: mov    rdi,rbx
    0x2296f8c: call   1ef0230 <std::__1::vector<GameCore::Definition::Improvement_Adjacency const*, std::__1::allocator<GameCore::Definition::Improvement_Adjacency const*> >::__move_assign(std::__1::vector<GameCore::Definition::Improvement_Adjacency const*, std::__1::allocator<GameCore::Definition::Improvement_Adjacency const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2296f91: mov    rax,rbx
    0x2296f94: pop    rbx
    0x2296f95: ret
    */
    xp2::unimplemented(0x2296f80);
}

// XP2 pending 0x227d2e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d2e0: xorps  xmm0,xmm0
    0x227d2e3: movups XMMWORD PTR [rdi],xmm0
    0x227d2e6: mov    QWORD PTR [rdi+0x10],0x0
    0x227d2ee: ret
    */
    xp2::unimplemented(0x227d2e0);
}

// XP2 pending 0x227d500
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d500: jmp    1f56700 <std::__1::__vector_base<GameCore::Definition::Improvement_BonusYieldChange const*, std::__1::allocator<GameCore::Definition::Improvement_BonusYieldChange const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227d500);
}

// XP2 pending 0x2297070
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">>::push_back(const GameCore::Definition::Improvement_BonusYieldChange * ref) {
    /* XP2 assembly
    0x2297070: push   rax
    0x2297071: mov    QWORD PTR [rsp],rsi
    0x2297075: mov    rax,QWORD PTR [rdi+0x8]
    0x2297079: cmp    rax,QWORD PTR [rdi+0x10]
    0x229707d: jae    229708d
    0x229707f: mov    rcx,QWORD PTR [rsp]
    0x2297083: mov    QWORD PTR [rax],rcx
    0x2297086: add    QWORD PTR [rdi+0x8],0x8
    0x229708b: pop    rax
    0x229708c: ret
    0x229708d: mov    rsi,rsp
    0x2297090: call   1e9f2b0 <void std::__1::vector<GameCore::Definition::Improvement_BonusYieldChange const*, std::__1::allocator<GameCore::Definition::Improvement_BonusYieldChange const*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_BonusYieldChange const*>(GameCore::Definition::Improvement_BonusYieldChange const*&&)@plt>
    0x2297095: pop    rax
    0x2297096: ret
    */
    xp2::unimplemented(0x2297070);
}

// XP2 pending 0x2297300
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">> && rhs) {
    /* XP2 assembly
    0x2297300: push   rbx
    0x2297301: mov    rbx,rdi
    0x2297304: cmp    rbx,rsi
    0x2297307: je     2297311
    0x2297309: mov    rdi,rbx
    0x229730c: call   1edac70 <std::__1::vector<GameCore::Definition::Improvement_BonusYieldChange const*, std::__1::allocator<GameCore::Definition::Improvement_BonusYieldChange const*> >::__move_assign(std::__1::vector<GameCore::Definition::Improvement_BonusYieldChange const*, std::__1::allocator<GameCore::Definition::Improvement_BonusYieldChange const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2297311: mov    rax,rbx
    0x2297314: pop    rbx
    0x2297315: ret
    */
    xp2::unimplemented(0x2297300);
}

// XP2 pending 0x2a414d0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">>::begin() const {
    /* XP2 assembly
    0x2a414d0: mov    rax,QWORD PTR [rdi]
    0x2a414d3: ret
    */
    xp2::unimplemented(0x2a414d0);
}

// XP2 pending 0x2a414e0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_BonusYieldChange">>::end() const {
    /* XP2 assembly
    0x2a414e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2a414e4: ret
    */
    xp2::unimplemented(0x2a414e0);
}

// XP2 pending 0x227d2f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d2f0: xorps  xmm0,xmm0
    0x227d2f3: movups XMMWORD PTR [rdi],xmm0
    0x227d2f6: mov    QWORD PTR [rdi+0x10],0x0
    0x227d2fe: ret
    */
    xp2::unimplemented(0x227d2f0);
}

// XP2 pending 0x227d4f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d4f0: jmp    1ecae20 <std::__1::__vector_base<GameCore::Definition::Improvement_InvalidAdjacentFeature const*, std::__1::allocator<GameCore::Definition::Improvement_InvalidAdjacentFeature const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227d4f0);
}

// XP2 pending 0x22973f0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">>::push_back(const GameCore::Definition::Improvement_InvalidAdjacentFeature * ref) {
    /* XP2 assembly
    0x22973f0: push   rax
    0x22973f1: mov    QWORD PTR [rsp],rsi
    0x22973f5: mov    rax,QWORD PTR [rdi+0x8]
    0x22973f9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22973fd: jae    229740d
    0x22973ff: mov    rcx,QWORD PTR [rsp]
    0x2297403: mov    QWORD PTR [rax],rcx
    0x2297406: add    QWORD PTR [rdi+0x8],0x8
    0x229740b: pop    rax
    0x229740c: ret
    0x229740d: mov    rsi,rsp
    0x2297410: call   1fa3960 <void std::__1::vector<GameCore::Definition::Improvement_InvalidAdjacentFeature const*, std::__1::allocator<GameCore::Definition::Improvement_InvalidAdjacentFeature const*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_InvalidAdjacentFeature const*>(GameCore::Definition::Improvement_InvalidAdjacentFeature const*&&)@plt>
    0x2297415: pop    rax
    0x2297416: ret
    */
    xp2::unimplemented(0x22973f0);
}

// XP2 pending 0x2297680
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">> && rhs) {
    /* XP2 assembly
    0x2297680: push   rbx
    0x2297681: mov    rbx,rdi
    0x2297684: cmp    rbx,rsi
    0x2297687: je     2297691
    0x2297689: mov    rdi,rbx
    0x229768c: call   1f2dee0 <std::__1::vector<GameCore::Definition::Improvement_InvalidAdjacentFeature const*, std::__1::allocator<GameCore::Definition::Improvement_InvalidAdjacentFeature const*> >::__move_assign(std::__1::vector<GameCore::Definition::Improvement_InvalidAdjacentFeature const*, std::__1::allocator<GameCore::Definition::Improvement_InvalidAdjacentFeature const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2297691: mov    rax,rbx
    0x2297694: pop    rbx
    0x2297695: ret
    */
    xp2::unimplemented(0x2297680);
}

// XP2 pending 0x2a3e480
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">>::begin() const {
    /* XP2 assembly
    0x2a3e480: mov    rax,QWORD PTR [rdi]
    0x2a3e483: ret
    */
    xp2::unimplemented(0x2a3e480);
}

// XP2 pending 0x2a3e490
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_InvalidAdjacentFeature">>::end() const {
    /* XP2 assembly
    0x2a3e490: mov    rax,QWORD PTR [rdi+0x8]
    0x2a3e494: ret
    */
    xp2::unimplemented(0x2a3e490);
}

// XP2 pending 0x21d5e40
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_Tourism">>::begin() const {
    /* XP2 assembly
    0x21d5e40: mov    rax,QWORD PTR [rdi]
    0x21d5e43: ret
    */
    xp2::unimplemented(0x21d5e40);
}

// XP2 pending 0x21d5e50
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_Tourism">>::end() const {
    /* XP2 assembly
    0x21d5e50: mov    rax,QWORD PTR [rdi+0x8]
    0x21d5e54: ret
    */
    xp2::unimplemented(0x21d5e50);
}

// XP2 pending 0x2279b10
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_Tourism">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279b10: jmp    1e17fd0 <std::__1::__vector_base<GameCore::Definition::Improvement_Tourism const*, std::__1::allocator<GameCore::Definition::Improvement_Tourism const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279b10);
}

// XP2 pending 0x2288820
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_Tourism">>::push_back(const GameCore::Definition::Improvement_Tourism * ref) {
    /* XP2 assembly
    0x2288820: push   rax
    0x2288821: mov    QWORD PTR [rsp],rsi
    0x2288825: mov    rax,QWORD PTR [rdi+0x8]
    0x2288829: cmp    rax,QWORD PTR [rdi+0x10]
    0x228882d: jae    228883d
    0x228882f: mov    rcx,QWORD PTR [rsp]
    0x2288833: mov    QWORD PTR [rax],rcx
    0x2288836: add    QWORD PTR [rdi+0x8],0x8
    0x228883b: pop    rax
    0x228883c: ret
    0x228883d: mov    rsi,rsp
    0x2288840: call   1e182c0 <void std::__1::vector<GameCore::Definition::Improvement_Tourism const*, std::__1::allocator<GameCore::Definition::Improvement_Tourism const*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_Tourism const*>(GameCore::Definition::Improvement_Tourism const*&&)@plt>
    0x2288845: pop    rax
    0x2288846: ret
    */
    xp2::unimplemented(0x2288820);
}

// XP2 pending 0x2288ab0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_Tourism">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_Tourism">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_Tourism">> && rhs) {
    /* XP2 assembly
    0x2288ab0: push   rbx
    0x2288ab1: mov    rbx,rdi
    0x2288ab4: cmp    rbx,rsi
    0x2288ab7: je     2288ac1
    0x2288ab9: mov    rdi,rbx
    0x2288abc: call   1f44570 <std::__1::vector<GameCore::Definition::Improvement_Tourism const*, std::__1::allocator<GameCore::Definition::Improvement_Tourism const*> >::__move_assign(std::__1::vector<GameCore::Definition::Improvement_Tourism const*, std::__1::allocator<GameCore::Definition::Improvement_Tourism const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2288ac1: mov    rax,rbx
    0x2288ac4: pop    rbx
    0x2288ac5: ret
    */
    xp2::unimplemented(0x2288ab0);
}

// XP2 pending 0x227d300
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d300: xorps  xmm0,xmm0
    0x227d303: movups XMMWORD PTR [rdi],xmm0
    0x227d306: mov    QWORD PTR [rdi+0x10],0x0
    0x227d30e: ret
    */
    xp2::unimplemented(0x227d300);
}

// XP2 pending 0x227d4e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d4e0: jmp    1e38340 <std::__1::__vector_base<GameCore::Definition::Improvement_ValidAdjacentResource const*, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentResource const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227d4e0);
}

// XP2 pending 0x2297830
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">>::push_back(const GameCore::Definition::Improvement_ValidAdjacentResource * ref) {
    /* XP2 assembly
    0x2297830: push   rax
    0x2297831: mov    QWORD PTR [rsp],rsi
    0x2297835: mov    rax,QWORD PTR [rdi+0x8]
    0x2297839: cmp    rax,QWORD PTR [rdi+0x10]
    0x229783d: jae    229784d
    0x229783f: mov    rcx,QWORD PTR [rsp]
    0x2297843: mov    QWORD PTR [rax],rcx
    0x2297846: add    QWORD PTR [rdi+0x8],0x8
    0x229784b: pop    rax
    0x229784c: ret
    0x229784d: mov    rsi,rsp
    0x2297850: call   1f486f0 <void std::__1::vector<GameCore::Definition::Improvement_ValidAdjacentResource const*, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentResource const*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_ValidAdjacentResource const*>(GameCore::Definition::Improvement_ValidAdjacentResource const*&&)@plt>
    0x2297855: pop    rax
    0x2297856: ret
    */
    xp2::unimplemented(0x2297830);
}

// XP2 pending 0x2297ac0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">> && rhs) {
    /* XP2 assembly
    0x2297ac0: push   rbx
    0x2297ac1: mov    rbx,rdi
    0x2297ac4: cmp    rbx,rsi
    0x2297ac7: je     2297ad1
    0x2297ac9: mov    rdi,rbx
    0x2297acc: call   1f8b000 <std::__1::vector<GameCore::Definition::Improvement_ValidAdjacentResource const*, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentResource const*> >::__move_assign(std::__1::vector<GameCore::Definition::Improvement_ValidAdjacentResource const*, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentResource const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2297ad1: mov    rax,rbx
    0x2297ad4: pop    rbx
    0x2297ad5: ret
    */
    xp2::unimplemented(0x2297ac0);
}

// XP2 pending 0x2a3e410
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">>::begin() const {
    /* XP2 assembly
    0x2a3e410: mov    rax,QWORD PTR [rdi]
    0x2a3e413: ret
    */
    xp2::unimplemented(0x2a3e410);
}

// XP2 pending 0x2a3e420
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentResource">>::end() const {
    /* XP2 assembly
    0x2a3e420: mov    rax,QWORD PTR [rdi+0x8]
    0x2a3e424: ret
    */
    xp2::unimplemented(0x2a3e420);
}

// XP2 pending 0x227d310
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d310: xorps  xmm0,xmm0
    0x227d313: movups XMMWORD PTR [rdi],xmm0
    0x227d316: mov    QWORD PTR [rdi+0x10],0x0
    0x227d31e: ret
    */
    xp2::unimplemented(0x227d310);
}

// XP2 pending 0x227d4d0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d4d0: jmp    1e2b5b0 <std::__1::__vector_base<GameCore::Definition::Improvement_ValidAdjacentTerrain const*, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentTerrain const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227d4d0);
}

// XP2 pending 0x2297bb0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">>::push_back(const GameCore::Definition::Improvement_ValidAdjacentTerrain * ref) {
    /* XP2 assembly
    0x2297bb0: push   rax
    0x2297bb1: mov    QWORD PTR [rsp],rsi
    0x2297bb5: mov    rax,QWORD PTR [rdi+0x8]
    0x2297bb9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2297bbd: jae    2297bcd
    0x2297bbf: mov    rcx,QWORD PTR [rsp]
    0x2297bc3: mov    QWORD PTR [rax],rcx
    0x2297bc6: add    QWORD PTR [rdi+0x8],0x8
    0x2297bcb: pop    rax
    0x2297bcc: ret
    0x2297bcd: mov    rsi,rsp
    0x2297bd0: call   1f435c0 <void std::__1::vector<GameCore::Definition::Improvement_ValidAdjacentTerrain const*, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentTerrain const*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_ValidAdjacentTerrain const*>(GameCore::Definition::Improvement_ValidAdjacentTerrain const*&&)@plt>
    0x2297bd5: pop    rax
    0x2297bd6: ret
    */
    xp2::unimplemented(0x2297bb0);
}

// XP2 pending 0x2297e40
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">> && rhs) {
    /* XP2 assembly
    0x2297e40: push   rbx
    0x2297e41: mov    rbx,rdi
    0x2297e44: cmp    rbx,rsi
    0x2297e47: je     2297e51
    0x2297e49: mov    rdi,rbx
    0x2297e4c: call   1e83fa0 <std::__1::vector<GameCore::Definition::Improvement_ValidAdjacentTerrain const*, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentTerrain const*> >::__move_assign(std::__1::vector<GameCore::Definition::Improvement_ValidAdjacentTerrain const*, std::__1::allocator<GameCore::Definition::Improvement_ValidAdjacentTerrain const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2297e51: mov    rax,rbx
    0x2297e54: pop    rbx
    0x2297e55: ret
    */
    xp2::unimplemented(0x2297e40);
}

// XP2 pending 0x2a3e440
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">>::begin() const {
    /* XP2 assembly
    0x2a3e440: mov    rax,QWORD PTR [rdi]
    0x2a3e443: ret
    */
    xp2::unimplemented(0x2a3e440);
}

// XP2 pending 0x2a3e450
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidAdjacentTerrain">>::end() const {
    /* XP2 assembly
    0x2a3e450: mov    rax,QWORD PTR [rdi+0x8]
    0x2a3e454: ret
    */
    xp2::unimplemented(0x2a3e450);
}

// XP2 pending 0x21d5eb0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">>::begin() const {
    /* XP2 assembly
    0x21d5eb0: mov    rax,QWORD PTR [rdi]
    0x21d5eb3: ret
    */
    xp2::unimplemented(0x21d5eb0);
}

// XP2 pending 0x21d5ec0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">>::end() const {
    /* XP2 assembly
    0x21d5ec0: mov    rax,QWORD PTR [rdi+0x8]
    0x21d5ec4: ret
    */
    xp2::unimplemented(0x21d5ec0);
}

// XP2 pending 0x227d320
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d320: xorps  xmm0,xmm0
    0x227d323: movups XMMWORD PTR [rdi],xmm0
    0x227d326: mov    QWORD PTR [rdi+0x10],0x0
    0x227d32e: ret
    */
    xp2::unimplemented(0x227d320);
}

// XP2 pending 0x227d4c0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d4c0: jmp    1fb3760 <std::__1::__vector_base<GameCore::Definition::Improvement_ValidBuildUnit const*, std::__1::allocator<GameCore::Definition::Improvement_ValidBuildUnit const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227d4c0);
}

// XP2 pending 0x2297f30
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">>::push_back(const GameCore::Definition::Improvement_ValidBuildUnit * ref) {
    /* XP2 assembly
    0x2297f30: push   rax
    0x2297f31: mov    QWORD PTR [rsp],rsi
    0x2297f35: mov    rax,QWORD PTR [rdi+0x8]
    0x2297f39: cmp    rax,QWORD PTR [rdi+0x10]
    0x2297f3d: jae    2297f4d
    0x2297f3f: mov    rcx,QWORD PTR [rsp]
    0x2297f43: mov    QWORD PTR [rax],rcx
    0x2297f46: add    QWORD PTR [rdi+0x8],0x8
    0x2297f4b: pop    rax
    0x2297f4c: ret
    0x2297f4d: mov    rsi,rsp
    0x2297f50: call   1ed4ed0 <void std::__1::vector<GameCore::Definition::Improvement_ValidBuildUnit const*, std::__1::allocator<GameCore::Definition::Improvement_ValidBuildUnit const*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_ValidBuildUnit const*>(GameCore::Definition::Improvement_ValidBuildUnit const*&&)@plt>
    0x2297f55: pop    rax
    0x2297f56: ret
    */
    xp2::unimplemented(0x2297f30);
}

// XP2 pending 0x22981c0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidBuildUnit">> && rhs) {
    /* XP2 assembly
    0x22981c0: push   rbx
    0x22981c1: mov    rbx,rdi
    0x22981c4: cmp    rbx,rsi
    0x22981c7: je     22981d1
    0x22981c9: mov    rdi,rbx
    0x22981cc: call   1e2a360 <std::__1::vector<GameCore::Definition::Improvement_ValidBuildUnit const*, std::__1::allocator<GameCore::Definition::Improvement_ValidBuildUnit const*> >::__move_assign(std::__1::vector<GameCore::Definition::Improvement_ValidBuildUnit const*, std::__1::allocator<GameCore::Definition::Improvement_ValidBuildUnit const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22981d1: mov    rax,rbx
    0x22981d4: pop    rbx
    0x22981d5: ret
    */
    xp2::unimplemented(0x22981c0);
}

// XP2 pending 0x2194c80
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">>::begin() const {
    /* XP2 assembly
    0x2194c80: mov    rax,QWORD PTR [rdi]
    0x2194c83: ret
    */
    xp2::unimplemented(0x2194c80);
}

// XP2 pending 0x2194c90
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">>::end() const {
    /* XP2 assembly
    0x2194c90: mov    rax,QWORD PTR [rdi+0x8]
    0x2194c94: ret
    */
    xp2::unimplemented(0x2194c90);
}

// XP2 pending 0x227d330
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d330: xorps  xmm0,xmm0
    0x227d333: movups XMMWORD PTR [rdi],xmm0
    0x227d336: mov    QWORD PTR [rdi+0x10],0x0
    0x227d33e: ret
    */
    xp2::unimplemented(0x227d330);
}

// XP2 pending 0x227d4b0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d4b0: jmp    1e51230 <std::__1::__vector_base<GameCore::Definition::Improvement_ValidResource const*, std::__1::allocator<GameCore::Definition::Improvement_ValidResource const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227d4b0);
}

// XP2 pending 0x22982e0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">>::push_back(const GameCore::Definition::Improvement_ValidResource * ref) {
    /* XP2 assembly
    0x22982e0: push   rax
    0x22982e1: mov    QWORD PTR [rsp],rsi
    0x22982e5: mov    rax,QWORD PTR [rdi+0x8]
    0x22982e9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22982ed: jae    22982fd
    0x22982ef: mov    rcx,QWORD PTR [rsp]
    0x22982f3: mov    QWORD PTR [rax],rcx
    0x22982f6: add    QWORD PTR [rdi+0x8],0x8
    0x22982fb: pop    rax
    0x22982fc: ret
    0x22982fd: mov    rsi,rsp
    0x2298300: call   1e8f9d0 <void std::__1::vector<GameCore::Definition::Improvement_ValidResource const*, std::__1::allocator<GameCore::Definition::Improvement_ValidResource const*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_ValidResource const*>(GameCore::Definition::Improvement_ValidResource const*&&)@plt>
    0x2298305: pop    rax
    0x2298306: ret
    */
    xp2::unimplemented(0x22982e0);
}

// XP2 pending 0x2298570
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidResource">> && rhs) {
    /* XP2 assembly
    0x2298570: push   rbx
    0x2298571: mov    rbx,rdi
    0x2298574: cmp    rbx,rsi
    0x2298577: je     2298581
    0x2298579: mov    rdi,rbx
    0x229857c: call   1e84640 <std::__1::vector<GameCore::Definition::Improvement_ValidResource const*, std::__1::allocator<GameCore::Definition::Improvement_ValidResource const*> >::__move_assign(std::__1::vector<GameCore::Definition::Improvement_ValidResource const*, std::__1::allocator<GameCore::Definition::Improvement_ValidResource const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2298581: mov    rax,rbx
    0x2298584: pop    rbx
    0x2298585: ret
    */
    xp2::unimplemented(0x2298570);
}

// XP2 pending 0x2194ce0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::begin() const {
    /* XP2 assembly
    0x2194ce0: mov    rax,QWORD PTR [rdi]
    0x2194ce3: ret
    */
    xp2::unimplemented(0x2194ce0);
}

// XP2 pending 0x2194cf0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::end() const {
    /* XP2 assembly
    0x2194cf0: mov    rax,QWORD PTR [rdi+0x8]
    0x2194cf4: ret
    */
    xp2::unimplemented(0x2194cf0);
}

// XP2 pending 0x2280cd0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280cd0: xorps  xmm0,xmm0
    0x2280cd3: movups XMMWORD PTR [rdi],xmm0
    0x2280cd6: mov    QWORD PTR [rdi+0x10],0x0
    0x2280cde: ret
    */
    xp2::unimplemented(0x2280cd0);
}

// XP2 pending 0x2280db0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280db0: jmp    1e98380 <std::__1::__vector_base<GameCore::Definition::Improvement_ValidTerrain const*, std::__1::allocator<GameCore::Definition::Improvement_ValidTerrain const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2280db0);
}

// XP2 pending 0x23228b0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::push_back(const GameCore::Definition::Improvement_ValidTerrain * ref) {
    /* XP2 assembly
    0x23228b0: push   rax
    0x23228b1: mov    QWORD PTR [rsp],rsi
    0x23228b5: mov    rax,QWORD PTR [rdi+0x8]
    0x23228b9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23228bd: jae    23228cd
    0x23228bf: mov    rcx,QWORD PTR [rsp]
    0x23228c3: mov    QWORD PTR [rax],rcx
    0x23228c6: add    QWORD PTR [rdi+0x8],0x8
    0x23228cb: pop    rax
    0x23228cc: ret
    0x23228cd: mov    rsi,rsp
    0x23228d0: call   1e6ded0 <void std::__1::vector<GameCore::Definition::Improvement_ValidTerrain const*, std::__1::allocator<GameCore::Definition::Improvement_ValidTerrain const*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_ValidTerrain const*>(GameCore::Definition::Improvement_ValidTerrain const*&&)@plt>
    0x23228d5: pop    rax
    0x23228d6: ret
    */
    xp2::unimplemented(0x23228b0);
}

// XP2 pending 0x2322b30
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_ValidTerrain">> && rhs) {
    /* XP2 assembly
    0x2322b30: push   rbx
    0x2322b31: mov    rbx,rdi
    0x2322b34: cmp    rbx,rsi
    0x2322b37: je     2322b41
    0x2322b39: mov    rdi,rbx
    0x2322b3c: call   1e1e920 <std::__1::vector<GameCore::Definition::Improvement_ValidTerrain const*, std::__1::allocator<GameCore::Definition::Improvement_ValidTerrain const*> >::__move_assign(std::__1::vector<GameCore::Definition::Improvement_ValidTerrain const*, std::__1::allocator<GameCore::Definition::Improvement_ValidTerrain const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2322b41: mov    rax,rbx
    0x2322b44: pop    rbx
    0x2322b45: ret
    */
    xp2::unimplemented(0x2322b30);
}

// XP2 pending 0x21d5d80
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">>::begin() const {
    /* XP2 assembly
    0x21d5d80: mov    rax,QWORD PTR [rdi]
    0x21d5d83: ret
    */
    xp2::unimplemented(0x21d5d80);
}

// XP2 pending 0x21d5d90
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">>::end() const {
    /* XP2 assembly
    0x21d5d90: mov    rax,QWORD PTR [rdi+0x8]
    0x21d5d94: ret
    */
    xp2::unimplemented(0x21d5d90);
}

// XP2 pending 0x227d340
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d340: xorps  xmm0,xmm0
    0x227d343: movups XMMWORD PTR [rdi],xmm0
    0x227d346: mov    QWORD PTR [rdi+0x10],0x0
    0x227d34e: ret
    */
    xp2::unimplemented(0x227d340);
}

// XP2 pending 0x227d4a0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227d4a0: jmp    1e4b0c0 <std::__1::__vector_base<GameCore::Definition::Improvement_YieldChange const*, std::__1::allocator<GameCore::Definition::Improvement_YieldChange const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227d4a0);
}

// XP2 pending 0x2298690
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">>::push_back(const GameCore::Definition::Improvement_YieldChange * ref) {
    /* XP2 assembly
    0x2298690: push   rax
    0x2298691: mov    QWORD PTR [rsp],rsi
    0x2298695: mov    rax,QWORD PTR [rdi+0x8]
    0x2298699: cmp    rax,QWORD PTR [rdi+0x10]
    0x229869d: jae    22986ad
    0x229869f: mov    rcx,QWORD PTR [rsp]
    0x22986a3: mov    QWORD PTR [rax],rcx
    0x22986a6: add    QWORD PTR [rdi+0x8],0x8
    0x22986ab: pop    rax
    0x22986ac: ret
    0x22986ad: mov    rsi,rsp
    0x22986b0: call   1f593d0 <void std::__1::vector<GameCore::Definition::Improvement_YieldChange const*, std::__1::allocator<GameCore::Definition::Improvement_YieldChange const*> >::__emplace_back_slow_path<GameCore::Definition::Improvement_YieldChange const*>(GameCore::Definition::Improvement_YieldChange const*&&)@plt>
    0x22986b5: pop    rax
    0x22986b6: ret
    */
    xp2::unimplemented(0x2298690);
}

// XP2 pending 0x2298920
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Improvement_YieldChange">> && rhs) {
    /* XP2 assembly
    0x2298920: push   rbx
    0x2298921: mov    rbx,rdi
    0x2298924: cmp    rbx,rsi
    0x2298927: je     2298931
    0x2298929: mov    rdi,rbx
    0x229892c: call   1fa3b70 <std::__1::vector<GameCore::Definition::Improvement_YieldChange const*, std::__1::allocator<GameCore::Definition::Improvement_YieldChange const*> >::__move_assign(std::__1::vector<GameCore::Definition::Improvement_YieldChange const*, std::__1::allocator<GameCore::Definition::Improvement_YieldChange const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2298931: mov    rax,rbx
    0x2298934: pop    rbx
    0x2298935: ret
    */
    xp2::unimplemented(0x2298920);
}

// XP2 pending 0x227f0e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Leader">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227f0e0: xorps  xmm0,xmm0
    0x227f0e3: movups XMMWORD PTR [rdi],xmm0
    0x227f0e6: mov    QWORD PTR [rdi+0x10],0x0
    0x227f0ee: ret
    */
    xp2::unimplemented(0x227f0e0);
}

// XP2 pending 0x227f140
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Leader">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227f140: jmp    1e2ad70 <std::__1::__vector_base<GameCore::Definition::Leader const*, std::__1::allocator<GameCore::Definition::Leader const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227f140);
}

// XP2 pending 0x229bf00
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Leader">>::push_back(const GameCore::Definition::Leader * ref) {
    /* XP2 assembly
    0x229bf00: push   rax
    0x229bf01: mov    QWORD PTR [rsp],rsi
    0x229bf05: mov    rax,QWORD PTR [rdi+0x8]
    0x229bf09: cmp    rax,QWORD PTR [rdi+0x10]
    0x229bf0d: jae    229bf1d
    0x229bf0f: mov    rcx,QWORD PTR [rsp]
    0x229bf13: mov    QWORD PTR [rax],rcx
    0x229bf16: add    QWORD PTR [rdi+0x8],0x8
    0x229bf1b: pop    rax
    0x229bf1c: ret
    0x229bf1d: mov    rsi,rsp
    0x229bf20: call   1f45250 <void std::__1::vector<GameCore::Definition::Leader const*, std::__1::allocator<GameCore::Definition::Leader const*> >::__emplace_back_slow_path<GameCore::Definition::Leader const*>(GameCore::Definition::Leader const*&&)@plt>
    0x229bf25: pop    rax
    0x229bf26: ret
    */
    xp2::unimplemented(0x229bf00);
}

// XP2 pending 0x229c180
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Leader">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Leader">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Leader">> && rhs) {
    /* XP2 assembly
    0x229c180: push   rbx
    0x229c181: mov    rbx,rdi
    0x229c184: cmp    rbx,rsi
    0x229c187: je     229c191
    0x229c189: mov    rdi,rbx
    0x229c18c: call   1f960e0 <std::__1::vector<GameCore::Definition::Leader const*, std::__1::allocator<GameCore::Definition::Leader const*> >::__move_assign(std::__1::vector<GameCore::Definition::Leader const*, std::__1::allocator<GameCore::Definition::Leader const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x229c191: mov    rax,rbx
    0x229c194: pop    rbx
    0x229c195: ret
    */
    xp2::unimplemented(0x229c180);
}

// XP2 pending 0x227b790
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b790: xorps  xmm0,xmm0
    0x227b793: movups XMMWORD PTR [rdi],xmm0
    0x227b796: mov    QWORD PTR [rdi+0x10],0x0
    0x227b79e: ret
    */
    xp2::unimplemented(0x227b790);
}

// XP2 pending 0x227b930
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b930: jmp    1f54d40 <std::__1::__vector_base<GameCore::Definition::MajorStartingUnit const*, std::__1::allocator<GameCore::Definition::MajorStartingUnit const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227b930);
}

// XP2 pending 0x2291350
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">>::push_back(const GameCore::Definition::MajorStartingUnit * ref) {
    /* XP2 assembly
    0x2291350: push   rax
    0x2291351: mov    QWORD PTR [rsp],rsi
    0x2291355: mov    rax,QWORD PTR [rdi+0x8]
    0x2291359: cmp    rax,QWORD PTR [rdi+0x10]
    0x229135d: jae    229136d
    0x229135f: mov    rcx,QWORD PTR [rsp]
    0x2291363: mov    QWORD PTR [rax],rcx
    0x2291366: add    QWORD PTR [rdi+0x8],0x8
    0x229136b: pop    rax
    0x229136c: ret
    0x229136d: mov    rsi,rsp
    0x2291370: call   1eda130 <void std::__1::vector<GameCore::Definition::MajorStartingUnit const*, std::__1::allocator<GameCore::Definition::MajorStartingUnit const*> >::__emplace_back_slow_path<GameCore::Definition::MajorStartingUnit const*>(GameCore::Definition::MajorStartingUnit const*&&)@plt>
    0x2291375: pop    rax
    0x2291376: ret
    */
    xp2::unimplemented(0x2291350);
}

// XP2 pending 0x22915e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">> && rhs) {
    /* XP2 assembly
    0x22915e0: push   rbx
    0x22915e1: mov    rbx,rdi
    0x22915e4: cmp    rbx,rsi
    0x22915e7: je     22915f1
    0x22915e9: mov    rdi,rbx
    0x22915ec: call   1ec26e0 <std::__1::vector<GameCore::Definition::MajorStartingUnit const*, std::__1::allocator<GameCore::Definition::MajorStartingUnit const*> >::__move_assign(std::__1::vector<GameCore::Definition::MajorStartingUnit const*, std::__1::allocator<GameCore::Definition::MajorStartingUnit const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22915f1: mov    rax,rbx
    0x22915f4: pop    rbx
    0x22915f5: ret
    */
    xp2::unimplemented(0x22915e0);
}

// XP2 pending 0x2b2c2f0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">>::begin() const {
    /* XP2 assembly
    0x2b2c2f0: mov    rax,QWORD PTR [rdi]
    0x2b2c2f3: ret
    */
    xp2::unimplemented(0x2b2c2f0);
}

// XP2 pending 0x2b2c300
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MajorStartingUnit">>::end() const {
    /* XP2 assembly
    0x2b2c300: mov    rax,QWORD PTR [rdi+0x8]
    0x2b2c304: ret
    */
    xp2::unimplemented(0x2b2c300);
}

// XP2 pending 0x227dd90
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227dd90: xorps  xmm0,xmm0
    0x227dd93: movups XMMWORD PTR [rdi],xmm0
    0x227dd96: mov    QWORD PTR [rdi+0x10],0x0
    0x227dd9e: ret
    */
    xp2::unimplemented(0x227dd90);
}

// XP2 pending 0x227de00
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227de00: jmp    1f9e0d0 <std::__1::__vector_base<GameCore::Definition::Map_GreatPersonClass const*, std::__1::allocator<GameCore::Definition::Map_GreatPersonClass const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227de00);
}

// XP2 pending 0x2299910
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">>::push_back(const GameCore::Definition::Map_GreatPersonClass * ref) {
    /* XP2 assembly
    0x2299910: push   rax
    0x2299911: mov    QWORD PTR [rsp],rsi
    0x2299915: mov    rax,QWORD PTR [rdi+0x8]
    0x2299919: cmp    rax,QWORD PTR [rdi+0x10]
    0x229991d: jae    229992d
    0x229991f: mov    rcx,QWORD PTR [rsp]
    0x2299923: mov    QWORD PTR [rax],rcx
    0x2299926: add    QWORD PTR [rdi+0x8],0x8
    0x229992b: pop    rax
    0x229992c: ret
    0x229992d: mov    rsi,rsp
    0x2299930: call   1e85530 <void std::__1::vector<GameCore::Definition::Map_GreatPersonClass const*, std::__1::allocator<GameCore::Definition::Map_GreatPersonClass const*> >::__emplace_back_slow_path<GameCore::Definition::Map_GreatPersonClass const*>(GameCore::Definition::Map_GreatPersonClass const*&&)@plt>
    0x2299935: pop    rax
    0x2299936: ret
    */
    xp2::unimplemented(0x2299910);
}

// XP2 pending 0x2299ba0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">> && rhs) {
    /* XP2 assembly
    0x2299ba0: push   rbx
    0x2299ba1: mov    rbx,rdi
    0x2299ba4: cmp    rbx,rsi
    0x2299ba7: je     2299bb1
    0x2299ba9: mov    rdi,rbx
    0x2299bac: call   1ef62e0 <std::__1::vector<GameCore::Definition::Map_GreatPersonClass const*, std::__1::allocator<GameCore::Definition::Map_GreatPersonClass const*> >::__move_assign(std::__1::vector<GameCore::Definition::Map_GreatPersonClass const*, std::__1::allocator<GameCore::Definition::Map_GreatPersonClass const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2299bb1: mov    rax,rbx
    0x2299bb4: pop    rbx
    0x2299bb5: ret
    */
    xp2::unimplemented(0x2299ba0);
}

// XP2 pending 0x29d4130
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">>::begin() const {
    /* XP2 assembly
    0x29d4130: mov    rax,QWORD PTR [rdi]
    0x29d4133: ret
    */
    xp2::unimplemented(0x29d4130);
}

// XP2 pending 0x29d4140
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Map_GreatPersonClass">>::end() const {
    /* XP2 assembly
    0x29d4140: mov    rax,QWORD PTR [rdi+0x8]
    0x29d4144: ret
    */
    xp2::unimplemented(0x29d4140);
}

// XP2 pending 0x1fe5300
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">>::begin() const {
    /* XP2 assembly
    0x1fe5300: mov    rax,QWORD PTR [rdi]
    0x1fe5303: ret
    */
    xp2::unimplemented(0x1fe5300);
}

// XP2 pending 0x1fe5310
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">>::end() const {
    /* XP2 assembly
    0x1fe5310: mov    rax,QWORD PTR [rdi+0x8]
    0x1fe5314: ret
    */
    xp2::unimplemented(0x1fe5310);
}

// XP2 pending 0x2278ee0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278ee0: xorps  xmm0,xmm0
    0x2278ee3: movups XMMWORD PTR [rdi],xmm0
    0x2278ee6: mov    QWORD PTR [rdi+0x10],0x0
    0x2278eee: ret
    */
    xp2::unimplemented(0x2278ee0);
}

// XP2 pending 0x22791c0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22791c0: jmp    1f907b0 <std::__1::__vector_base<GameCore::Definition::MutuallyExclusiveBuilding const*, std::__1::allocator<GameCore::Definition::MutuallyExclusiveBuilding const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22791c0);
}

// XP2 pending 0x2285490
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">>::push_back(const GameCore::Definition::MutuallyExclusiveBuilding * ref) {
    /* XP2 assembly
    0x2285490: push   rax
    0x2285491: mov    QWORD PTR [rsp],rsi
    0x2285495: mov    rax,QWORD PTR [rdi+0x8]
    0x2285499: cmp    rax,QWORD PTR [rdi+0x10]
    0x228549d: jae    22854ad
    0x228549f: mov    rcx,QWORD PTR [rsp]
    0x22854a3: mov    QWORD PTR [rax],rcx
    0x22854a6: add    QWORD PTR [rdi+0x8],0x8
    0x22854ab: pop    rax
    0x22854ac: ret
    0x22854ad: mov    rsi,rsp
    0x22854b0: call   1ea2240 <void std::__1::vector<GameCore::Definition::MutuallyExclusiveBuilding const*, std::__1::allocator<GameCore::Definition::MutuallyExclusiveBuilding const*> >::__emplace_back_slow_path<GameCore::Definition::MutuallyExclusiveBuilding const*>(GameCore::Definition::MutuallyExclusiveBuilding const*&&)@plt>
    0x22854b5: pop    rax
    0x22854b6: ret
    */
    xp2::unimplemented(0x2285490);
}

// XP2 pending 0x2285720
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveBuilding">> && rhs) {
    /* XP2 assembly
    0x2285720: push   rbx
    0x2285721: mov    rbx,rdi
    0x2285724: cmp    rbx,rsi
    0x2285727: je     2285731
    0x2285729: mov    rdi,rbx
    0x228572c: call   1f00b40 <std::__1::vector<GameCore::Definition::MutuallyExclusiveBuilding const*, std::__1::allocator<GameCore::Definition::MutuallyExclusiveBuilding const*> >::__move_assign(std::__1::vector<GameCore::Definition::MutuallyExclusiveBuilding const*, std::__1::allocator<GameCore::Definition::MutuallyExclusiveBuilding const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2285731: mov    rax,rbx
    0x2285734: pop    rbx
    0x2285735: ret
    */
    xp2::unimplemented(0x2285720);
}

// XP2 pending 0x227ace0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227ace0: xorps  xmm0,xmm0
    0x227ace3: movups XMMWORD PTR [rdi],xmm0
    0x227ace6: mov    QWORD PTR [rdi+0x10],0x0
    0x227acee: ret
    */
    xp2::unimplemented(0x227ace0);
}

// XP2 pending 0x227aec0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227aec0: jmp    1f6ee20 <std::__1::__vector_base<GameCore::Definition::MutuallyExclusiveDistrict const*, std::__1::allocator<GameCore::Definition::MutuallyExclusiveDistrict const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227aec0);
}

// XP2 pending 0x228eb00
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">>::push_back(const GameCore::Definition::MutuallyExclusiveDistrict * ref) {
    /* XP2 assembly
    0x228eb00: push   rax
    0x228eb01: mov    QWORD PTR [rsp],rsi
    0x228eb05: mov    rax,QWORD PTR [rdi+0x8]
    0x228eb09: cmp    rax,QWORD PTR [rdi+0x10]
    0x228eb0d: jae    228eb1d
    0x228eb0f: mov    rcx,QWORD PTR [rsp]
    0x228eb13: mov    QWORD PTR [rax],rcx
    0x228eb16: add    QWORD PTR [rdi+0x8],0x8
    0x228eb1b: pop    rax
    0x228eb1c: ret
    0x228eb1d: mov    rsi,rsp
    0x228eb20: call   1f16650 <void std::__1::vector<GameCore::Definition::MutuallyExclusiveDistrict const*, std::__1::allocator<GameCore::Definition::MutuallyExclusiveDistrict const*> >::__emplace_back_slow_path<GameCore::Definition::MutuallyExclusiveDistrict const*>(GameCore::Definition::MutuallyExclusiveDistrict const*&&)@plt>
    0x228eb25: pop    rax
    0x228eb26: ret
    */
    xp2::unimplemented(0x228eb00);
}

// XP2 pending 0x228ed90
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">> && rhs) {
    /* XP2 assembly
    0x228ed90: push   rbx
    0x228ed91: mov    rbx,rdi
    0x228ed94: cmp    rbx,rsi
    0x228ed97: je     228eda1
    0x228ed99: mov    rdi,rbx
    0x228ed9c: call   1f74550 <std::__1::vector<GameCore::Definition::MutuallyExclusiveDistrict const*, std::__1::allocator<GameCore::Definition::MutuallyExclusiveDistrict const*> >::__move_assign(std::__1::vector<GameCore::Definition::MutuallyExclusiveDistrict const*, std::__1::allocator<GameCore::Definition::MutuallyExclusiveDistrict const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228eda1: mov    rax,rbx
    0x228eda4: pop    rbx
    0x228eda5: ret
    */
    xp2::unimplemented(0x228ed90);
}

// XP2 pending 0x285fcb0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">>::begin() const {
    /* XP2 assembly
    0x285fcb0: mov    rax,QWORD PTR [rdi]
    0x285fcb3: ret
    */
    xp2::unimplemented(0x285fcb0);
}

// XP2 pending 0x285fcc0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::MutuallyExclusiveDistrict">>::end() const {
    /* XP2 assembly
    0x285fcc0: mov    rax,QWORD PTR [rdi+0x8]
    0x285fcc4: ret
    */
    xp2::unimplemented(0x285fcc0);
}

// XP2 pending 0x20364a0
uint32_t DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Policy">>::GetCount() const {
    /* XP2 assembly
    0x20364a0: mov    rax,QWORD PTR [rdi+0x8]
    0x20364a4: sub    rax,QWORD PTR [rdi]
    0x20364a7: shr    rax,0x3
    0x20364ab: ret
    */
    xp2::unimplemented(0x20364a0);
}

// XP2 pending 0x20364b0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Policy">>::begin() const {
    /* XP2 assembly
    0x20364b0: mov    rax,QWORD PTR [rdi]
    0x20364b3: ret
    */
    xp2::unimplemented(0x20364b0);
}

// XP2 pending 0x20364c0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Policy">>::end() const {
    /* XP2 assembly
    0x20364c0: mov    rax,QWORD PTR [rdi+0x8]
    0x20364c4: ret
    */
    xp2::unimplemented(0x20364c0);
}

// XP2 pending 0x2279b00
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Policy">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279b00: jmp    1f86e20 <std::__1::__vector_base<GameCore::Definition::Policy const*, std::__1::allocator<GameCore::Definition::Policy const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279b00);
}

// XP2 pending 0x2288bb0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Policy">>::push_back(const GameCore::Definition::Policy * ref) {
    /* XP2 assembly
    0x2288bb0: push   rax
    0x2288bb1: mov    QWORD PTR [rsp],rsi
    0x2288bb5: mov    rax,QWORD PTR [rdi+0x8]
    0x2288bb9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2288bbd: jae    2288bcd
    0x2288bbf: mov    rcx,QWORD PTR [rsp]
    0x2288bc3: mov    QWORD PTR [rax],rcx
    0x2288bc6: add    QWORD PTR [rdi+0x8],0x8
    0x2288bcb: pop    rax
    0x2288bcc: ret
    0x2288bcd: mov    rsi,rsp
    0x2288bd0: call   1f41920 <void std::__1::vector<GameCore::Definition::Policy const*, std::__1::allocator<GameCore::Definition::Policy const*> >::__emplace_back_slow_path<GameCore::Definition::Policy const*>(GameCore::Definition::Policy const*&&)@plt>
    0x2288bd5: pop    rax
    0x2288bd6: ret
    */
    xp2::unimplemented(0x2288bb0);
}

// XP2 pending 0x2288e30
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Policy">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Policy">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Policy">> && rhs) {
    /* XP2 assembly
    0x2288e30: push   rbx
    0x2288e31: mov    rbx,rdi
    0x2288e34: cmp    rbx,rsi
    0x2288e37: je     2288e41
    0x2288e39: mov    rdi,rbx
    0x2288e3c: call   1e26a10 <std::__1::vector<GameCore::Definition::Policy const*, std::__1::allocator<GameCore::Definition::Policy const*> >::__move_assign(std::__1::vector<GameCore::Definition::Policy const*, std::__1::allocator<GameCore::Definition::Policy const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2288e41: mov    rax,rbx
    0x2288e44: pop    rbx
    0x2288e45: ret
    */
    xp2::unimplemented(0x2288e30);
}

// XP2 pending 0x227e880
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::PolicyModifier">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227e880: xorps  xmm0,xmm0
    0x227e883: movups XMMWORD PTR [rdi],xmm0
    0x227e886: mov    QWORD PTR [rdi+0x10],0x0
    0x227e88e: ret
    */
    xp2::unimplemented(0x227e880);
}

// XP2 pending 0x227e910
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::PolicyModifier">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227e910: jmp    1e0d320 <std::__1::__vector_base<GameCore::Definition::PolicyModifier const*, std::__1::allocator<GameCore::Definition::PolicyModifier const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227e910);
}

// XP2 pending 0x229a7a0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::PolicyModifier">>::push_back(const GameCore::Definition::PolicyModifier * ref) {
    /* XP2 assembly
    0x229a7a0: push   rax
    0x229a7a1: mov    QWORD PTR [rsp],rsi
    0x229a7a5: mov    rax,QWORD PTR [rdi+0x8]
    0x229a7a9: cmp    rax,QWORD PTR [rdi+0x10]
    0x229a7ad: jae    229a7bd
    0x229a7af: mov    rcx,QWORD PTR [rsp]
    0x229a7b3: mov    QWORD PTR [rax],rcx
    0x229a7b6: add    QWORD PTR [rdi+0x8],0x8
    0x229a7bb: pop    rax
    0x229a7bc: ret
    0x229a7bd: mov    rsi,rsp
    0x229a7c0: call   1ebb340 <void std::__1::vector<GameCore::Definition::PolicyModifier const*, std::__1::allocator<GameCore::Definition::PolicyModifier const*> >::__emplace_back_slow_path<GameCore::Definition::PolicyModifier const*>(GameCore::Definition::PolicyModifier const*&&)@plt>
    0x229a7c5: pop    rax
    0x229a7c6: ret
    */
    xp2::unimplemented(0x229a7a0);
}

// XP2 pending 0x229aa30
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::PolicyModifier">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::PolicyModifier">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::PolicyModifier">> && rhs) {
    /* XP2 assembly
    0x229aa30: push   rbx
    0x229aa31: mov    rbx,rdi
    0x229aa34: cmp    rbx,rsi
    0x229aa37: je     229aa41
    0x229aa39: mov    rdi,rbx
    0x229aa3c: call   1eef1e0 <std::__1::vector<GameCore::Definition::PolicyModifier const*, std::__1::allocator<GameCore::Definition::PolicyModifier const*> >::__move_assign(std::__1::vector<GameCore::Definition::PolicyModifier const*, std::__1::allocator<GameCore::Definition::PolicyModifier const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x229aa41: mov    rax,rbx
    0x229aa44: pop    rbx
    0x229aa45: ret
    */
    xp2::unimplemented(0x229aa30);
}

// XP2 pending 0x21d5a60
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project">>::begin() const {
    /* XP2 assembly
    0x21d5a60: mov    rax,QWORD PTR [rdi]
    0x21d5a63: ret
    */
    xp2::unimplemented(0x21d5a60);
}

// XP2 pending 0x21d5a70
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project">>::end() const {
    /* XP2 assembly
    0x21d5a70: mov    rax,QWORD PTR [rdi+0x8]
    0x21d5a74: ret
    */
    xp2::unimplemented(0x21d5a70);
}

// XP2 pending 0x21d68b0
uint32_t DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project">>::GetCount() const {
    /* XP2 assembly
    0x21d68b0: mov    rax,QWORD PTR [rdi+0x8]
    0x21d68b4: sub    rax,QWORD PTR [rdi]
    0x21d68b7: shr    rax,0x3
    0x21d68bb: ret
    */
    xp2::unimplemented(0x21d68b0);
}

// XP2 pending 0x227aeb0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227aeb0: jmp    1f09760 <std::__1::__vector_base<GameCore::Definition::Project const*, std::__1::allocator<GameCore::Definition::Project const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227aeb0);
}

// XP2 pending 0x228ee90
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project">>::push_back(const GameCore::Definition::Project * ref) {
    /* XP2 assembly
    0x228ee90: push   rax
    0x228ee91: mov    QWORD PTR [rsp],rsi
    0x228ee95: mov    rax,QWORD PTR [rdi+0x8]
    0x228ee99: cmp    rax,QWORD PTR [rdi+0x10]
    0x228ee9d: jae    228eead
    0x228ee9f: mov    rcx,QWORD PTR [rsp]
    0x228eea3: mov    QWORD PTR [rax],rcx
    0x228eea6: add    QWORD PTR [rdi+0x8],0x8
    0x228eeab: pop    rax
    0x228eeac: ret
    0x228eead: mov    rsi,rsp
    0x228eeb0: call   1e52da0 <void std::__1::vector<GameCore::Definition::Project const*, std::__1::allocator<GameCore::Definition::Project const*> >::__emplace_back_slow_path<GameCore::Definition::Project const*>(GameCore::Definition::Project const*&&)@plt>
    0x228eeb5: pop    rax
    0x228eeb6: ret
    */
    xp2::unimplemented(0x228ee90);
}

// XP2 pending 0x228f110
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project">> && rhs) {
    /* XP2 assembly
    0x228f110: push   rbx
    0x228f111: mov    rbx,rdi
    0x228f114: cmp    rbx,rsi
    0x228f117: je     228f121
    0x228f119: mov    rdi,rbx
    0x228f11c: call   1e43980 <std::__1::vector<GameCore::Definition::Project const*, std::__1::allocator<GameCore::Definition::Project const*> >::__move_assign(std::__1::vector<GameCore::Definition::Project const*, std::__1::allocator<GameCore::Definition::Project const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228f121: mov    rax,rbx
    0x228f124: pop    rbx
    0x228f125: ret
    */
    xp2::unimplemented(0x228f110);
}

// XP2 pending 0x1fe2900
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">>::begin() const {
    /* XP2 assembly
    0x1fe2900: mov    rax,QWORD PTR [rdi]
    0x1fe2903: ret
    */
    xp2::unimplemented(0x1fe2900);
}

// XP2 pending 0x1fe2910
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">>::end() const {
    /* XP2 assembly
    0x1fe2910: mov    rax,QWORD PTR [rdi+0x8]
    0x1fe2914: ret
    */
    xp2::unimplemented(0x1fe2910);
}

// XP2 pending 0x227ea90
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227ea90: xorps  xmm0,xmm0
    0x227ea93: movups XMMWORD PTR [rdi],xmm0
    0x227ea96: mov    QWORD PTR [rdi+0x10],0x0
    0x227ea9e: ret
    */
    xp2::unimplemented(0x227ea90);
}

// XP2 pending 0x227ebd0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227ebd0: jmp    1f4f110 <std::__1::__vector_base<GameCore::Definition::ProjectPrereq const*, std::__1::allocator<GameCore::Definition::ProjectPrereq const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227ebd0);
}

// XP2 pending 0x229ac60
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">>::push_back(const GameCore::Definition::ProjectPrereq * ref) {
    /* XP2 assembly
    0x229ac60: push   rax
    0x229ac61: mov    QWORD PTR [rsp],rsi
    0x229ac65: mov    rax,QWORD PTR [rdi+0x8]
    0x229ac69: cmp    rax,QWORD PTR [rdi+0x10]
    0x229ac6d: jae    229ac7d
    0x229ac6f: mov    rcx,QWORD PTR [rsp]
    0x229ac73: mov    QWORD PTR [rax],rcx
    0x229ac76: add    QWORD PTR [rdi+0x8],0x8
    0x229ac7b: pop    rax
    0x229ac7c: ret
    0x229ac7d: mov    rsi,rsp
    0x229ac80: call   1e25610 <void std::__1::vector<GameCore::Definition::ProjectPrereq const*, std::__1::allocator<GameCore::Definition::ProjectPrereq const*> >::__emplace_back_slow_path<GameCore::Definition::ProjectPrereq const*>(GameCore::Definition::ProjectPrereq const*&&)@plt>
    0x229ac85: pop    rax
    0x229ac86: ret
    */
    xp2::unimplemented(0x229ac60);
}

// XP2 pending 0x229aef0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ProjectPrereq">> && rhs) {
    /* XP2 assembly
    0x229aef0: push   rbx
    0x229aef1: mov    rbx,rdi
    0x229aef4: cmp    rbx,rsi
    0x229aef7: je     229af01
    0x229aef9: mov    rdi,rbx
    0x229aefc: call   1ec4970 <std::__1::vector<GameCore::Definition::ProjectPrereq const*, std::__1::allocator<GameCore::Definition::ProjectPrereq const*> >::__move_assign(std::__1::vector<GameCore::Definition::ProjectPrereq const*, std::__1::allocator<GameCore::Definition::ProjectPrereq const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x229af01: mov    rax,rbx
    0x229af04: pop    rbx
    0x229af05: ret
    */
    xp2::unimplemented(0x229aef0);
}

// XP2 pending 0x21d61e0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::begin() const {
    /* XP2 assembly
    0x21d61e0: mov    rax,QWORD PTR [rdi]
    0x21d61e3: ret
    */
    xp2::unimplemented(0x21d61e0);
}

// XP2 pending 0x21d61f0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::end() const {
    /* XP2 assembly
    0x21d61f0: mov    rax,QWORD PTR [rdi+0x8]
    0x21d61f4: ret
    */
    xp2::unimplemented(0x21d61f0);
}

// XP2 pending 0x227ee50
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227ee50: xorps  xmm0,xmm0
    0x227ee53: movups XMMWORD PTR [rdi],xmm0
    0x227ee56: mov    QWORD PTR [rdi+0x10],0x0
    0x227ee5e: ret
    */
    xp2::unimplemented(0x227ee50);
}

// XP2 pending 0x227eed0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227eed0: jmp    1ed74c0 <std::__1::__vector_base<GameCore::Definition::Project_BuildingCost const*, std::__1::allocator<GameCore::Definition::Project_BuildingCost const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227eed0);
}

// XP2 pending 0x229ba80
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::push_back(const GameCore::Definition::Project_BuildingCost * ref) {
    /* XP2 assembly
    0x229ba80: push   rax
    0x229ba81: mov    QWORD PTR [rsp],rsi
    0x229ba85: mov    rax,QWORD PTR [rdi+0x8]
    0x229ba89: cmp    rax,QWORD PTR [rdi+0x10]
    0x229ba8d: jae    229ba9d
    0x229ba8f: mov    rcx,QWORD PTR [rsp]
    0x229ba93: mov    QWORD PTR [rax],rcx
    0x229ba96: add    QWORD PTR [rdi+0x8],0x8
    0x229ba9b: pop    rax
    0x229ba9c: ret
    0x229ba9d: mov    rsi,rsp
    0x229baa0: call   1f41ed0 <void std::__1::vector<GameCore::Definition::Project_BuildingCost const*, std::__1::allocator<GameCore::Definition::Project_BuildingCost const*> >::__emplace_back_slow_path<GameCore::Definition::Project_BuildingCost const*>(GameCore::Definition::Project_BuildingCost const*&&)@plt>
    0x229baa5: pop    rax
    0x229baa6: ret
    */
    xp2::unimplemented(0x229ba80);
}

// XP2 pending 0x229bd00
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_BuildingCost">> && rhs) {
    /* XP2 assembly
    0x229bd00: push   rbx
    0x229bd01: mov    rbx,rdi
    0x229bd04: cmp    rbx,rsi
    0x229bd07: je     229bd11
    0x229bd09: mov    rdi,rbx
    0x229bd0c: call   1f91240 <std::__1::vector<GameCore::Definition::Project_BuildingCost const*, std::__1::allocator<GameCore::Definition::Project_BuildingCost const*> >::__move_assign(std::__1::vector<GameCore::Definition::Project_BuildingCost const*, std::__1::allocator<GameCore::Definition::Project_BuildingCost const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x229bd11: mov    rax,rbx
    0x229bd14: pop    rbx
    0x229bd15: ret
    */
    xp2::unimplemented(0x229bd00);
}

// XP2 pending 0x21d6090
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">>::begin() const {
    /* XP2 assembly
    0x21d6090: mov    rax,QWORD PTR [rdi]
    0x21d6093: ret
    */
    xp2::unimplemented(0x21d6090);
}

// XP2 pending 0x21d60a0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">>::end() const {
    /* XP2 assembly
    0x21d60a0: mov    rax,QWORD PTR [rdi+0x8]
    0x21d60a4: ret
    */
    xp2::unimplemented(0x21d60a0);
}

// XP2 pending 0x227eaa0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227eaa0: xorps  xmm0,xmm0
    0x227eaa3: movups XMMWORD PTR [rdi],xmm0
    0x227eaa6: mov    QWORD PTR [rdi+0x10],0x0
    0x227eaae: ret
    */
    xp2::unimplemented(0x227eaa0);
}

// XP2 pending 0x227ebe0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227ebe0: jmp    1f7d4f0 <std::__1::__vector_base<GameCore::Definition::Project_GreatPersonPoint const*, std::__1::allocator<GameCore::Definition::Project_GreatPersonPoint const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227ebe0);
}

// XP2 pending 0x229afe0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">>::push_back(const GameCore::Definition::Project_GreatPersonPoint * ref) {
    /* XP2 assembly
    0x229afe0: push   rax
    0x229afe1: mov    QWORD PTR [rsp],rsi
    0x229afe5: mov    rax,QWORD PTR [rdi+0x8]
    0x229afe9: cmp    rax,QWORD PTR [rdi+0x10]
    0x229afed: jae    229affd
    0x229afef: mov    rcx,QWORD PTR [rsp]
    0x229aff3: mov    QWORD PTR [rax],rcx
    0x229aff6: add    QWORD PTR [rdi+0x8],0x8
    0x229affb: pop    rax
    0x229affc: ret
    0x229affd: mov    rsi,rsp
    0x229b000: call   1f2b9b0 <void std::__1::vector<GameCore::Definition::Project_GreatPersonPoint const*, std::__1::allocator<GameCore::Definition::Project_GreatPersonPoint const*> >::__emplace_back_slow_path<GameCore::Definition::Project_GreatPersonPoint const*>(GameCore::Definition::Project_GreatPersonPoint const*&&)@plt>
    0x229b005: pop    rax
    0x229b006: ret
    */
    xp2::unimplemented(0x229afe0);
}

// XP2 pending 0x229b270
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_GreatPersonPoint">> && rhs) {
    /* XP2 assembly
    0x229b270: push   rbx
    0x229b271: mov    rbx,rdi
    0x229b274: cmp    rbx,rsi
    0x229b277: je     229b281
    0x229b279: mov    rdi,rbx
    0x229b27c: call   1eb79e0 <std::__1::vector<GameCore::Definition::Project_GreatPersonPoint const*, std::__1::allocator<GameCore::Definition::Project_GreatPersonPoint const*> >::__move_assign(std::__1::vector<GameCore::Definition::Project_GreatPersonPoint const*, std::__1::allocator<GameCore::Definition::Project_GreatPersonPoint const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x229b281: mov    rax,rbx
    0x229b284: pop    rbx
    0x229b285: ret
    */
    xp2::unimplemented(0x229b270);
}

// XP2 pending 0x227eab0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227eab0: xorps  xmm0,xmm0
    0x227eab3: movups XMMWORD PTR [rdi],xmm0
    0x227eab6: mov    QWORD PTR [rdi+0x10],0x0
    0x227eabe: ret
    */
    xp2::unimplemented(0x227eab0);
}

// XP2 pending 0x227ebc0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227ebc0: jmp    1ec03d0 <std::__1::__vector_base<GameCore::Definition::Project_YieldConversion const*, std::__1::allocator<GameCore::Definition::Project_YieldConversion const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227ebc0);
}

// XP2 pending 0x229b4b0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">>::push_back(const GameCore::Definition::Project_YieldConversion * ref) {
    /* XP2 assembly
    0x229b4b0: push   rax
    0x229b4b1: mov    QWORD PTR [rsp],rsi
    0x229b4b5: mov    rax,QWORD PTR [rdi+0x8]
    0x229b4b9: cmp    rax,QWORD PTR [rdi+0x10]
    0x229b4bd: jae    229b4cd
    0x229b4bf: mov    rcx,QWORD PTR [rsp]
    0x229b4c3: mov    QWORD PTR [rax],rcx
    0x229b4c6: add    QWORD PTR [rdi+0x8],0x8
    0x229b4cb: pop    rax
    0x229b4cc: ret
    0x229b4cd: mov    rsi,rsp
    0x229b4d0: call   1e4fd50 <void std::__1::vector<GameCore::Definition::Project_YieldConversion const*, std::__1::allocator<GameCore::Definition::Project_YieldConversion const*> >::__emplace_back_slow_path<GameCore::Definition::Project_YieldConversion const*>(GameCore::Definition::Project_YieldConversion const*&&)@plt>
    0x229b4d5: pop    rax
    0x229b4d6: ret
    */
    xp2::unimplemented(0x229b4b0);
}

// XP2 pending 0x229b740
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">> && rhs) {
    /* XP2 assembly
    0x229b740: push   rbx
    0x229b741: mov    rbx,rdi
    0x229b744: cmp    rbx,rsi
    0x229b747: je     229b751
    0x229b749: mov    rdi,rbx
    0x229b74c: call   1f537b0 <std::__1::vector<GameCore::Definition::Project_YieldConversion const*, std::__1::allocator<GameCore::Definition::Project_YieldConversion const*> >::__move_assign(std::__1::vector<GameCore::Definition::Project_YieldConversion const*, std::__1::allocator<GameCore::Definition::Project_YieldConversion const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x229b751: mov    rax,rbx
    0x229b754: pop    rbx
    0x229b755: ret
    */
    xp2::unimplemented(0x229b740);
}

// XP2 pending 0x285f760
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">>::begin() const {
    /* XP2 assembly
    0x285f760: mov    rax,QWORD PTR [rdi]
    0x285f763: ret
    */
    xp2::unimplemented(0x285f760);
}

// XP2 pending 0x285f770
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Project_YieldConversion">>::end() const {
    /* XP2 assembly
    0x285f770: mov    rax,QWORD PTR [rdi+0x8]
    0x285f774: ret
    */
    xp2::unimplemented(0x285f770);
}

// XP2 pending 0x2278160
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomAgenda">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278160: xorps  xmm0,xmm0
    0x2278163: movups XMMWORD PTR [rdi],xmm0
    0x2278166: mov    QWORD PTR [rdi+0x10],0x0
    0x227816e: ret
    */
    xp2::unimplemented(0x2278160);
}

// XP2 pending 0x2278230
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomAgenda">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278230: jmp    1e29fc0 <std::__1::__vector_base<GameCore::Definition::RandomAgenda const*, std::__1::allocator<GameCore::Definition::RandomAgenda const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2278230);
}

// XP2 pending 0x2282610
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomAgenda">>::push_back(const GameCore::Definition::RandomAgenda * ref) {
    /* XP2 assembly
    0x2282610: push   rax
    0x2282611: mov    QWORD PTR [rsp],rsi
    0x2282615: mov    rax,QWORD PTR [rdi+0x8]
    0x2282619: cmp    rax,QWORD PTR [rdi+0x10]
    0x228261d: jae    228262d
    0x228261f: mov    rcx,QWORD PTR [rsp]
    0x2282623: mov    QWORD PTR [rax],rcx
    0x2282626: add    QWORD PTR [rdi+0x8],0x8
    0x228262b: pop    rax
    0x228262c: ret
    0x228262d: mov    rsi,rsp
    0x2282630: call   1e65130 <void std::__1::vector<GameCore::Definition::RandomAgenda const*, std::__1::allocator<GameCore::Definition::RandomAgenda const*> >::__emplace_back_slow_path<GameCore::Definition::RandomAgenda const*>(GameCore::Definition::RandomAgenda const*&&)@plt>
    0x2282635: pop    rax
    0x2282636: ret
    */
    xp2::unimplemented(0x2282610);
}

// XP2 pending 0x22828a0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomAgenda">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomAgenda">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomAgenda">> && rhs) {
    /* XP2 assembly
    0x22828a0: push   rbx
    0x22828a1: mov    rbx,rdi
    0x22828a4: cmp    rbx,rsi
    0x22828a7: je     22828b1
    0x22828a9: mov    rdi,rbx
    0x22828ac: call   1e5bae0 <std::__1::vector<GameCore::Definition::RandomAgenda const*, std::__1::allocator<GameCore::Definition::RandomAgenda const*> >::__move_assign(std::__1::vector<GameCore::Definition::RandomAgenda const*, std::__1::allocator<GameCore::Definition::RandomAgenda const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22828b1: mov    rax,rbx
    0x22828b4: pop    rbx
    0x22828b5: ret
    */
    xp2::unimplemented(0x22828a0);
}

// XP2 pending 0x29fbb40
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomAgenda">>::begin() const {
    /* XP2 assembly
    0x29fbb40: mov    rax,QWORD PTR [rdi]
    0x29fbb43: ret
    */
    xp2::unimplemented(0x29fbb40);
}

// XP2 pending 0x29fbb50
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomAgenda">>::end() const {
    /* XP2 assembly
    0x29fbb50: mov    rax,QWORD PTR [rdi+0x8]
    0x29fbb54: ret
    */
    xp2::unimplemented(0x29fbb50);
}

// XP2 pending 0x227f370
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227f370: xorps  xmm0,xmm0
    0x227f373: movups XMMWORD PTR [rdi],xmm0
    0x227f376: mov    QWORD PTR [rdi+0x10],0x0
    0x227f37e: ret
    */
    xp2::unimplemented(0x227f370);
}

// XP2 pending 0x227f4e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227f4e0: jmp    1e3c860 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Damage const*, std::__1::allocator<GameCore::Definition::RandomEvent_Damage const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227f4e0);
}

// XP2 pending 0x229c850
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">>::push_back(const GameCore::Definition::RandomEvent_Damage * ref) {
    /* XP2 assembly
    0x229c850: push   rax
    0x229c851: mov    QWORD PTR [rsp],rsi
    0x229c855: mov    rax,QWORD PTR [rdi+0x8]
    0x229c859: cmp    rax,QWORD PTR [rdi+0x10]
    0x229c85d: jae    229c86d
    0x229c85f: mov    rcx,QWORD PTR [rsp]
    0x229c863: mov    QWORD PTR [rax],rcx
    0x229c866: add    QWORD PTR [rdi+0x8],0x8
    0x229c86b: pop    rax
    0x229c86c: ret
    0x229c86d: mov    rsi,rsp
    0x229c870: call   1e76ec0 <void std::__1::vector<GameCore::Definition::RandomEvent_Damage const*, std::__1::allocator<GameCore::Definition::RandomEvent_Damage const*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Damage const*>(GameCore::Definition::RandomEvent_Damage const*&&)@plt>
    0x229c875: pop    rax
    0x229c876: ret
    */
    xp2::unimplemented(0x229c850);
}

// XP2 pending 0x229cae0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">> && rhs) {
    /* XP2 assembly
    0x229cae0: push   rbx
    0x229cae1: mov    rbx,rdi
    0x229cae4: cmp    rbx,rsi
    0x229cae7: je     229caf1
    0x229cae9: mov    rdi,rbx
    0x229caec: call   1e38800 <std::__1::vector<GameCore::Definition::RandomEvent_Damage const*, std::__1::allocator<GameCore::Definition::RandomEvent_Damage const*> >::__move_assign(std::__1::vector<GameCore::Definition::RandomEvent_Damage const*, std::__1::allocator<GameCore::Definition::RandomEvent_Damage const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x229caf1: mov    rax,rbx
    0x229caf4: pop    rbx
    0x229caf5: ret
    */
    xp2::unimplemented(0x229cae0);
}

// XP2 pending 0x2974a10
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">>::begin() const {
    /* XP2 assembly
    0x2974a10: mov    rax,QWORD PTR [rdi]
    0x2974a13: ret
    */
    xp2::unimplemented(0x2974a10);
}

// XP2 pending 0x2974a20
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Damage">>::end() const {
    /* XP2 assembly
    0x2974a20: mov    rax,QWORD PTR [rdi+0x8]
    0x2974a24: ret
    */
    xp2::unimplemented(0x2974a20);
}

// XP2 pending 0x227f380
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227f380: xorps  xmm0,xmm0
    0x227f383: movups XMMWORD PTR [rdi],xmm0
    0x227f386: mov    QWORD PTR [rdi+0x10],0x0
    0x227f38e: ret
    */
    xp2::unimplemented(0x227f380);
}

// XP2 pending 0x227f4d0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227f4d0: jmp    1f96e80 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Frequency const*, std::__1::allocator<GameCore::Definition::RandomEvent_Frequency const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227f4d0);
}

// XP2 pending 0x229cbd0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">>::push_back(const GameCore::Definition::RandomEvent_Frequency * ref) {
    /* XP2 assembly
    0x229cbd0: push   rax
    0x229cbd1: mov    QWORD PTR [rsp],rsi
    0x229cbd5: mov    rax,QWORD PTR [rdi+0x8]
    0x229cbd9: cmp    rax,QWORD PTR [rdi+0x10]
    0x229cbdd: jae    229cbed
    0x229cbdf: mov    rcx,QWORD PTR [rsp]
    0x229cbe3: mov    QWORD PTR [rax],rcx
    0x229cbe6: add    QWORD PTR [rdi+0x8],0x8
    0x229cbeb: pop    rax
    0x229cbec: ret
    0x229cbed: mov    rsi,rsp
    0x229cbf0: call   1e3b910 <void std::__1::vector<GameCore::Definition::RandomEvent_Frequency const*, std::__1::allocator<GameCore::Definition::RandomEvent_Frequency const*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Frequency const*>(GameCore::Definition::RandomEvent_Frequency const*&&)@plt>
    0x229cbf5: pop    rax
    0x229cbf6: ret
    */
    xp2::unimplemented(0x229cbd0);
}

// XP2 pending 0x229ce60
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">> && rhs) {
    /* XP2 assembly
    0x229ce60: push   rbx
    0x229ce61: mov    rbx,rdi
    0x229ce64: cmp    rbx,rsi
    0x229ce67: je     229ce71
    0x229ce69: mov    rdi,rbx
    0x229ce6c: call   1e1bb10 <std::__1::vector<GameCore::Definition::RandomEvent_Frequency const*, std::__1::allocator<GameCore::Definition::RandomEvent_Frequency const*> >::__move_assign(std::__1::vector<GameCore::Definition::RandomEvent_Frequency const*, std::__1::allocator<GameCore::Definition::RandomEvent_Frequency const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x229ce71: mov    rax,rbx
    0x229ce74: pop    rbx
    0x229ce75: ret
    */
    xp2::unimplemented(0x229ce60);
}

// XP2 pending 0x29aab80
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">>::begin() const {
    /* XP2 assembly
    0x29aab80: mov    rax,QWORD PTR [rdi]
    0x29aab83: ret
    */
    xp2::unimplemented(0x29aab80);
}

// XP2 pending 0x29aab90
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Frequency">>::end() const {
    /* XP2 assembly
    0x29aab90: mov    rax,QWORD PTR [rdi+0x8]
    0x29aab94: ret
    */
    xp2::unimplemented(0x29aab90);
}

// XP2 pending 0x227f390
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227f390: xorps  xmm0,xmm0
    0x227f393: movups XMMWORD PTR [rdi],xmm0
    0x227f396: mov    QWORD PTR [rdi+0x10],0x0
    0x227f39e: ret
    */
    xp2::unimplemented(0x227f390);
}

// XP2 pending 0x227f4c0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227f4c0: jmp    1e1a7f0 <std::__1::__vector_base<GameCore::Definition::RandomEvent_PillagedImprovement const*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedImprovement const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227f4c0);
}

// XP2 pending 0x229cf80
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">>::push_back(const GameCore::Definition::RandomEvent_PillagedImprovement * ref) {
    /* XP2 assembly
    0x229cf80: push   rax
    0x229cf81: mov    QWORD PTR [rsp],rsi
    0x229cf85: mov    rax,QWORD PTR [rdi+0x8]
    0x229cf89: cmp    rax,QWORD PTR [rdi+0x10]
    0x229cf8d: jae    229cf9d
    0x229cf8f: mov    rcx,QWORD PTR [rsp]
    0x229cf93: mov    QWORD PTR [rax],rcx
    0x229cf96: add    QWORD PTR [rdi+0x8],0x8
    0x229cf9b: pop    rax
    0x229cf9c: ret
    0x229cf9d: mov    rsi,rsp
    0x229cfa0: call   1f97190 <void std::__1::vector<GameCore::Definition::RandomEvent_PillagedImprovement const*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedImprovement const*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_PillagedImprovement const*>(GameCore::Definition::RandomEvent_PillagedImprovement const*&&)@plt>
    0x229cfa5: pop    rax
    0x229cfa6: ret
    */
    xp2::unimplemented(0x229cf80);
}

// XP2 pending 0x229d210
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">> && rhs) {
    /* XP2 assembly
    0x229d210: push   rbx
    0x229d211: mov    rbx,rdi
    0x229d214: cmp    rbx,rsi
    0x229d217: je     229d221
    0x229d219: mov    rdi,rbx
    0x229d21c: call   1f67720 <std::__1::vector<GameCore::Definition::RandomEvent_PillagedImprovement const*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedImprovement const*> >::__move_assign(std::__1::vector<GameCore::Definition::RandomEvent_PillagedImprovement const*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedImprovement const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x229d221: mov    rax,rbx
    0x229d224: pop    rbx
    0x229d225: ret
    */
    xp2::unimplemented(0x229d210);
}

// XP2 pending 0x2974090
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">>::begin() const {
    /* XP2 assembly
    0x2974090: mov    rax,QWORD PTR [rdi]
    0x2974093: ret
    */
    xp2::unimplemented(0x2974090);
}

// XP2 pending 0x29740a0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_PillagedImprovement">>::end() const {
    /* XP2 assembly
    0x29740a0: mov    rax,QWORD PTR [rdi+0x8]
    0x29740a4: ret
    */
    xp2::unimplemented(0x29740a0);
}

// XP2 pending 0x227f3a0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227f3a0: xorps  xmm0,xmm0
    0x227f3a3: movups XMMWORD PTR [rdi],xmm0
    0x227f3a6: mov    QWORD PTR [rdi+0x10],0x0
    0x227f3ae: ret
    */
    xp2::unimplemented(0x227f3a0);
}

// XP2 pending 0x227f4b0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227f4b0: jmp    1e2ef30 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Terrain const*, std::__1::allocator<GameCore::Definition::RandomEvent_Terrain const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227f4b0);
}

// XP2 pending 0x229d300
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">>::push_back(const GameCore::Definition::RandomEvent_Terrain * ref) {
    /* XP2 assembly
    0x229d300: push   rax
    0x229d301: mov    QWORD PTR [rsp],rsi
    0x229d305: mov    rax,QWORD PTR [rdi+0x8]
    0x229d309: cmp    rax,QWORD PTR [rdi+0x10]
    0x229d30d: jae    229d31d
    0x229d30f: mov    rcx,QWORD PTR [rsp]
    0x229d313: mov    QWORD PTR [rax],rcx
    0x229d316: add    QWORD PTR [rdi+0x8],0x8
    0x229d31b: pop    rax
    0x229d31c: ret
    0x229d31d: mov    rsi,rsp
    0x229d320: call   1fa0070 <void std::__1::vector<GameCore::Definition::RandomEvent_Terrain const*, std::__1::allocator<GameCore::Definition::RandomEvent_Terrain const*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Terrain const*>(GameCore::Definition::RandomEvent_Terrain const*&&)@plt>
    0x229d325: pop    rax
    0x229d326: ret
    */
    xp2::unimplemented(0x229d300);
}

// XP2 pending 0x229d590
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">> && rhs) {
    /* XP2 assembly
    0x229d590: push   rbx
    0x229d591: mov    rbx,rdi
    0x229d594: cmp    rbx,rsi
    0x229d597: je     229d5a1
    0x229d599: mov    rdi,rbx
    0x229d59c: call   1f979a0 <std::__1::vector<GameCore::Definition::RandomEvent_Terrain const*, std::__1::allocator<GameCore::Definition::RandomEvent_Terrain const*> >::__move_assign(std::__1::vector<GameCore::Definition::RandomEvent_Terrain const*, std::__1::allocator<GameCore::Definition::RandomEvent_Terrain const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x229d5a1: mov    rax,rbx
    0x229d5a4: pop    rbx
    0x229d5a5: ret
    */
    xp2::unimplemented(0x229d590);
}

// XP2 pending 0x2974970
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">>::begin() const {
    /* XP2 assembly
    0x2974970: mov    rax,QWORD PTR [rdi]
    0x2974973: ret
    */
    xp2::unimplemented(0x2974970);
}

// XP2 pending 0x2974980
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Terrain">>::end() const {
    /* XP2 assembly
    0x2974980: mov    rax,QWORD PTR [rdi+0x8]
    0x2974984: ret
    */
    xp2::unimplemented(0x2974980);
}

// XP2 pending 0x227f3b0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227f3b0: xorps  xmm0,xmm0
    0x227f3b3: movups XMMWORD PTR [rdi],xmm0
    0x227f3b6: mov    QWORD PTR [rdi+0x10],0x0
    0x227f3be: ret
    */
    xp2::unimplemented(0x227f3b0);
}

// XP2 pending 0x227f4a0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227f4a0: jmp    1e429c0 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Yield const*, std::__1::allocator<GameCore::Definition::RandomEvent_Yield const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227f4a0);
}

// XP2 pending 0x229d680
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">>::push_back(const GameCore::Definition::RandomEvent_Yield * ref) {
    /* XP2 assembly
    0x229d680: push   rax
    0x229d681: mov    QWORD PTR [rsp],rsi
    0x229d685: mov    rax,QWORD PTR [rdi+0x8]
    0x229d689: cmp    rax,QWORD PTR [rdi+0x10]
    0x229d68d: jae    229d69d
    0x229d68f: mov    rcx,QWORD PTR [rsp]
    0x229d693: mov    QWORD PTR [rax],rcx
    0x229d696: add    QWORD PTR [rdi+0x8],0x8
    0x229d69b: pop    rax
    0x229d69c: ret
    0x229d69d: mov    rsi,rsp
    0x229d6a0: call   1ea8160 <void std::__1::vector<GameCore::Definition::RandomEvent_Yield const*, std::__1::allocator<GameCore::Definition::RandomEvent_Yield const*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Yield const*>(GameCore::Definition::RandomEvent_Yield const*&&)@plt>
    0x229d6a5: pop    rax
    0x229d6a6: ret
    */
    xp2::unimplemented(0x229d680);
}

// XP2 pending 0x229d910
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">> && rhs) {
    /* XP2 assembly
    0x229d910: push   rbx
    0x229d911: mov    rbx,rdi
    0x229d914: cmp    rbx,rsi
    0x229d917: je     229d921
    0x229d919: mov    rdi,rbx
    0x229d91c: call   1eccf20 <std::__1::vector<GameCore::Definition::RandomEvent_Yield const*, std::__1::allocator<GameCore::Definition::RandomEvent_Yield const*> >::__move_assign(std::__1::vector<GameCore::Definition::RandomEvent_Yield const*, std::__1::allocator<GameCore::Definition::RandomEvent_Yield const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x229d921: mov    rax,rbx
    0x229d924: pop    rbx
    0x229d925: ret
    */
    xp2::unimplemented(0x229d910);
}

// XP2 pending 0x2974ae0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">>::begin() const {
    /* XP2 assembly
    0x2974ae0: mov    rax,QWORD PTR [rdi]
    0x2974ae3: ret
    */
    xp2::unimplemented(0x2974ae0);
}

// XP2 pending 0x2974af0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::RandomEvent_Yield">>::end() const {
    /* XP2 assembly
    0x2974af0: mov    rax,QWORD PTR [rdi+0x8]
    0x2974af4: ret
    */
    xp2::unimplemented(0x2974af0);
}

// XP2 pending 0x217a470
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Religion">>::begin() const {
    /* XP2 assembly
    0x217a470: mov    rax,QWORD PTR [rdi]
    0x217a473: ret
    */
    xp2::unimplemented(0x217a470);
}

// XP2 pending 0x217a480
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Religion">>::end() const {
    /* XP2 assembly
    0x217a480: mov    rax,QWORD PTR [rdi+0x8]
    0x217a484: ret
    */
    xp2::unimplemented(0x217a480);
}

// XP2 pending 0x2279d40
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Religion">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279d40: xorps  xmm0,xmm0
    0x2279d43: movups XMMWORD PTR [rdi],xmm0
    0x2279d46: mov    QWORD PTR [rdi+0x10],0x0
    0x2279d4e: ret
    */
    xp2::unimplemented(0x2279d40);
}

// XP2 pending 0x2279ea0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Religion">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279ea0: jmp    1f1b5b0 <std::__1::__vector_base<GameCore::Definition::Religion const*, std::__1::allocator<GameCore::Definition::Religion const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279ea0);
}

// XP2 pending 0x2289e60
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Religion">>::push_back(const GameCore::Definition::Religion * ref) {
    /* XP2 assembly
    0x2289e60: push   rax
    0x2289e61: mov    QWORD PTR [rsp],rsi
    0x2289e65: mov    rax,QWORD PTR [rdi+0x8]
    0x2289e69: cmp    rax,QWORD PTR [rdi+0x10]
    0x2289e6d: jae    2289e7d
    0x2289e6f: mov    rcx,QWORD PTR [rsp]
    0x2289e73: mov    QWORD PTR [rax],rcx
    0x2289e76: add    QWORD PTR [rdi+0x8],0x8
    0x2289e7b: pop    rax
    0x2289e7c: ret
    0x2289e7d: mov    rsi,rsp
    0x2289e80: call   1e407b0 <void std::__1::vector<GameCore::Definition::Religion const*, std::__1::allocator<GameCore::Definition::Religion const*> >::__emplace_back_slow_path<GameCore::Definition::Religion const*>(GameCore::Definition::Religion const*&&)@plt>
    0x2289e85: pop    rax
    0x2289e86: ret
    */
    xp2::unimplemented(0x2289e60);
}

// XP2 pending 0x228a0f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Religion">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Religion">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Religion">> && rhs) {
    /* XP2 assembly
    0x228a0f0: push   rbx
    0x228a0f1: mov    rbx,rdi
    0x228a0f4: cmp    rbx,rsi
    0x228a0f7: je     228a101
    0x228a0f9: mov    rdi,rbx
    0x228a0fc: call   1e48c90 <std::__1::vector<GameCore::Definition::Religion const*, std::__1::allocator<GameCore::Definition::Religion const*> >::__move_assign(std::__1::vector<GameCore::Definition::Religion const*, std::__1::allocator<GameCore::Definition::Religion const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228a101: mov    rax,rbx
    0x228a104: pop    rbx
    0x228a105: ret
    */
    xp2::unimplemented(0x228a0f0);
}

// XP2 pending 0x227f9d0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227f9d0: xorps  xmm0,xmm0
    0x227f9d3: movups XMMWORD PTR [rdi],xmm0
    0x227f9d6: mov    QWORD PTR [rdi+0x10],0x0
    0x227f9de: ret
    */
    xp2::unimplemented(0x227f9d0);
}

// XP2 pending 0x227faa0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227faa0: jmp    1eb1600 <std::__1::__vector_base<GameCore::Definition::ResolutionEffect const*, std::__1::allocator<GameCore::Definition::ResolutionEffect const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227faa0);
}

// XP2 pending 0x231f550
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">>::push_back(const GameCore::Definition::ResolutionEffect * ref) {
    /* XP2 assembly
    0x231f550: push   rax
    0x231f551: mov    QWORD PTR [rsp],rsi
    0x231f555: mov    rax,QWORD PTR [rdi+0x8]
    0x231f559: cmp    rax,QWORD PTR [rdi+0x10]
    0x231f55d: jae    231f56d
    0x231f55f: mov    rcx,QWORD PTR [rsp]
    0x231f563: mov    QWORD PTR [rax],rcx
    0x231f566: add    QWORD PTR [rdi+0x8],0x8
    0x231f56b: pop    rax
    0x231f56c: ret
    0x231f56d: mov    rsi,rsp
    0x231f570: call   1f50a90 <void std::__1::vector<GameCore::Definition::ResolutionEffect const*, std::__1::allocator<GameCore::Definition::ResolutionEffect const*> >::__emplace_back_slow_path<GameCore::Definition::ResolutionEffect const*>(GameCore::Definition::ResolutionEffect const*&&)@plt>
    0x231f575: pop    rax
    0x231f576: ret
    */
    xp2::unimplemented(0x231f550);
}

// XP2 pending 0x231f7e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">> && rhs) {
    /* XP2 assembly
    0x231f7e0: push   rbx
    0x231f7e1: mov    rbx,rdi
    0x231f7e4: cmp    rbx,rsi
    0x231f7e7: je     231f7f1
    0x231f7e9: mov    rdi,rbx
    0x231f7ec: call   1f71d50 <std::__1::vector<GameCore::Definition::ResolutionEffect const*, std::__1::allocator<GameCore::Definition::ResolutionEffect const*> >::__move_assign(std::__1::vector<GameCore::Definition::ResolutionEffect const*, std::__1::allocator<GameCore::Definition::ResolutionEffect const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x231f7f1: mov    rax,rbx
    0x231f7f4: pop    rbx
    0x231f7f5: ret
    */
    xp2::unimplemented(0x231f7e0);
}

// XP2 pending 0x242c470
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">>::begin() const {
    /* XP2 assembly
    0x242c470: mov    rax,QWORD PTR [rdi]
    0x242c473: ret
    */
    xp2::unimplemented(0x242c470);
}

// XP2 pending 0x242c480
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ResolutionEffect">>::end() const {
    /* XP2 assembly
    0x242c480: mov    rax,QWORD PTR [rdi+0x8]
    0x242c484: ret
    */
    xp2::unimplemented(0x242c480);
}

// XP2 pending 0x2280cf0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280cf0: xorps  xmm0,xmm0
    0x2280cf3: movups XMMWORD PTR [rdi],xmm0
    0x2280cf6: mov    QWORD PTR [rdi+0x10],0x0
    0x2280cfe: ret
    */
    xp2::unimplemented(0x2280cf0);
}

// XP2 pending 0x2280d90
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280d90: jmp    1e2c0e0 <std::__1::__vector_base<GameCore::Definition::Resource const*, std::__1::allocator<GameCore::Definition::Resource const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2280d90);
}

// XP2 pending 0x2322f80
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource">>::push_back(const GameCore::Definition::Resource * ref) {
    /* XP2 assembly
    0x2322f80: push   rax
    0x2322f81: mov    QWORD PTR [rsp],rsi
    0x2322f85: mov    rax,QWORD PTR [rdi+0x8]
    0x2322f89: cmp    rax,QWORD PTR [rdi+0x10]
    0x2322f8d: jae    2322f9d
    0x2322f8f: mov    rcx,QWORD PTR [rsp]
    0x2322f93: mov    QWORD PTR [rax],rcx
    0x2322f96: add    QWORD PTR [rdi+0x8],0x8
    0x2322f9b: pop    rax
    0x2322f9c: ret
    0x2322f9d: mov    rsi,rsp
    0x2322fa0: call   1eaacb0 <void std::__1::vector<GameCore::Definition::Resource const*, std::__1::allocator<GameCore::Definition::Resource const*> >::__emplace_back_slow_path<GameCore::Definition::Resource const*>(GameCore::Definition::Resource const*&&)@plt>
    0x2322fa5: pop    rax
    0x2322fa6: ret
    */
    xp2::unimplemented(0x2322f80);
}

// XP2 pending 0x2323200
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource">> && rhs) {
    /* XP2 assembly
    0x2323200: push   rbx
    0x2323201: mov    rbx,rdi
    0x2323204: cmp    rbx,rsi
    0x2323207: je     2323211
    0x2323209: mov    rdi,rbx
    0x232320c: call   1e449e0 <std::__1::vector<GameCore::Definition::Resource const*, std::__1::allocator<GameCore::Definition::Resource const*> >::__move_assign(std::__1::vector<GameCore::Definition::Resource const*, std::__1::allocator<GameCore::Definition::Resource const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2323211: mov    rax,rbx
    0x2323214: pop    rbx
    0x2323215: ret
    */
    xp2::unimplemented(0x2323200);
}

// XP2 pending 0x21d67e0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">>::begin() const {
    /* XP2 assembly
    0x21d67e0: mov    rax,QWORD PTR [rdi]
    0x21d67e3: ret
    */
    xp2::unimplemented(0x21d67e0);
}

// XP2 pending 0x21d67f0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_Harvest>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">>::end() const {
    /* XP2 assembly
    0x21d67f0: mov    rax,QWORD PTR [rdi+0x8]
    0x21d67f4: ret
    */
    xp2::unimplemented(0x21d67f0);
}

// XP2 pending 0x227fb20
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227fb20: xorps  xmm0,xmm0
    0x227fb23: movups XMMWORD PTR [rdi],xmm0
    0x227fb26: mov    QWORD PTR [rdi+0x10],0x0
    0x227fb2e: ret
    */
    xp2::unimplemented(0x227fb20);
}

// XP2 pending 0x227fc50
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227fc50: jmp    1eaa8c0 <std::__1::__vector_base<GameCore::Definition::Resource_Harvest const*, std::__1::allocator<GameCore::Definition::Resource_Harvest const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227fc50);
}

// XP2 pending 0x231f8d0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">>::push_back(const GameCore::Definition::Resource_Harvest * ref) {
    /* XP2 assembly
    0x231f8d0: push   rax
    0x231f8d1: mov    QWORD PTR [rsp],rsi
    0x231f8d5: mov    rax,QWORD PTR [rdi+0x8]
    0x231f8d9: cmp    rax,QWORD PTR [rdi+0x10]
    0x231f8dd: jae    231f8ed
    0x231f8df: mov    rcx,QWORD PTR [rsp]
    0x231f8e3: mov    QWORD PTR [rax],rcx
    0x231f8e6: add    QWORD PTR [rdi+0x8],0x8
    0x231f8eb: pop    rax
    0x231f8ec: ret
    0x231f8ed: mov    rsi,rsp
    0x231f8f0: call   1fb2650 <void std::__1::vector<GameCore::Definition::Resource_Harvest const*, std::__1::allocator<GameCore::Definition::Resource_Harvest const*> >::__emplace_back_slow_path<GameCore::Definition::Resource_Harvest const*>(GameCore::Definition::Resource_Harvest const*&&)@plt>
    0x231f8f5: pop    rax
    0x231f8f6: ret
    */
    xp2::unimplemented(0x231f8d0);
}

// XP2 pending 0x231fb60
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_Harvest">> && rhs) {
    /* XP2 assembly
    0x231fb60: push   rbx
    0x231fb61: mov    rbx,rdi
    0x231fb64: cmp    rbx,rsi
    0x231fb67: je     231fb71
    0x231fb69: mov    rdi,rbx
    0x231fb6c: call   1ed04b0 <std::__1::vector<GameCore::Definition::Resource_Harvest const*, std::__1::allocator<GameCore::Definition::Resource_Harvest const*> >::__move_assign(std::__1::vector<GameCore::Definition::Resource_Harvest const*, std::__1::allocator<GameCore::Definition::Resource_Harvest const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x231fb71: mov    rax,rbx
    0x231fb74: pop    rbx
    0x231fb75: ret
    */
    xp2::unimplemented(0x231fb60);
}

// XP2 pending 0x227fb30
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227fb30: xorps  xmm0,xmm0
    0x227fb33: movups XMMWORD PTR [rdi],xmm0
    0x227fb36: mov    QWORD PTR [rdi+0x10],0x0
    0x227fb3e: ret
    */
    xp2::unimplemented(0x227fb30);
}

// XP2 pending 0x227fc40
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227fc40: jmp    1ed0510 <std::__1::__vector_base<GameCore::Definition::Resource_TradeRouteYield const*, std::__1::allocator<GameCore::Definition::Resource_TradeRouteYield const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227fc40);
}

// XP2 pending 0x231fda0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">>::push_back(const GameCore::Definition::Resource_TradeRouteYield * ref) {
    /* XP2 assembly
    0x231fda0: push   rax
    0x231fda1: mov    QWORD PTR [rsp],rsi
    0x231fda5: mov    rax,QWORD PTR [rdi+0x8]
    0x231fda9: cmp    rax,QWORD PTR [rdi+0x10]
    0x231fdad: jae    231fdbd
    0x231fdaf: mov    rcx,QWORD PTR [rsp]
    0x231fdb3: mov    QWORD PTR [rax],rcx
    0x231fdb6: add    QWORD PTR [rdi+0x8],0x8
    0x231fdbb: pop    rax
    0x231fdbc: ret
    0x231fdbd: mov    rsi,rsp
    0x231fdc0: call   1e73f20 <void std::__1::vector<GameCore::Definition::Resource_TradeRouteYield const*, std::__1::allocator<GameCore::Definition::Resource_TradeRouteYield const*> >::__emplace_back_slow_path<GameCore::Definition::Resource_TradeRouteYield const*>(GameCore::Definition::Resource_TradeRouteYield const*&&)@plt>
    0x231fdc5: pop    rax
    0x231fdc6: ret
    */
    xp2::unimplemented(0x231fda0);
}

// XP2 pending 0x2320030
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_TradeRouteYield">> && rhs) {
    /* XP2 assembly
    0x2320030: push   rbx
    0x2320031: mov    rbx,rdi
    0x2320034: cmp    rbx,rsi
    0x2320037: je     2320041
    0x2320039: mov    rdi,rbx
    0x232003c: call   1fae970 <std::__1::vector<GameCore::Definition::Resource_TradeRouteYield const*, std::__1::allocator<GameCore::Definition::Resource_TradeRouteYield const*> >::__move_assign(std::__1::vector<GameCore::Definition::Resource_TradeRouteYield const*, std::__1::allocator<GameCore::Definition::Resource_TradeRouteYield const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2320041: mov    rax,rbx
    0x2320044: pop    rbx
    0x2320045: ret
    */
    xp2::unimplemented(0x2320030);
}

// XP2 pending 0x21d6830
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">>::begin() const {
    /* XP2 assembly
    0x21d6830: mov    rax,QWORD PTR [rdi]
    0x21d6833: ret
    */
    xp2::unimplemented(0x21d6830);
}

// XP2 pending 0x21d6840
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">>::end() const {
    /* XP2 assembly
    0x21d6840: mov    rax,QWORD PTR [rdi+0x8]
    0x21d6844: ret
    */
    xp2::unimplemented(0x21d6840);
}

// XP2 pending 0x227fb40
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227fb40: xorps  xmm0,xmm0
    0x227fb43: movups XMMWORD PTR [rdi],xmm0
    0x227fb46: mov    QWORD PTR [rdi+0x10],0x0
    0x227fb4e: ret
    */
    xp2::unimplemented(0x227fb40);
}

// XP2 pending 0x227fc30
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227fc30: jmp    1e7fcd0 <std::__1::__vector_base<GameCore::Definition::Resource_YieldChange const*, std::__1::allocator<GameCore::Definition::Resource_YieldChange const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227fc30);
}

// XP2 pending 0x2320150
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">>::push_back(const GameCore::Definition::Resource_YieldChange * ref) {
    /* XP2 assembly
    0x2320150: push   rax
    0x2320151: mov    QWORD PTR [rsp],rsi
    0x2320155: mov    rax,QWORD PTR [rdi+0x8]
    0x2320159: cmp    rax,QWORD PTR [rdi+0x10]
    0x232015d: jae    232016d
    0x232015f: mov    rcx,QWORD PTR [rsp]
    0x2320163: mov    QWORD PTR [rax],rcx
    0x2320166: add    QWORD PTR [rdi+0x8],0x8
    0x232016b: pop    rax
    0x232016c: ret
    0x232016d: mov    rsi,rsp
    0x2320170: call   1e84360 <void std::__1::vector<GameCore::Definition::Resource_YieldChange const*, std::__1::allocator<GameCore::Definition::Resource_YieldChange const*> >::__emplace_back_slow_path<GameCore::Definition::Resource_YieldChange const*>(GameCore::Definition::Resource_YieldChange const*&&)@plt>
    0x2320175: pop    rax
    0x2320176: ret
    */
    xp2::unimplemented(0x2320150);
}

// XP2 pending 0x23203e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Resource_YieldChange">> && rhs) {
    /* XP2 assembly
    0x23203e0: push   rbx
    0x23203e1: mov    rbx,rdi
    0x23203e4: cmp    rbx,rsi
    0x23203e7: je     23203f1
    0x23203e9: mov    rdi,rbx
    0x23203ec: call   1eedde0 <std::__1::vector<GameCore::Definition::Resource_YieldChange const*, std::__1::allocator<GameCore::Definition::Resource_YieldChange const*> >::__move_assign(std::__1::vector<GameCore::Definition::Resource_YieldChange const*, std::__1::allocator<GameCore::Definition::Resource_YieldChange const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x23203f1: mov    rax,rbx
    0x23203f4: pop    rbx
    0x23203f5: ret
    */
    xp2::unimplemented(0x23203e0);
}

// XP2 pending 0x227ffd0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227ffd0: xorps  xmm0,xmm0
    0x227ffd3: movups XMMWORD PTR [rdi],xmm0
    0x227ffd6: mov    QWORD PTR [rdi+0x10],0x0
    0x227ffde: ret
    */
    xp2::unimplemented(0x227ffd0);
}

// XP2 pending 0x2280050
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280050: jmp    1e2b910 <std::__1::__vector_base<GameCore::Definition::Route_ValidBuildUnit const*, std::__1::allocator<GameCore::Definition::Route_ValidBuildUnit const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2280050);
}

// XP2 pending 0x2320680
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">>::push_back(const GameCore::Definition::Route_ValidBuildUnit * ref) {
    /* XP2 assembly
    0x2320680: push   rax
    0x2320681: mov    QWORD PTR [rsp],rsi
    0x2320685: mov    rax,QWORD PTR [rdi+0x8]
    0x2320689: cmp    rax,QWORD PTR [rdi+0x10]
    0x232068d: jae    232069d
    0x232068f: mov    rcx,QWORD PTR [rsp]
    0x2320693: mov    QWORD PTR [rax],rcx
    0x2320696: add    QWORD PTR [rdi+0x8],0x8
    0x232069b: pop    rax
    0x232069c: ret
    0x232069d: mov    rsi,rsp
    0x23206a0: call   1e8f460 <void std::__1::vector<GameCore::Definition::Route_ValidBuildUnit const*, std::__1::allocator<GameCore::Definition::Route_ValidBuildUnit const*> >::__emplace_back_slow_path<GameCore::Definition::Route_ValidBuildUnit const*>(GameCore::Definition::Route_ValidBuildUnit const*&&)@plt>
    0x23206a5: pop    rax
    0x23206a6: ret
    */
    xp2::unimplemented(0x2320680);
}

// XP2 pending 0x2320910
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Route_ValidBuildUnit">> && rhs) {
    /* XP2 assembly
    0x2320910: push   rbx
    0x2320911: mov    rbx,rdi
    0x2320914: cmp    rbx,rsi
    0x2320917: je     2320921
    0x2320919: mov    rdi,rbx
    0x232091c: call   1f5ed00 <std::__1::vector<GameCore::Definition::Route_ValidBuildUnit const*, std::__1::allocator<GameCore::Definition::Route_ValidBuildUnit const*> >::__move_assign(std::__1::vector<GameCore::Definition::Route_ValidBuildUnit const*, std::__1::allocator<GameCore::Definition::Route_ValidBuildUnit const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2320921: mov    rax,rbx
    0x2320924: pop    rbx
    0x2320925: ret
    */
    xp2::unimplemented(0x2320910);
}

// XP2 pending 0x2280220
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ScoringLineItem">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280220: xorps  xmm0,xmm0
    0x2280223: movups XMMWORD PTR [rdi],xmm0
    0x2280226: mov    QWORD PTR [rdi+0x10],0x0
    0x228022e: ret
    */
    xp2::unimplemented(0x2280220);
}

// XP2 pending 0x2280290
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ScoringLineItem">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280290: jmp    1e34f30 <std::__1::__vector_base<GameCore::Definition::ScoringLineItem const*, std::__1::allocator<GameCore::Definition::ScoringLineItem const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2280290);
}

// XP2 pending 0x2320ba0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ScoringLineItem">>::push_back(const GameCore::Definition::ScoringLineItem * ref) {
    /* XP2 assembly
    0x2320ba0: push   rax
    0x2320ba1: mov    QWORD PTR [rsp],rsi
    0x2320ba5: mov    rax,QWORD PTR [rdi+0x8]
    0x2320ba9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2320bad: jae    2320bbd
    0x2320baf: mov    rcx,QWORD PTR [rsp]
    0x2320bb3: mov    QWORD PTR [rax],rcx
    0x2320bb6: add    QWORD PTR [rdi+0x8],0x8
    0x2320bbb: pop    rax
    0x2320bbc: ret
    0x2320bbd: mov    rsi,rsp
    0x2320bc0: call   1e78be0 <void std::__1::vector<GameCore::Definition::ScoringLineItem const*, std::__1::allocator<GameCore::Definition::ScoringLineItem const*> >::__emplace_back_slow_path<GameCore::Definition::ScoringLineItem const*>(GameCore::Definition::ScoringLineItem const*&&)@plt>
    0x2320bc5: pop    rax
    0x2320bc6: ret
    */
    xp2::unimplemented(0x2320ba0);
}

// XP2 pending 0x2320e30
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ScoringLineItem">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ScoringLineItem">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ScoringLineItem">> && rhs) {
    /* XP2 assembly
    0x2320e30: push   rbx
    0x2320e31: mov    rbx,rdi
    0x2320e34: cmp    rbx,rsi
    0x2320e37: je     2320e41
    0x2320e39: mov    rdi,rbx
    0x2320e3c: call   1edd7e0 <std::__1::vector<GameCore::Definition::ScoringLineItem const*, std::__1::allocator<GameCore::Definition::ScoringLineItem const*> >::__move_assign(std::__1::vector<GameCore::Definition::ScoringLineItem const*, std::__1::allocator<GameCore::Definition::ScoringLineItem const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2320e41: mov    rax,rbx
    0x2320e44: pop    rbx
    0x2320e45: ret
    */
    xp2::unimplemented(0x2320e30);
}

// XP2 pending 0x2b7c5a0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ScoringLineItem">>::begin() const {
    /* XP2 assembly
    0x2b7c5a0: mov    rax,QWORD PTR [rdi]
    0x2b7c5a3: ret
    */
    xp2::unimplemented(0x2b7c5a0);
}

// XP2 pending 0x2b7c5b0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::ScoringLineItem">>::end() const {
    /* XP2 assembly
    0x2b7c5b0: mov    rax,QWORD PTR [rdi+0x8]
    0x2b7c5b4: ret
    */
    xp2::unimplemented(0x2b7c5b0);
}

// XP2 pending 0x2118ec0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::SecretSociety">>::begin() const {
    /* XP2 assembly
    0x2118ec0: mov    rax,QWORD PTR [rdi]
    0x2118ec3: ret
    */
    xp2::unimplemented(0x2118ec0);
}

// XP2 pending 0x2118ed0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::SecretSociety">>::end() const {
    /* XP2 assembly
    0x2118ed0: mov    rax,QWORD PTR [rdi+0x8]
    0x2118ed4: ret
    */
    xp2::unimplemented(0x2118ed0);
}

// XP2 pending 0x21d5d00
uint32_t DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::SecretSociety">>::GetCount() const {
    /* XP2 assembly
    0x21d5d00: mov    rax,QWORD PTR [rdi+0x8]
    0x21d5d04: sub    rax,QWORD PTR [rdi]
    0x21d5d07: shr    rax,0x3
    0x21d5d0b: ret
    */
    xp2::unimplemented(0x21d5d00);
}

// XP2 pending 0x227c750
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::SecretSociety">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c750: xorps  xmm0,xmm0
    0x227c753: movups XMMWORD PTR [rdi],xmm0
    0x227c756: mov    QWORD PTR [rdi+0x10],0x0
    0x227c75e: ret
    */
    xp2::unimplemented(0x227c750);
}

// XP2 pending 0x227c7f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::SecretSociety">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227c7f0: jmp    1e31030 <std::__1::__vector_base<GameCore::Definition::SecretSociety const*, std::__1::allocator<GameCore::Definition::SecretSociety const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227c7f0);
}

// XP2 pending 0x2295310
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::SecretSociety">>::push_back(const GameCore::Definition::SecretSociety * ref) {
    /* XP2 assembly
    0x2295310: push   rax
    0x2295311: mov    QWORD PTR [rsp],rsi
    0x2295315: mov    rax,QWORD PTR [rdi+0x8]
    0x2295319: cmp    rax,QWORD PTR [rdi+0x10]
    0x229531d: jae    229532d
    0x229531f: mov    rcx,QWORD PTR [rsp]
    0x2295323: mov    QWORD PTR [rax],rcx
    0x2295326: add    QWORD PTR [rdi+0x8],0x8
    0x229532b: pop    rax
    0x229532c: ret
    0x229532d: mov    rsi,rsp
    0x2295330: call   1f8a1c0 <void std::__1::vector<GameCore::Definition::SecretSociety const*, std::__1::allocator<GameCore::Definition::SecretSociety const*> >::__emplace_back_slow_path<GameCore::Definition::SecretSociety const*>(GameCore::Definition::SecretSociety const*&&)@plt>
    0x2295335: pop    rax
    0x2295336: ret
    */
    xp2::unimplemented(0x2295310);
}

// XP2 pending 0x22955a0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::SecretSociety">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::SecretSociety">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::SecretSociety">> && rhs) {
    /* XP2 assembly
    0x22955a0: push   rbx
    0x22955a1: mov    rbx,rdi
    0x22955a4: cmp    rbx,rsi
    0x22955a7: je     22955b1
    0x22955a9: mov    rdi,rbx
    0x22955ac: call   1f55820 <std::__1::vector<GameCore::Definition::SecretSociety const*, std::__1::allocator<GameCore::Definition::SecretSociety const*> >::__move_assign(std::__1::vector<GameCore::Definition::SecretSociety const*, std::__1::allocator<GameCore::Definition::SecretSociety const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22955b1: mov    rax,rbx
    0x22955b4: pop    rbx
    0x22955b5: ret
    */
    xp2::unimplemented(0x22955a0);
}

// XP2 pending 0x2279d50
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279d50: xorps  xmm0,xmm0
    0x2279d53: movups XMMWORD PTR [rdi],xmm0
    0x2279d56: mov    QWORD PTR [rdi+0x10],0x0
    0x2279d5e: ret
    */
    xp2::unimplemented(0x2279d50);
}

// XP2 pending 0x2279e90
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279e90: jmp    1f2fd80 <std::__1::__vector_base<GameCore::Definition::StartBiasFeature const*, std::__1::allocator<GameCore::Definition::StartBiasFeature const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279e90);
}

// XP2 pending 0x228a1e0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">>::push_back(const GameCore::Definition::StartBiasFeature * ref) {
    /* XP2 assembly
    0x228a1e0: push   rax
    0x228a1e1: mov    QWORD PTR [rsp],rsi
    0x228a1e5: mov    rax,QWORD PTR [rdi+0x8]
    0x228a1e9: cmp    rax,QWORD PTR [rdi+0x10]
    0x228a1ed: jae    228a1fd
    0x228a1ef: mov    rcx,QWORD PTR [rsp]
    0x228a1f3: mov    QWORD PTR [rax],rcx
    0x228a1f6: add    QWORD PTR [rdi+0x8],0x8
    0x228a1fb: pop    rax
    0x228a1fc: ret
    0x228a1fd: mov    rsi,rsp
    0x228a200: call   1f6ab40 <void std::__1::vector<GameCore::Definition::StartBiasFeature const*, std::__1::allocator<GameCore::Definition::StartBiasFeature const*> >::__emplace_back_slow_path<GameCore::Definition::StartBiasFeature const*>(GameCore::Definition::StartBiasFeature const*&&)@plt>
    0x228a205: pop    rax
    0x228a206: ret
    */
    xp2::unimplemented(0x228a1e0);
}

// XP2 pending 0x228a470
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasFeature">> && rhs) {
    /* XP2 assembly
    0x228a470: push   rbx
    0x228a471: mov    rbx,rdi
    0x228a474: cmp    rbx,rsi
    0x228a477: je     228a481
    0x228a479: mov    rdi,rbx
    0x228a47c: call   1dfe8a0 <std::__1::vector<GameCore::Definition::StartBiasFeature const*, std::__1::allocator<GameCore::Definition::StartBiasFeature const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartBiasFeature const*, std::__1::allocator<GameCore::Definition::StartBiasFeature const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228a481: mov    rax,rbx
    0x228a484: pop    rbx
    0x228a485: ret
    */
    xp2::unimplemented(0x228a470);
}

// XP2 pending 0x2279d60
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasResource">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279d60: xorps  xmm0,xmm0
    0x2279d63: movups XMMWORD PTR [rdi],xmm0
    0x2279d66: mov    QWORD PTR [rdi+0x10],0x0
    0x2279d6e: ret
    */
    xp2::unimplemented(0x2279d60);
}

// XP2 pending 0x2279e80
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasResource">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279e80: jmp    1ed5af0 <std::__1::__vector_base<GameCore::Definition::StartBiasResource const*, std::__1::allocator<GameCore::Definition::StartBiasResource const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279e80);
}

// XP2 pending 0x228a560
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasResource">>::push_back(const GameCore::Definition::StartBiasResource * ref) {
    /* XP2 assembly
    0x228a560: push   rax
    0x228a561: mov    QWORD PTR [rsp],rsi
    0x228a565: mov    rax,QWORD PTR [rdi+0x8]
    0x228a569: cmp    rax,QWORD PTR [rdi+0x10]
    0x228a56d: jae    228a57d
    0x228a56f: mov    rcx,QWORD PTR [rsp]
    0x228a573: mov    QWORD PTR [rax],rcx
    0x228a576: add    QWORD PTR [rdi+0x8],0x8
    0x228a57b: pop    rax
    0x228a57c: ret
    0x228a57d: mov    rsi,rsp
    0x228a580: call   1ee93e0 <void std::__1::vector<GameCore::Definition::StartBiasResource const*, std::__1::allocator<GameCore::Definition::StartBiasResource const*> >::__emplace_back_slow_path<GameCore::Definition::StartBiasResource const*>(GameCore::Definition::StartBiasResource const*&&)@plt>
    0x228a585: pop    rax
    0x228a586: ret
    */
    xp2::unimplemented(0x228a560);
}

// XP2 pending 0x228a7f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasResource">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasResource">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasResource">> && rhs) {
    /* XP2 assembly
    0x228a7f0: push   rbx
    0x228a7f1: mov    rbx,rdi
    0x228a7f4: cmp    rbx,rsi
    0x228a7f7: je     228a801
    0x228a7f9: mov    rdi,rbx
    0x228a7fc: call   1e5b5f0 <std::__1::vector<GameCore::Definition::StartBiasResource const*, std::__1::allocator<GameCore::Definition::StartBiasResource const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartBiasResource const*, std::__1::allocator<GameCore::Definition::StartBiasResource const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228a801: mov    rax,rbx
    0x228a804: pop    rbx
    0x228a805: ret
    */
    xp2::unimplemented(0x228a7f0);
}

// XP2 pending 0x2279d70
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasRiver">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279d70: xorps  xmm0,xmm0
    0x2279d73: movups XMMWORD PTR [rdi],xmm0
    0x2279d76: mov    QWORD PTR [rdi+0x10],0x0
    0x2279d7e: ret
    */
    xp2::unimplemented(0x2279d70);
}

// XP2 pending 0x2279e70
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasRiver">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279e70: jmp    1ef78f0 <std::__1::__vector_base<GameCore::Definition::StartBiasRiver const*, std::__1::allocator<GameCore::Definition::StartBiasRiver const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279e70);
}

// XP2 pending 0x228a8e0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasRiver">>::push_back(const GameCore::Definition::StartBiasRiver * ref) {
    /* XP2 assembly
    0x228a8e0: push   rax
    0x228a8e1: mov    QWORD PTR [rsp],rsi
    0x228a8e5: mov    rax,QWORD PTR [rdi+0x8]
    0x228a8e9: cmp    rax,QWORD PTR [rdi+0x10]
    0x228a8ed: jae    228a8fd
    0x228a8ef: mov    rcx,QWORD PTR [rsp]
    0x228a8f3: mov    QWORD PTR [rax],rcx
    0x228a8f6: add    QWORD PTR [rdi+0x8],0x8
    0x228a8fb: pop    rax
    0x228a8fc: ret
    0x228a8fd: mov    rsi,rsp
    0x228a900: call   1f23410 <void std::__1::vector<GameCore::Definition::StartBiasRiver const*, std::__1::allocator<GameCore::Definition::StartBiasRiver const*> >::__emplace_back_slow_path<GameCore::Definition::StartBiasRiver const*>(GameCore::Definition::StartBiasRiver const*&&)@plt>
    0x228a905: pop    rax
    0x228a906: ret
    */
    xp2::unimplemented(0x228a8e0);
}

// XP2 pending 0x228ab70
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasRiver">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasRiver">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasRiver">> && rhs) {
    /* XP2 assembly
    0x228ab70: push   rbx
    0x228ab71: mov    rbx,rdi
    0x228ab74: cmp    rbx,rsi
    0x228ab77: je     228ab81
    0x228ab79: mov    rdi,rbx
    0x228ab7c: call   1f78ae0 <std::__1::vector<GameCore::Definition::StartBiasRiver const*, std::__1::allocator<GameCore::Definition::StartBiasRiver const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartBiasRiver const*, std::__1::allocator<GameCore::Definition::StartBiasRiver const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228ab81: mov    rax,rbx
    0x228ab84: pop    rbx
    0x228ab85: ret
    */
    xp2::unimplemented(0x228ab70);
}

// XP2 pending 0x2279d80
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279d80: xorps  xmm0,xmm0
    0x2279d83: movups XMMWORD PTR [rdi],xmm0
    0x2279d86: mov    QWORD PTR [rdi+0x10],0x0
    0x2279d8e: ret
    */
    xp2::unimplemented(0x2279d80);
}

// XP2 pending 0x2279e60
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279e60: jmp    1f59ff0 <std::__1::__vector_base<GameCore::Definition::StartBiasTerrain const*, std::__1::allocator<GameCore::Definition::StartBiasTerrain const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279e60);
}

// XP2 pending 0x228ac60
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">>::push_back(const GameCore::Definition::StartBiasTerrain * ref) {
    /* XP2 assembly
    0x228ac60: push   rax
    0x228ac61: mov    QWORD PTR [rsp],rsi
    0x228ac65: mov    rax,QWORD PTR [rdi+0x8]
    0x228ac69: cmp    rax,QWORD PTR [rdi+0x10]
    0x228ac6d: jae    228ac7d
    0x228ac6f: mov    rcx,QWORD PTR [rsp]
    0x228ac73: mov    QWORD PTR [rax],rcx
    0x228ac76: add    QWORD PTR [rdi+0x8],0x8
    0x228ac7b: pop    rax
    0x228ac7c: ret
    0x228ac7d: mov    rsi,rsp
    0x228ac80: call   1e8b3f0 <void std::__1::vector<GameCore::Definition::StartBiasTerrain const*, std::__1::allocator<GameCore::Definition::StartBiasTerrain const*> >::__emplace_back_slow_path<GameCore::Definition::StartBiasTerrain const*>(GameCore::Definition::StartBiasTerrain const*&&)@plt>
    0x228ac85: pop    rax
    0x228ac86: ret
    */
    xp2::unimplemented(0x228ac60);
}

// XP2 pending 0x228aef0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartBiasTerrain">> && rhs) {
    /* XP2 assembly
    0x228aef0: push   rbx
    0x228aef1: mov    rbx,rdi
    0x228aef4: cmp    rbx,rsi
    0x228aef7: je     228af01
    0x228aef9: mov    rdi,rbx
    0x228aefc: call   1e746b0 <std::__1::vector<GameCore::Definition::StartBiasTerrain const*, std::__1::allocator<GameCore::Definition::StartBiasTerrain const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartBiasTerrain const*, std::__1::allocator<GameCore::Definition::StartBiasTerrain const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x228af01: mov    rax,rbx
    0x228af04: pop    rbx
    0x228af05: ret
    */
    xp2::unimplemented(0x228aef0);
}

// XP2 pending 0x227b7b0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartEra">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b7b0: xorps  xmm0,xmm0
    0x227b7b3: movups XMMWORD PTR [rdi],xmm0
    0x227b7b6: mov    QWORD PTR [rdi+0x10],0x0
    0x227b7be: ret
    */
    xp2::unimplemented(0x227b7b0);
}

// XP2 pending 0x227b910
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartEra">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b910: jmp    1e2edf0 <std::__1::__vector_base<GameCore::Definition::StartEra const*, std::__1::allocator<GameCore::Definition::StartEra const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227b910);
}

// XP2 pending 0x2291ab0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartEra">>::push_back(const GameCore::Definition::StartEra * ref) {
    /* XP2 assembly
    0x2291ab0: push   rax
    0x2291ab1: mov    QWORD PTR [rsp],rsi
    0x2291ab5: mov    rax,QWORD PTR [rdi+0x8]
    0x2291ab9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2291abd: jae    2291acd
    0x2291abf: mov    rcx,QWORD PTR [rsp]
    0x2291ac3: mov    QWORD PTR [rax],rcx
    0x2291ac6: add    QWORD PTR [rdi+0x8],0x8
    0x2291acb: pop    rax
    0x2291acc: ret
    0x2291acd: mov    rsi,rsp
    0x2291ad0: call   1e05d70 <void std::__1::vector<GameCore::Definition::StartEra const*, std::__1::allocator<GameCore::Definition::StartEra const*> >::__emplace_back_slow_path<GameCore::Definition::StartEra const*>(GameCore::Definition::StartEra const*&&)@plt>
    0x2291ad5: pop    rax
    0x2291ad6: ret
    */
    xp2::unimplemented(0x2291ab0);
}

// XP2 pending 0x2291d40
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartEra">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartEra">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartEra">> && rhs) {
    /* XP2 assembly
    0x2291d40: push   rbx
    0x2291d41: mov    rbx,rdi
    0x2291d44: cmp    rbx,rsi
    0x2291d47: je     2291d51
    0x2291d49: mov    rdi,rbx
    0x2291d4c: call   1eaf810 <std::__1::vector<GameCore::Definition::StartEra const*, std::__1::allocator<GameCore::Definition::StartEra const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartEra const*, std::__1::allocator<GameCore::Definition::StartEra const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2291d51: mov    rax,rbx
    0x2291d54: pop    rbx
    0x2291d55: ret
    */
    xp2::unimplemented(0x2291d40);
}

// XP2 pending 0x227b7a0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b7a0: xorps  xmm0,xmm0
    0x227b7a3: movups XMMWORD PTR [rdi],xmm0
    0x227b7a6: mov    QWORD PTR [rdi+0x10],0x0
    0x227b7ae: ret
    */
    xp2::unimplemented(0x227b7a0);
}

// XP2 pending 0x227b920
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b920: jmp    1f47200 <std::__1::__vector_base<GameCore::Definition::StartingBoostedCivic const*, std::__1::allocator<GameCore::Definition::StartingBoostedCivic const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227b920);
}

// XP2 pending 0x2291700
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">>::push_back(const GameCore::Definition::StartingBoostedCivic * ref) {
    /* XP2 assembly
    0x2291700: push   rax
    0x2291701: mov    QWORD PTR [rsp],rsi
    0x2291705: mov    rax,QWORD PTR [rdi+0x8]
    0x2291709: cmp    rax,QWORD PTR [rdi+0x10]
    0x229170d: jae    229171d
    0x229170f: mov    rcx,QWORD PTR [rsp]
    0x2291713: mov    QWORD PTR [rax],rcx
    0x2291716: add    QWORD PTR [rdi+0x8],0x8
    0x229171b: pop    rax
    0x229171c: ret
    0x229171d: mov    rsi,rsp
    0x2291720: call   1e0fda0 <void std::__1::vector<GameCore::Definition::StartingBoostedCivic const*, std::__1::allocator<GameCore::Definition::StartingBoostedCivic const*> >::__emplace_back_slow_path<GameCore::Definition::StartingBoostedCivic const*>(GameCore::Definition::StartingBoostedCivic const*&&)@plt>
    0x2291725: pop    rax
    0x2291726: ret
    */
    xp2::unimplemented(0x2291700);
}

// XP2 pending 0x2291990
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">> && rhs) {
    /* XP2 assembly
    0x2291990: push   rbx
    0x2291991: mov    rbx,rdi
    0x2291994: cmp    rbx,rsi
    0x2291997: je     22919a1
    0x2291999: mov    rdi,rbx
    0x229199c: call   1efdfb0 <std::__1::vector<GameCore::Definition::StartingBoostedCivic const*, std::__1::allocator<GameCore::Definition::StartingBoostedCivic const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartingBoostedCivic const*, std::__1::allocator<GameCore::Definition::StartingBoostedCivic const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22919a1: mov    rax,rbx
    0x22919a4: pop    rbx
    0x22919a5: ret
    */
    xp2::unimplemented(0x2291990);
}

// XP2 pending 0x2b2c520
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">>::begin() const {
    /* XP2 assembly
    0x2b2c520: mov    rax,QWORD PTR [rdi]
    0x2b2c523: ret
    */
    xp2::unimplemented(0x2b2c520);
}

// XP2 pending 0x2b2c530
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedCivic">>::end() const {
    /* XP2 assembly
    0x2b2c530: mov    rax,QWORD PTR [rdi+0x8]
    0x2b2c534: ret
    */
    xp2::unimplemented(0x2b2c530);
}

// XP2 pending 0x227b7d0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b7d0: xorps  xmm0,xmm0
    0x227b7d3: movups XMMWORD PTR [rdi],xmm0
    0x227b7d6: mov    QWORD PTR [rdi+0x10],0x0
    0x227b7de: ret
    */
    xp2::unimplemented(0x227b7d0);
}

// XP2 pending 0x227b8f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b8f0: jmp    1e0b820 <std::__1::__vector_base<GameCore::Definition::StartingBoostedTechnology const*, std::__1::allocator<GameCore::Definition::StartingBoostedTechnology const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227b8f0);
}

// XP2 pending 0x22921b0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">>::push_back(const GameCore::Definition::StartingBoostedTechnology * ref) {
    /* XP2 assembly
    0x22921b0: push   rax
    0x22921b1: mov    QWORD PTR [rsp],rsi
    0x22921b5: mov    rax,QWORD PTR [rdi+0x8]
    0x22921b9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22921bd: jae    22921cd
    0x22921bf: mov    rcx,QWORD PTR [rsp]
    0x22921c3: mov    QWORD PTR [rax],rcx
    0x22921c6: add    QWORD PTR [rdi+0x8],0x8
    0x22921cb: pop    rax
    0x22921cc: ret
    0x22921cd: mov    rsi,rsp
    0x22921d0: call   1f0e3a0 <void std::__1::vector<GameCore::Definition::StartingBoostedTechnology const*, std::__1::allocator<GameCore::Definition::StartingBoostedTechnology const*> >::__emplace_back_slow_path<GameCore::Definition::StartingBoostedTechnology const*>(GameCore::Definition::StartingBoostedTechnology const*&&)@plt>
    0x22921d5: pop    rax
    0x22921d6: ret
    */
    xp2::unimplemented(0x22921b0);
}

// XP2 pending 0x2292440
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">> && rhs) {
    /* XP2 assembly
    0x2292440: push   rbx
    0x2292441: mov    rbx,rdi
    0x2292444: cmp    rbx,rsi
    0x2292447: je     2292451
    0x2292449: mov    rdi,rbx
    0x229244c: call   1e16260 <std::__1::vector<GameCore::Definition::StartingBoostedTechnology const*, std::__1::allocator<GameCore::Definition::StartingBoostedTechnology const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartingBoostedTechnology const*, std::__1::allocator<GameCore::Definition::StartingBoostedTechnology const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2292451: mov    rax,rbx
    0x2292454: pop    rbx
    0x2292455: ret
    */
    xp2::unimplemented(0x2292440);
}

// XP2 pending 0x2b2c560
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">>::begin() const {
    /* XP2 assembly
    0x2b2c560: mov    rax,QWORD PTR [rdi]
    0x2b2c563: ret
    */
    xp2::unimplemented(0x2b2c560);
}

// XP2 pending 0x2b2c570
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBoostedTechnology">>::end() const {
    /* XP2 assembly
    0x2b2c570: mov    rax,QWORD PTR [rdi+0x8]
    0x2b2c574: ret
    */
    xp2::unimplemented(0x2b2c570);
}

// XP2 pending 0x2278f10
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBuilding">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278f10: xorps  xmm0,xmm0
    0x2278f13: movups XMMWORD PTR [rdi],xmm0
    0x2278f16: mov    QWORD PTR [rdi+0x10],0x0
    0x2278f1e: ret
    */
    xp2::unimplemented(0x2278f10);
}

// XP2 pending 0x2279190
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBuilding">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279190: jmp    1f33980 <std::__1::__vector_base<GameCore::Definition::StartingBuilding const*, std::__1::allocator<GameCore::Definition::StartingBuilding const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279190);
}

// XP2 pending 0x2285fd0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBuilding">>::push_back(const GameCore::Definition::StartingBuilding * ref) {
    /* XP2 assembly
    0x2285fd0: push   rax
    0x2285fd1: mov    QWORD PTR [rsp],rsi
    0x2285fd5: mov    rax,QWORD PTR [rdi+0x8]
    0x2285fd9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2285fdd: jae    2285fed
    0x2285fdf: mov    rcx,QWORD PTR [rsp]
    0x2285fe3: mov    QWORD PTR [rax],rcx
    0x2285fe6: add    QWORD PTR [rdi+0x8],0x8
    0x2285feb: pop    rax
    0x2285fec: ret
    0x2285fed: mov    rsi,rsp
    0x2285ff0: call   1ea3680 <void std::__1::vector<GameCore::Definition::StartingBuilding const*, std::__1::allocator<GameCore::Definition::StartingBuilding const*> >::__emplace_back_slow_path<GameCore::Definition::StartingBuilding const*>(GameCore::Definition::StartingBuilding const*&&)@plt>
    0x2285ff5: pop    rax
    0x2285ff6: ret
    */
    xp2::unimplemented(0x2285fd0);
}

// XP2 pending 0x2286260
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBuilding">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBuilding">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBuilding">> && rhs) {
    /* XP2 assembly
    0x2286260: push   rbx
    0x2286261: mov    rbx,rdi
    0x2286264: cmp    rbx,rsi
    0x2286267: je     2286271
    0x2286269: mov    rdi,rbx
    0x228626c: call   1f19f60 <std::__1::vector<GameCore::Definition::StartingBuilding const*, std::__1::allocator<GameCore::Definition::StartingBuilding const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartingBuilding const*, std::__1::allocator<GameCore::Definition::StartingBuilding const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2286271: mov    rax,rbx
    0x2286274: pop    rbx
    0x2286275: ret
    */
    xp2::unimplemented(0x2286260);
}

// XP2 pending 0x2b2c650
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBuilding">>::begin() const {
    /* XP2 assembly
    0x2b2c650: mov    rax,QWORD PTR [rdi]
    0x2b2c653: ret
    */
    xp2::unimplemented(0x2b2c650);
}

// XP2 pending 0x2b2c660
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingBuilding">>::end() const {
    /* XP2 assembly
    0x2b2c660: mov    rax,QWORD PTR [rdi+0x8]
    0x2b2c664: ret
    */
    xp2::unimplemented(0x2b2c660);
}

// XP2 pending 0x2279ae0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingCivic">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279ae0: jmp    1e3fe40 <std::__1::__vector_base<GameCore::Definition::StartingCivic const*, std::__1::allocator<GameCore::Definition::StartingCivic const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279ae0);
}

// XP2 pending 0x22892a0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingCivic">>::push_back(const GameCore::Definition::StartingCivic * ref) {
    /* XP2 assembly
    0x22892a0: push   rax
    0x22892a1: mov    QWORD PTR [rsp],rsi
    0x22892a5: mov    rax,QWORD PTR [rdi+0x8]
    0x22892a9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22892ad: jae    22892bd
    0x22892af: mov    rcx,QWORD PTR [rsp]
    0x22892b3: mov    QWORD PTR [rax],rcx
    0x22892b6: add    QWORD PTR [rdi+0x8],0x8
    0x22892bb: pop    rax
    0x22892bc: ret
    0x22892bd: mov    rsi,rsp
    0x22892c0: call   1f81a20 <void std::__1::vector<GameCore::Definition::StartingCivic const*, std::__1::allocator<GameCore::Definition::StartingCivic const*> >::__emplace_back_slow_path<GameCore::Definition::StartingCivic const*>(GameCore::Definition::StartingCivic const*&&)@plt>
    0x22892c5: pop    rax
    0x22892c6: ret
    */
    xp2::unimplemented(0x22892a0);
}

// XP2 pending 0x2289530
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingCivic">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingCivic">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingCivic">> && rhs) {
    /* XP2 assembly
    0x2289530: push   rbx
    0x2289531: mov    rbx,rdi
    0x2289534: cmp    rbx,rsi
    0x2289537: je     2289541
    0x2289539: mov    rdi,rbx
    0x228953c: call   1e01710 <std::__1::vector<GameCore::Definition::StartingCivic const*, std::__1::allocator<GameCore::Definition::StartingCivic const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartingCivic const*, std::__1::allocator<GameCore::Definition::StartingCivic const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2289541: mov    rax,rbx
    0x2289544: pop    rbx
    0x2289545: ret
    */
    xp2::unimplemented(0x2289530);
}

// XP2 pending 0x2b2c4d0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingCivic">>::begin() const {
    /* XP2 assembly
    0x2b2c4d0: mov    rax,QWORD PTR [rdi]
    0x2b2c4d3: ret
    */
    xp2::unimplemented(0x2b2c4d0);
}

// XP2 pending 0x2b2c4e0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingCivic">>::end() const {
    /* XP2 assembly
    0x2b2c4e0: mov    rax,QWORD PTR [rdi+0x8]
    0x2b2c4e4: ret
    */
    xp2::unimplemented(0x2b2c4e0);
}

// XP2 pending 0x227b7c0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingGovernment">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b7c0: xorps  xmm0,xmm0
    0x227b7c3: movups XMMWORD PTR [rdi],xmm0
    0x227b7c6: mov    QWORD PTR [rdi+0x10],0x0
    0x227b7ce: ret
    */
    xp2::unimplemented(0x227b7c0);
}

// XP2 pending 0x227b900
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingGovernment">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b900: jmp    1ec1ec0 <std::__1::__vector_base<GameCore::Definition::StartingGovernment const*, std::__1::allocator<GameCore::Definition::StartingGovernment const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227b900);
}

// XP2 pending 0x2291e30
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingGovernment">>::push_back(const GameCore::Definition::StartingGovernment * ref) {
    /* XP2 assembly
    0x2291e30: push   rax
    0x2291e31: mov    QWORD PTR [rsp],rsi
    0x2291e35: mov    rax,QWORD PTR [rdi+0x8]
    0x2291e39: cmp    rax,QWORD PTR [rdi+0x10]
    0x2291e3d: jae    2291e4d
    0x2291e3f: mov    rcx,QWORD PTR [rsp]
    0x2291e43: mov    QWORD PTR [rax],rcx
    0x2291e46: add    QWORD PTR [rdi+0x8],0x8
    0x2291e4b: pop    rax
    0x2291e4c: ret
    0x2291e4d: mov    rsi,rsp
    0x2291e50: call   1ed0740 <void std::__1::vector<GameCore::Definition::StartingGovernment const*, std::__1::allocator<GameCore::Definition::StartingGovernment const*> >::__emplace_back_slow_path<GameCore::Definition::StartingGovernment const*>(GameCore::Definition::StartingGovernment const*&&)@plt>
    0x2291e55: pop    rax
    0x2291e56: ret
    */
    xp2::unimplemented(0x2291e30);
}

// XP2 pending 0x22920c0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingGovernment">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingGovernment">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingGovernment">> && rhs) {
    /* XP2 assembly
    0x22920c0: push   rbx
    0x22920c1: mov    rbx,rdi
    0x22920c4: cmp    rbx,rsi
    0x22920c7: je     22920d1
    0x22920c9: mov    rdi,rbx
    0x22920cc: call   1e53580 <std::__1::vector<GameCore::Definition::StartingGovernment const*, std::__1::allocator<GameCore::Definition::StartingGovernment const*> >::__move_assign(std::__1::vector<GameCore::Definition::StartingGovernment const*, std::__1::allocator<GameCore::Definition::StartingGovernment const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22920d1: mov    rax,rbx
    0x22920d4: pop    rbx
    0x22920d5: ret
    */
    xp2::unimplemented(0x22920c0);
}

// XP2 pending 0x2b2c480
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingGovernment">>::begin() const {
    /* XP2 assembly
    0x2b2c480: mov    rax,QWORD PTR [rdi]
    0x2b2c483: ret
    */
    xp2::unimplemented(0x2b2c480);
}

// XP2 pending 0x2b2c490
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StartingGovernment">>::end() const {
    /* XP2 assembly
    0x2b2c490: mov    rax,QWORD PTR [rdi+0x8]
    0x2b2c494: ret
    */
    xp2::unimplemented(0x2b2c490);
}

// XP2 pending 0x21dd480
uint32_t DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::GetCount() const {
    /* XP2 assembly
    0x21dd480: mov    rax,QWORD PTR [rdi+0x8]
    0x21dd484: sub    rax,QWORD PTR [rdi]
    0x21dd487: shr    rax,0x3
    0x21dd48b: ret
    */
    xp2::unimplemented(0x21dd480);
}

// XP2 pending 0x21dd490
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::begin() const {
    /* XP2 assembly
    0x21dd490: mov    rax,QWORD PTR [rdi]
    0x21dd493: ret
    */
    xp2::unimplemented(0x21dd490);
}

// XP2 pending 0x21dd4a0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::end() const {
    /* XP2 assembly
    0x21dd4a0: mov    rax,QWORD PTR [rdi+0x8]
    0x21dd4a4: ret
    */
    xp2::unimplemented(0x21dd4a0);
}

// XP2 pending 0x22807d0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22807d0: xorps  xmm0,xmm0
    0x22807d3: movups XMMWORD PTR [rdi],xmm0
    0x22807d6: mov    QWORD PTR [rdi+0x10],0x0
    0x22807de: ret
    */
    xp2::unimplemented(0x22807d0);
}

// XP2 pending 0x2280890
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280890: jmp    1fa9f20 <std::__1::__vector_base<GameCore::Definition::StrategyCondition const*, std::__1::allocator<GameCore::Definition::StrategyCondition const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2280890);
}

// XP2 pending 0x2321390
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::push_back(const GameCore::Definition::StrategyCondition * ref) {
    /* XP2 assembly
    0x2321390: push   rax
    0x2321391: mov    QWORD PTR [rsp],rsi
    0x2321395: mov    rax,QWORD PTR [rdi+0x8]
    0x2321399: cmp    rax,QWORD PTR [rdi+0x10]
    0x232139d: jae    23213ad
    0x232139f: mov    rcx,QWORD PTR [rsp]
    0x23213a3: mov    QWORD PTR [rax],rcx
    0x23213a6: add    QWORD PTR [rdi+0x8],0x8
    0x23213ab: pop    rax
    0x23213ac: ret
    0x23213ad: mov    rsi,rsp
    0x23213b0: call   1f19d00 <void std::__1::vector<GameCore::Definition::StrategyCondition const*, std::__1::allocator<GameCore::Definition::StrategyCondition const*> >::__emplace_back_slow_path<GameCore::Definition::StrategyCondition const*>(GameCore::Definition::StrategyCondition const*&&)@plt>
    0x23213b5: pop    rax
    0x23213b6: ret
    */
    xp2::unimplemented(0x2321390);
}

// XP2 pending 0x2321620
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StrategyCondition">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StrategyCondition">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::StrategyCondition">> && rhs) {
    /* XP2 assembly
    0x2321620: push   rbx
    0x2321621: mov    rbx,rdi
    0x2321624: cmp    rbx,rsi
    0x2321627: je     2321631
    0x2321629: mov    rdi,rbx
    0x232162c: call   1e4b5c0 <std::__1::vector<GameCore::Definition::StrategyCondition const*, std::__1::allocator<GameCore::Definition::StrategyCondition const*> >::__move_assign(std::__1::vector<GameCore::Definition::StrategyCondition const*, std::__1::allocator<GameCore::Definition::StrategyCondition const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2321631: mov    rax,rbx
    0x2321634: pop    rbx
    0x2321635: ret
    */
    xp2::unimplemented(0x2321620);
}

// XP2 pending 0x21dd5b0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">>::begin() const {
    /* XP2 assembly
    0x21dd5b0: mov    rax,QWORD PTR [rdi]
    0x21dd5b3: ret
    */
    xp2::unimplemented(0x21dd5b0);
}

// XP2 pending 0x21dd5c0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">>::end() const {
    /* XP2 assembly
    0x21dd5c0: mov    rax,QWORD PTR [rdi+0x8]
    0x21dd5c4: ret
    */
    xp2::unimplemented(0x21dd5c0);
}

// XP2 pending 0x22807e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22807e0: xorps  xmm0,xmm0
    0x22807e3: movups XMMWORD PTR [rdi],xmm0
    0x22807e6: mov    QWORD PTR [rdi+0x10],0x0
    0x22807ee: ret
    */
    xp2::unimplemented(0x22807e0);
}

// XP2 pending 0x2280880
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280880: jmp    1e8af20 <std::__1::__vector_base<GameCore::Definition::Strategy_Priority const*, std::__1::allocator<GameCore::Definition::Strategy_Priority const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2280880);
}

// XP2 pending 0x2321710
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">>::push_back(const GameCore::Definition::Strategy_Priority * ref) {
    /* XP2 assembly
    0x2321710: push   rax
    0x2321711: mov    QWORD PTR [rsp],rsi
    0x2321715: mov    rax,QWORD PTR [rdi+0x8]
    0x2321719: cmp    rax,QWORD PTR [rdi+0x10]
    0x232171d: jae    232172d
    0x232171f: mov    rcx,QWORD PTR [rsp]
    0x2321723: mov    QWORD PTR [rax],rcx
    0x2321726: add    QWORD PTR [rdi+0x8],0x8
    0x232172b: pop    rax
    0x232172c: ret
    0x232172d: mov    rsi,rsp
    0x2321730: call   1ee1c90 <void std::__1::vector<GameCore::Definition::Strategy_Priority const*, std::__1::allocator<GameCore::Definition::Strategy_Priority const*> >::__emplace_back_slow_path<GameCore::Definition::Strategy_Priority const*>(GameCore::Definition::Strategy_Priority const*&&)@plt>
    0x2321735: pop    rax
    0x2321736: ret
    */
    xp2::unimplemented(0x2321710);
}

// XP2 pending 0x23219a0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_Priority">> && rhs) {
    /* XP2 assembly
    0x23219a0: push   rbx
    0x23219a1: mov    rbx,rdi
    0x23219a4: cmp    rbx,rsi
    0x23219a7: je     23219b1
    0x23219a9: mov    rdi,rbx
    0x23219ac: call   1ef38b0 <std::__1::vector<GameCore::Definition::Strategy_Priority const*, std::__1::allocator<GameCore::Definition::Strategy_Priority const*> >::__move_assign(std::__1::vector<GameCore::Definition::Strategy_Priority const*, std::__1::allocator<GameCore::Definition::Strategy_Priority const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x23219b1: mov    rax,rbx
    0x23219b4: pop    rbx
    0x23219b5: ret
    */
    xp2::unimplemented(0x23219a0);
}

// XP2 pending 0x21dd550
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">>::begin() const {
    /* XP2 assembly
    0x21dd550: mov    rax,QWORD PTR [rdi]
    0x21dd553: ret
    */
    xp2::unimplemented(0x21dd550);
}

// XP2 pending 0x21dd560
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">>::end() const {
    /* XP2 assembly
    0x21dd560: mov    rax,QWORD PTR [rdi+0x8]
    0x21dd564: ret
    */
    xp2::unimplemented(0x21dd560);
}

// XP2 pending 0x22807f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22807f0: xorps  xmm0,xmm0
    0x22807f3: movups XMMWORD PTR [rdi],xmm0
    0x22807f6: mov    QWORD PTR [rdi+0x10],0x0
    0x22807fe: ret
    */
    xp2::unimplemented(0x22807f0);
}

// XP2 pending 0x2280870
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280870: jmp    1efe7f0 <std::__1::__vector_base<GameCore::Definition::Strategy_YieldPriority const*, std::__1::allocator<GameCore::Definition::Strategy_YieldPriority const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2280870);
}

// XP2 pending 0x2321b20
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">>::push_back(const GameCore::Definition::Strategy_YieldPriority * ref) {
    /* XP2 assembly
    0x2321b20: push   rax
    0x2321b21: mov    QWORD PTR [rsp],rsi
    0x2321b25: mov    rax,QWORD PTR [rdi+0x8]
    0x2321b29: cmp    rax,QWORD PTR [rdi+0x10]
    0x2321b2d: jae    2321b3d
    0x2321b2f: mov    rcx,QWORD PTR [rsp]
    0x2321b33: mov    QWORD PTR [rax],rcx
    0x2321b36: add    QWORD PTR [rdi+0x8],0x8
    0x2321b3b: pop    rax
    0x2321b3c: ret
    0x2321b3d: mov    rsi,rsp
    0x2321b40: call   1e84d50 <void std::__1::vector<GameCore::Definition::Strategy_YieldPriority const*, std::__1::allocator<GameCore::Definition::Strategy_YieldPriority const*> >::__emplace_back_slow_path<GameCore::Definition::Strategy_YieldPriority const*>(GameCore::Definition::Strategy_YieldPriority const*&&)@plt>
    0x2321b45: pop    rax
    0x2321b46: ret
    */
    xp2::unimplemented(0x2321b20);
}

// XP2 pending 0x2321db0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Strategy_YieldPriority">> && rhs) {
    /* XP2 assembly
    0x2321db0: push   rbx
    0x2321db1: mov    rbx,rdi
    0x2321db4: cmp    rbx,rsi
    0x2321db7: je     2321dc1
    0x2321db9: mov    rdi,rbx
    0x2321dbc: call   1e78410 <std::__1::vector<GameCore::Definition::Strategy_YieldPriority const*, std::__1::allocator<GameCore::Definition::Strategy_YieldPriority const*> >::__move_assign(std::__1::vector<GameCore::Definition::Strategy_YieldPriority const*, std::__1::allocator<GameCore::Definition::Strategy_YieldPriority const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2321dc1: mov    rax,rbx
    0x2321dc4: pop    rbx
    0x2321dc5: ret
    */
    xp2::unimplemented(0x2321db0);
}

// XP2 pending 0x20dfce0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Technology">>::begin() const {
    /* XP2 assembly
    0x20dfce0: mov    rax,QWORD PTR [rdi]
    0x20dfce3: ret
    */
    xp2::unimplemented(0x20dfce0);
}

// XP2 pending 0x20dfcf0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Technology">>::end() const {
    /* XP2 assembly
    0x20dfcf0: mov    rax,QWORD PTR [rdi+0x8]
    0x20dfcf4: ret
    */
    xp2::unimplemented(0x20dfcf0);
}

// XP2 pending 0x227b7e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Technology">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b7e0: xorps  xmm0,xmm0
    0x227b7e3: movups XMMWORD PTR [rdi],xmm0
    0x227b7e6: mov    QWORD PTR [rdi+0x10],0x0
    0x227b7ee: ret
    */
    xp2::unimplemented(0x227b7e0);
}

// XP2 pending 0x227b8e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Technology">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x227b8e0: jmp    1ee7710 <std::__1::__vector_base<GameCore::Definition::Technology const*, std::__1::allocator<GameCore::Definition::Technology const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x227b8e0);
}

// XP2 pending 0x22924e0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Technology">>::push_back(const GameCore::Definition::Technology * ref) {
    /* XP2 assembly
    0x22924e0: push   rax
    0x22924e1: mov    QWORD PTR [rsp],rsi
    0x22924e5: mov    rax,QWORD PTR [rdi+0x8]
    0x22924e9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22924ed: jae    22924fd
    0x22924ef: mov    rcx,QWORD PTR [rsp]
    0x22924f3: mov    QWORD PTR [rax],rcx
    0x22924f6: add    QWORD PTR [rdi+0x8],0x8
    0x22924fb: pop    rax
    0x22924fc: ret
    0x22924fd: mov    rsi,rsp
    0x2292500: call   1f30560 <void std::__1::vector<GameCore::Definition::Technology const*, std::__1::allocator<GameCore::Definition::Technology const*> >::__emplace_back_slow_path<GameCore::Definition::Technology const*>(GameCore::Definition::Technology const*&&)@plt>
    0x2292505: pop    rax
    0x2292506: ret
    */
    xp2::unimplemented(0x22924e0);
}

// XP2 pending 0x2292760
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Technology">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Technology">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Technology">> && rhs) {
    /* XP2 assembly
    0x2292760: push   rbx
    0x2292761: mov    rbx,rdi
    0x2292764: cmp    rbx,rsi
    0x2292767: je     2292771
    0x2292769: mov    rdi,rbx
    0x229276c: call   1e327a0 <std::__1::vector<GameCore::Definition::Technology const*, std::__1::allocator<GameCore::Definition::Technology const*> >::__move_assign(std::__1::vector<GameCore::Definition::Technology const*, std::__1::allocator<GameCore::Definition::Technology const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2292771: mov    rax,rbx
    0x2292774: pop    rbx
    0x2292775: ret
    */
    xp2::unimplemented(0x2292760);
}

// XP2 pending 0x2280b80
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280b80: jmp    1e241d0 <std::__1::__vector_base<GameCore::Definition::TechnologyPrereq const*, std::__1::allocator<GameCore::Definition::TechnologyPrereq const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2280b80);
}

// XP2 pending 0x2322400
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">>::push_back(const GameCore::Definition::TechnologyPrereq * ref) {
    /* XP2 assembly
    0x2322400: push   rax
    0x2322401: mov    QWORD PTR [rsp],rsi
    0x2322405: mov    rax,QWORD PTR [rdi+0x8]
    0x2322409: cmp    rax,QWORD PTR [rdi+0x10]
    0x232240d: jae    232241d
    0x232240f: mov    rcx,QWORD PTR [rsp]
    0x2322413: mov    QWORD PTR [rax],rcx
    0x2322416: add    QWORD PTR [rdi+0x8],0x8
    0x232241b: pop    rax
    0x232241c: ret
    0x232241d: mov    rsi,rsp
    0x2322420: call   1f94e70 <void std::__1::vector<GameCore::Definition::TechnologyPrereq const*, std::__1::allocator<GameCore::Definition::TechnologyPrereq const*> >::__emplace_back_slow_path<GameCore::Definition::TechnologyPrereq const*>(GameCore::Definition::TechnologyPrereq const*&&)@plt>
    0x2322425: pop    rax
    0x2322426: ret
    */
    xp2::unimplemented(0x2322400);
}

// XP2 pending 0x2322690
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">> && rhs) {
    /* XP2 assembly
    0x2322690: push   rbx
    0x2322691: mov    rbx,rdi
    0x2322694: cmp    rbx,rsi
    0x2322697: je     23226a1
    0x2322699: mov    rdi,rbx
    0x232269c: call   1ec5320 <std::__1::vector<GameCore::Definition::TechnologyPrereq const*, std::__1::allocator<GameCore::Definition::TechnologyPrereq const*> >::__move_assign(std::__1::vector<GameCore::Definition::TechnologyPrereq const*, std::__1::allocator<GameCore::Definition::TechnologyPrereq const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x23226a1: mov    rax,rbx
    0x23226a4: pop    rbx
    0x23226a5: ret
    */
    xp2::unimplemented(0x2322690);
}

// XP2 pending 0x252ad30
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">>::begin() const {
    /* XP2 assembly
    0x252ad30: mov    rax,QWORD PTR [rdi]
    0x252ad33: ret
    */
    xp2::unimplemented(0x252ad30);
}

// XP2 pending 0x252ad40
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TechnologyPrereq">>::end() const {
    /* XP2 assembly
    0x252ad40: mov    rax,QWORD PTR [rdi+0x8]
    0x252ad44: ret
    */
    xp2::unimplemented(0x252ad40);
}

// XP2 pending 0x2278f30
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Terrain">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278f30: xorps  xmm0,xmm0
    0x2278f33: movups XMMWORD PTR [rdi],xmm0
    0x2278f36: mov    QWORD PTR [rdi+0x10],0x0
    0x2278f3e: ret
    */
    xp2::unimplemented(0x2278f30);
}

// XP2 pending 0x2279160
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Terrain">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279160: jmp    1f33d70 <std::__1::__vector_base<GameCore::Definition::Terrain const*, std::__1::allocator<GameCore::Definition::Terrain const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279160);
}

// XP2 pending 0x2286680
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Terrain">>::push_back(const GameCore::Definition::Terrain * ref) {
    /* XP2 assembly
    0x2286680: push   rax
    0x2286681: mov    QWORD PTR [rsp],rsi
    0x2286685: mov    rax,QWORD PTR [rdi+0x8]
    0x2286689: cmp    rax,QWORD PTR [rdi+0x10]
    0x228668d: jae    228669d
    0x228668f: mov    rcx,QWORD PTR [rsp]
    0x2286693: mov    QWORD PTR [rax],rcx
    0x2286696: add    QWORD PTR [rdi+0x8],0x8
    0x228669b: pop    rax
    0x228669c: ret
    0x228669d: mov    rsi,rsp
    0x22866a0: call   1f1e990 <void std::__1::vector<GameCore::Definition::Terrain const*, std::__1::allocator<GameCore::Definition::Terrain const*> >::__emplace_back_slow_path<GameCore::Definition::Terrain const*>(GameCore::Definition::Terrain const*&&)@plt>
    0x22866a5: pop    rax
    0x22866a6: ret
    */
    xp2::unimplemented(0x2286680);
}

// XP2 pending 0x2286900
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Terrain">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Terrain">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Terrain">> && rhs) {
    /* XP2 assembly
    0x2286900: push   rbx
    0x2286901: mov    rbx,rdi
    0x2286904: cmp    rbx,rsi
    0x2286907: je     2286911
    0x2286909: mov    rdi,rbx
    0x228690c: call   1f73270 <std::__1::vector<GameCore::Definition::Terrain const*, std::__1::allocator<GameCore::Definition::Terrain const*> >::__move_assign(std::__1::vector<GameCore::Definition::Terrain const*, std::__1::allocator<GameCore::Definition::Terrain const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2286911: mov    rax,rbx
    0x2286914: pop    rbx
    0x2286915: ret
    */
    xp2::unimplemented(0x2286900);
}

// XP2 pending 0x2d19c50
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Terrain">>::begin() const {
    /* XP2 assembly
    0x2d19c50: mov    rax,QWORD PTR [rdi]
    0x2d19c53: ret
    */
    xp2::unimplemented(0x2d19c50);
}

// XP2 pending 0x2d19c60
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Terrain">>::end() const {
    /* XP2 assembly
    0x2d19c60: mov    rax,QWORD PTR [rdi+0x8]
    0x2d19c64: ret
    */
    xp2::unimplemented(0x2d19c60);
}

// XP2 pending 0x2280ce0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TerrainClass">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280ce0: xorps  xmm0,xmm0
    0x2280ce3: movups XMMWORD PTR [rdi],xmm0
    0x2280ce6: mov    QWORD PTR [rdi+0x10],0x0
    0x2280cee: ret
    */
    xp2::unimplemented(0x2280ce0);
}

// XP2 pending 0x2280da0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TerrainClass">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280da0: jmp    1f62420 <std::__1::__vector_base<GameCore::Definition::TerrainClass const*, std::__1::allocator<GameCore::Definition::TerrainClass const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2280da0);
}

// XP2 pending 0x2322c50
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TerrainClass">>::push_back(const GameCore::Definition::TerrainClass * ref) {
    /* XP2 assembly
    0x2322c50: push   rax
    0x2322c51: mov    QWORD PTR [rsp],rsi
    0x2322c55: mov    rax,QWORD PTR [rdi+0x8]
    0x2322c59: cmp    rax,QWORD PTR [rdi+0x10]
    0x2322c5d: jae    2322c6d
    0x2322c5f: mov    rcx,QWORD PTR [rsp]
    0x2322c63: mov    QWORD PTR [rax],rcx
    0x2322c66: add    QWORD PTR [rdi+0x8],0x8
    0x2322c6b: pop    rax
    0x2322c6c: ret
    0x2322c6d: mov    rsi,rsp
    0x2322c70: call   1f746d0 <void std::__1::vector<GameCore::Definition::TerrainClass const*, std::__1::allocator<GameCore::Definition::TerrainClass const*> >::__emplace_back_slow_path<GameCore::Definition::TerrainClass const*>(GameCore::Definition::TerrainClass const*&&)@plt>
    0x2322c75: pop    rax
    0x2322c76: ret
    */
    xp2::unimplemented(0x2322c50);
}

// XP2 pending 0x2322ee0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TerrainClass">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TerrainClass">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TerrainClass">> && rhs) {
    /* XP2 assembly
    0x2322ee0: push   rbx
    0x2322ee1: mov    rbx,rdi
    0x2322ee4: cmp    rbx,rsi
    0x2322ee7: je     2322ef1
    0x2322ee9: mov    rdi,rbx
    0x2322eec: call   1f1b4b0 <std::__1::vector<GameCore::Definition::TerrainClass const*, std::__1::allocator<GameCore::Definition::TerrainClass const*> >::__move_assign(std::__1::vector<GameCore::Definition::TerrainClass const*, std::__1::allocator<GameCore::Definition::TerrainClass const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2322ef1: mov    rax,rbx
    0x2322ef4: pop    rbx
    0x2322ef5: ret
    */
    xp2::unimplemented(0x2322ee0);
}

// XP2 pending 0x2427280
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TerrainClass">>::begin() const {
    /* XP2 assembly
    0x2427280: mov    rax,QWORD PTR [rdi]
    0x2427283: ret
    */
    xp2::unimplemented(0x2427280);
}

// XP2 pending 0x2427290
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TerrainClass">>::end() const {
    /* XP2 assembly
    0x2427290: mov    rax,QWORD PTR [rdi+0x8]
    0x2427294: ret
    */
    xp2::unimplemented(0x2427290);
}

// XP2 pending 0x2281e50
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281e50: xorps  xmm0,xmm0
    0x2281e53: movups XMMWORD PTR [rdi],xmm0
    0x2281e56: mov    QWORD PTR [rdi+0x10],0x0
    0x2281e5e: ret
    */
    xp2::unimplemented(0x2281e50);
}

// XP2 pending 0x2281ee0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281ee0: jmp    1f3e9e0 <std::__1::__vector_base<GameCore::Definition::Terrain_YieldChange const*, std::__1::allocator<GameCore::Definition::Terrain_YieldChange const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2281ee0);
}

// XP2 pending 0x2325900
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">>::push_back(const GameCore::Definition::Terrain_YieldChange * ref) {
    /* XP2 assembly
    0x2325900: push   rax
    0x2325901: mov    QWORD PTR [rsp],rsi
    0x2325905: mov    rax,QWORD PTR [rdi+0x8]
    0x2325909: cmp    rax,QWORD PTR [rdi+0x10]
    0x232590d: jae    232591d
    0x232590f: mov    rcx,QWORD PTR [rsp]
    0x2325913: mov    QWORD PTR [rax],rcx
    0x2325916: add    QWORD PTR [rdi+0x8],0x8
    0x232591b: pop    rax
    0x232591c: ret
    0x232591d: mov    rsi,rsp
    0x2325920: call   1e357c0 <void std::__1::vector<GameCore::Definition::Terrain_YieldChange const*, std::__1::allocator<GameCore::Definition::Terrain_YieldChange const*> >::__emplace_back_slow_path<GameCore::Definition::Terrain_YieldChange const*>(GameCore::Definition::Terrain_YieldChange const*&&)@plt>
    0x2325925: pop    rax
    0x2325926: ret
    */
    xp2::unimplemented(0x2325900);
}

// XP2 pending 0x2325b80
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Terrain_YieldChange">> && rhs) {
    /* XP2 assembly
    0x2325b80: push   rbx
    0x2325b81: mov    rbx,rdi
    0x2325b84: cmp    rbx,rsi
    0x2325b87: je     2325b91
    0x2325b89: mov    rdi,rbx
    0x2325b8c: call   1e79ac0 <std::__1::vector<GameCore::Definition::Terrain_YieldChange const*, std::__1::allocator<GameCore::Definition::Terrain_YieldChange const*> >::__move_assign(std::__1::vector<GameCore::Definition::Terrain_YieldChange const*, std::__1::allocator<GameCore::Definition::Terrain_YieldChange const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2325b91: mov    rax,rbx
    0x2325b94: pop    rbx
    0x2325b95: ret
    */
    xp2::unimplemented(0x2325b80);
}

// XP2 pending 0x2278170
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Trait">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278170: xorps  xmm0,xmm0
    0x2278173: movups XMMWORD PTR [rdi],xmm0
    0x2278176: mov    QWORD PTR [rdi+0x10],0x0
    0x227817e: ret
    */
    xp2::unimplemented(0x2278170);
}

// XP2 pending 0x2278210
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Trait">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278210: jmp    1e1e340 <std::__1::__vector_base<GameCore::Definition::Trait const*, std::__1::allocator<GameCore::Definition::Trait const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2278210);
}

// XP2 pending 0x22829c0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Trait">>::push_back(const GameCore::Definition::Trait * ref) {
    /* XP2 assembly
    0x22829c0: push   rax
    0x22829c1: mov    QWORD PTR [rsp],rsi
    0x22829c5: mov    rax,QWORD PTR [rdi+0x8]
    0x22829c9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22829cd: jae    22829dd
    0x22829cf: mov    rcx,QWORD PTR [rsp]
    0x22829d3: mov    QWORD PTR [rax],rcx
    0x22829d6: add    QWORD PTR [rdi+0x8],0x8
    0x22829db: pop    rax
    0x22829dc: ret
    0x22829dd: mov    rsi,rsp
    0x22829e0: call   1ef4080 <void std::__1::vector<GameCore::Definition::Trait const*, std::__1::allocator<GameCore::Definition::Trait const*> >::__emplace_back_slow_path<GameCore::Definition::Trait const*>(GameCore::Definition::Trait const*&&)@plt>
    0x22829e5: pop    rax
    0x22829e6: ret
    */
    xp2::unimplemented(0x22829c0);
}

// XP2 pending 0x2282c50
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Trait">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Trait">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Trait">> && rhs) {
    /* XP2 assembly
    0x2282c50: push   rbx
    0x2282c51: mov    rbx,rdi
    0x2282c54: cmp    rbx,rsi
    0x2282c57: je     2282c61
    0x2282c59: mov    rdi,rbx
    0x2282c5c: call   1e2d680 <std::__1::vector<GameCore::Definition::Trait const*, std::__1::allocator<GameCore::Definition::Trait const*> >::__move_assign(std::__1::vector<GameCore::Definition::Trait const*, std::__1::allocator<GameCore::Definition::Trait const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2282c61: mov    rax,rbx
    0x2282c64: pop    rbx
    0x2282c65: ret
    */
    xp2::unimplemented(0x2282c50);
}

// XP2 pending 0x2915660
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Trait">>::begin() const {
    /* XP2 assembly
    0x2915660: mov    rax,QWORD PTR [rdi]
    0x2915663: ret
    */
    xp2::unimplemented(0x2915660);
}

// XP2 pending 0x2915670
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Trait">>::end() const {
    /* XP2 assembly
    0x2915670: mov    rax,QWORD PTR [rdi+0x8]
    0x2915674: ret
    */
    xp2::unimplemented(0x2915670);
}

// XP2 pending 0x2280ed0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TraitModifier">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280ed0: xorps  xmm0,xmm0
    0x2280ed3: movups XMMWORD PTR [rdi],xmm0
    0x2280ed6: mov    QWORD PTR [rdi+0x10],0x0
    0x2280ede: ret
    */
    xp2::unimplemented(0x2280ed0);
}

// XP2 pending 0x2280f40
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TraitModifier">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2280f40: jmp    1fb8150 <std::__1::__vector_base<GameCore::Definition::TraitModifier const*, std::__1::allocator<GameCore::Definition::TraitModifier const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2280f40);
}

// XP2 pending 0x2323360
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TraitModifier">>::push_back(const GameCore::Definition::TraitModifier * ref) {
    /* XP2 assembly
    0x2323360: push   rax
    0x2323361: mov    QWORD PTR [rsp],rsi
    0x2323365: mov    rax,QWORD PTR [rdi+0x8]
    0x2323369: cmp    rax,QWORD PTR [rdi+0x10]
    0x232336d: jae    232337d
    0x232336f: mov    rcx,QWORD PTR [rsp]
    0x2323373: mov    QWORD PTR [rax],rcx
    0x2323376: add    QWORD PTR [rdi+0x8],0x8
    0x232337b: pop    rax
    0x232337c: ret
    0x232337d: mov    rsi,rsp
    0x2323380: call   1ecf020 <void std::__1::vector<GameCore::Definition::TraitModifier const*, std::__1::allocator<GameCore::Definition::TraitModifier const*> >::__emplace_back_slow_path<GameCore::Definition::TraitModifier const*>(GameCore::Definition::TraitModifier const*&&)@plt>
    0x2323385: pop    rax
    0x2323386: ret
    */
    xp2::unimplemented(0x2323360);
}

// XP2 pending 0x23235f0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TraitModifier">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TraitModifier">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TraitModifier">> && rhs) {
    /* XP2 assembly
    0x23235f0: push   rbx
    0x23235f1: mov    rbx,rdi
    0x23235f4: cmp    rbx,rsi
    0x23235f7: je     2323601
    0x23235f9: mov    rdi,rbx
    0x23235fc: call   1e74600 <std::__1::vector<GameCore::Definition::TraitModifier const*, std::__1::allocator<GameCore::Definition::TraitModifier const*> >::__move_assign(std::__1::vector<GameCore::Definition::TraitModifier const*, std::__1::allocator<GameCore::Definition::TraitModifier const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2323601: mov    rax,rbx
    0x2323604: pop    rbx
    0x2323605: ret
    */
    xp2::unimplemented(0x23235f0);
}

// XP2 pending 0x2915690
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TraitModifier">>::begin() const {
    /* XP2 assembly
    0x2915690: mov    rax,QWORD PTR [rdi]
    0x2915693: ret
    */
    xp2::unimplemented(0x2915690);
}

// XP2 pending 0x29156a0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TraitModifier">>::end() const {
    /* XP2 assembly
    0x29156a0: mov    rax,QWORD PTR [rdi+0x8]
    0x29156a4: ret
    */
    xp2::unimplemented(0x29156a0);
}

// XP2 pending 0x2278b30
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TriggeredBehaviorTree">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278b30: xorps  xmm0,xmm0
    0x2278b33: movups XMMWORD PTR [rdi],xmm0
    0x2278b36: mov    QWORD PTR [rdi+0x10],0x0
    0x2278b3e: ret
    */
    xp2::unimplemented(0x2278b30);
}

// XP2 pending 0x2278b90
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TriggeredBehaviorTree">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2278b90: jmp    1e307a0 <std::__1::__vector_base<GameCore::Definition::TriggeredBehaviorTree const*, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2278b90);
}

// XP2 pending 0x2283d40
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TriggeredBehaviorTree">>::push_back(const GameCore::Definition::TriggeredBehaviorTree * ref) {
    /* XP2 assembly
    0x2283d40: push   rax
    0x2283d41: mov    QWORD PTR [rsp],rsi
    0x2283d45: mov    rax,QWORD PTR [rdi+0x8]
    0x2283d49: cmp    rax,QWORD PTR [rdi+0x10]
    0x2283d4d: jae    2283d5d
    0x2283d4f: mov    rcx,QWORD PTR [rsp]
    0x2283d53: mov    QWORD PTR [rax],rcx
    0x2283d56: add    QWORD PTR [rdi+0x8],0x8
    0x2283d5b: pop    rax
    0x2283d5c: ret
    0x2283d5d: mov    rsi,rsp
    0x2283d60: call   1fa2580 <void std::__1::vector<GameCore::Definition::TriggeredBehaviorTree const*, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree const*> >::__emplace_back_slow_path<GameCore::Definition::TriggeredBehaviorTree const*>(GameCore::Definition::TriggeredBehaviorTree const*&&)@plt>
    0x2283d65: pop    rax
    0x2283d66: ret
    */
    xp2::unimplemented(0x2283d40);
}

// XP2 pending 0x2283fc0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TriggeredBehaviorTree">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TriggeredBehaviorTree">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::TriggeredBehaviorTree">> && rhs) {
    /* XP2 assembly
    0x2283fc0: push   rbx
    0x2283fc1: mov    rbx,rdi
    0x2283fc4: cmp    rbx,rsi
    0x2283fc7: je     2283fd1
    0x2283fc9: mov    rdi,rbx
    0x2283fcc: call   1e46650 <std::__1::vector<GameCore::Definition::TriggeredBehaviorTree const*, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree const*> >::__move_assign(std::__1::vector<GameCore::Definition::TriggeredBehaviorTree const*, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2283fd1: mov    rax,rbx
    0x2283fd4: pop    rbx
    0x2283fd5: ret
    */
    xp2::unimplemented(0x2283fc0);
}

// XP2 pending 0x20dff20
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Unit">>::begin() const {
    /* XP2 assembly
    0x20dff20: mov    rax,QWORD PTR [rdi]
    0x20dff23: ret
    */
    xp2::unimplemented(0x20dff20);
}

// XP2 pending 0x20dff30
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Unit">>::end() const {
    /* XP2 assembly
    0x20dff30: mov    rax,QWORD PTR [rdi+0x8]
    0x20dff34: ret
    */
    xp2::unimplemented(0x20dff30);
}

// XP2 pending 0x2279180
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Unit">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2279180: jmp    1f50490 <std::__1::__vector_base<GameCore::Definition::Unit const*, std::__1::allocator<GameCore::Definition::Unit const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2279180);
}

// XP2 pending 0x2286330
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Unit">>::push_back(const GameCore::Definition::Unit * ref) {
    /* XP2 assembly
    0x2286330: push   rax
    0x2286331: mov    QWORD PTR [rsp],rsi
    0x2286335: mov    rax,QWORD PTR [rdi+0x8]
    0x2286339: cmp    rax,QWORD PTR [rdi+0x10]
    0x228633d: jae    228634d
    0x228633f: mov    rcx,QWORD PTR [rsp]
    0x2286343: mov    QWORD PTR [rax],rcx
    0x2286346: add    QWORD PTR [rdi+0x8],0x8
    0x228634b: pop    rax
    0x228634c: ret
    0x228634d: mov    rsi,rsp
    0x2286350: call   1e326f0 <void std::__1::vector<GameCore::Definition::Unit const*, std::__1::allocator<GameCore::Definition::Unit const*> >::__emplace_back_slow_path<GameCore::Definition::Unit const*>(GameCore::Definition::Unit const*&&)@plt>
    0x2286355: pop    rax
    0x2286356: ret
    */
    xp2::unimplemented(0x2286330);
}

// XP2 pending 0x22865b0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Unit">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Unit">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::Unit">> && rhs) {
    /* XP2 assembly
    0x22865b0: push   rbx
    0x22865b1: mov    rbx,rdi
    0x22865b4: cmp    rbx,rsi
    0x22865b7: je     22865c1
    0x22865b9: mov    rdi,rbx
    0x22865bc: call   1ed7fd0 <std::__1::vector<GameCore::Definition::Unit const*, std::__1::allocator<GameCore::Definition::Unit const*> >::__move_assign(std::__1::vector<GameCore::Definition::Unit const*, std::__1::allocator<GameCore::Definition::Unit const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x22865c1: mov    rax,rbx
    0x22865c4: pop    rbx
    0x22865c5: ret
    */
    xp2::unimplemented(0x22865b0);
}

// XP2 pending 0x20dfbc0
uint32_t DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::GetCount() const {
    /* XP2 assembly
    0x20dfbc0: mov    rax,QWORD PTR [rdi+0x8]
    0x20dfbc4: sub    rax,QWORD PTR [rdi]
    0x20dfbc7: shr    rax,0x3
    0x20dfbcb: ret
    */
    xp2::unimplemented(0x20dfbc0);
}

// XP2 pending 0x20dfbd0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::begin() const {
    /* XP2 assembly
    0x20dfbd0: mov    rax,QWORD PTR [rdi]
    0x20dfbd3: ret
    */
    xp2::unimplemented(0x20dfbd0);
}

// XP2 pending 0x20dfbe0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::end() const {
    /* XP2 assembly
    0x20dfbe0: mov    rax,QWORD PTR [rdi+0x8]
    0x20dfbe4: ret
    */
    xp2::unimplemented(0x20dfbe0);
}

// XP2 pending 0x2281440
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281440: xorps  xmm0,xmm0
    0x2281443: movups XMMWORD PTR [rdi],xmm0
    0x2281446: mov    QWORD PTR [rdi+0x10],0x0
    0x228144e: ret
    */
    xp2::unimplemented(0x2281440);
}

// XP2 pending 0x22814b0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22814b0: jmp    1f553a0 <std::__1::__vector_base<GameCore::Definition::UnitAbilityModifier const*, std::__1::allocator<GameCore::Definition::UnitAbilityModifier const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22814b0);
}

// XP2 pending 0x2324a00
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::push_back(const GameCore::Definition::UnitAbilityModifier * ref) {
    /* XP2 assembly
    0x2324a00: push   rax
    0x2324a01: mov    QWORD PTR [rsp],rsi
    0x2324a05: mov    rax,QWORD PTR [rdi+0x8]
    0x2324a09: cmp    rax,QWORD PTR [rdi+0x10]
    0x2324a0d: jae    2324a1d
    0x2324a0f: mov    rcx,QWORD PTR [rsp]
    0x2324a13: mov    QWORD PTR [rax],rcx
    0x2324a16: add    QWORD PTR [rdi+0x8],0x8
    0x2324a1b: pop    rax
    0x2324a1c: ret
    0x2324a1d: mov    rsi,rsp
    0x2324a20: call   1edf850 <void std::__1::vector<GameCore::Definition::UnitAbilityModifier const*, std::__1::allocator<GameCore::Definition::UnitAbilityModifier const*> >::__emplace_back_slow_path<GameCore::Definition::UnitAbilityModifier const*>(GameCore::Definition::UnitAbilityModifier const*&&)@plt>
    0x2324a25: pop    rax
    0x2324a26: ret
    */
    xp2::unimplemented(0x2324a00);
}

// XP2 pending 0x2324c90
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAbilityModifier">> && rhs) {
    /* XP2 assembly
    0x2324c90: push   rbx
    0x2324c91: mov    rbx,rdi
    0x2324c94: cmp    rbx,rsi
    0x2324c97: je     2324ca1
    0x2324c99: mov    rdi,rbx
    0x2324c9c: call   1fa4010 <std::__1::vector<GameCore::Definition::UnitAbilityModifier const*, std::__1::allocator<GameCore::Definition::UnitAbilityModifier const*> >::__move_assign(std::__1::vector<GameCore::Definition::UnitAbilityModifier const*, std::__1::allocator<GameCore::Definition::UnitAbilityModifier const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2324ca1: mov    rax,rbx
    0x2324ca4: pop    rbx
    0x2324ca5: ret
    */
    xp2::unimplemented(0x2324c90);
}

// XP2 pending 0x2166990
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::begin() const {
    /* XP2 assembly
    0x2166990: mov    rax,QWORD PTR [rdi]
    0x2166993: ret
    */
    xp2::unimplemented(0x2166990);
}

// XP2 pending 0x21669a0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::end() const {
    /* XP2 assembly
    0x21669a0: mov    rax,QWORD PTR [rdi+0x8]
    0x21669a4: ret
    */
    xp2::unimplemented(0x21669a0);
}

// XP2 pending 0x2281190
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281190: xorps  xmm0,xmm0
    0x2281193: movups XMMWORD PTR [rdi],xmm0
    0x2281196: mov    QWORD PTR [rdi+0x10],0x0
    0x228119e: ret
    */
    xp2::unimplemented(0x2281190);
}

// XP2 pending 0x22813b0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22813b0: jmp    1e9d490 <std::__1::__vector_base<GameCore::Definition::UnitAiInfo const*, std::__1::allocator<GameCore::Definition::UnitAiInfo const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22813b0);
}

// XP2 pending 0x23238c0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::push_back(const GameCore::Definition::UnitAiInfo * ref) {
    /* XP2 assembly
    0x23238c0: push   rax
    0x23238c1: mov    QWORD PTR [rsp],rsi
    0x23238c5: mov    rax,QWORD PTR [rdi+0x8]
    0x23238c9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23238cd: jae    23238dd
    0x23238cf: mov    rcx,QWORD PTR [rsp]
    0x23238d3: mov    QWORD PTR [rax],rcx
    0x23238d6: add    QWORD PTR [rdi+0x8],0x8
    0x23238db: pop    rax
    0x23238dc: ret
    0x23238dd: mov    rsi,rsp
    0x23238e0: call   1ea8e30 <void std::__1::vector<GameCore::Definition::UnitAiInfo const*, std::__1::allocator<GameCore::Definition::UnitAiInfo const*> >::__emplace_back_slow_path<GameCore::Definition::UnitAiInfo const*>(GameCore::Definition::UnitAiInfo const*&&)@plt>
    0x23238e5: pop    rax
    0x23238e6: ret
    */
    xp2::unimplemented(0x23238c0);
}

// XP2 pending 0x2323b50
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitAiInfo">> && rhs) {
    /* XP2 assembly
    0x2323b50: push   rbx
    0x2323b51: mov    rbx,rdi
    0x2323b54: cmp    rbx,rsi
    0x2323b57: je     2323b61
    0x2323b59: mov    rdi,rbx
    0x2323b5c: call   1fa4ff0 <std::__1::vector<GameCore::Definition::UnitAiInfo const*, std::__1::allocator<GameCore::Definition::UnitAiInfo const*> >::__move_assign(std::__1::vector<GameCore::Definition::UnitAiInfo const*, std::__1::allocator<GameCore::Definition::UnitAiInfo const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2323b61: mov    rax,rbx
    0x2323b64: pop    rbx
    0x2323b65: ret
    */
    xp2::unimplemented(0x2323b50);
}

// XP2 pending 0x21d65c0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitCapture">>::begin() const {
    /* XP2 assembly
    0x21d65c0: mov    rax,QWORD PTR [rdi]
    0x21d65c3: ret
    */
    xp2::unimplemented(0x21d65c0);
}

// XP2 pending 0x21d65d0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitCapture">>::end() const {
    /* XP2 assembly
    0x21d65d0: mov    rax,QWORD PTR [rdi+0x8]
    0x21d65d4: ret
    */
    xp2::unimplemented(0x21d65d0);
}

// XP2 pending 0x22811b0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitCapture">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22811b0: xorps  xmm0,xmm0
    0x22811b3: movups XMMWORD PTR [rdi],xmm0
    0x22811b6: mov    QWORD PTR [rdi+0x10],0x0
    0x22811be: ret
    */
    xp2::unimplemented(0x22811b0);
}

// XP2 pending 0x22813a0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitCapture">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22813a0: jmp    1f05a30 <std::__1::__vector_base<GameCore::Definition::UnitCapture const*, std::__1::allocator<GameCore::Definition::UnitCapture const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x22813a0);
}

// XP2 pending 0x2323ff0
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitCapture">>::push_back(const GameCore::Definition::UnitCapture * ref) {
    /* XP2 assembly
    0x2323ff0: push   rax
    0x2323ff1: mov    QWORD PTR [rsp],rsi
    0x2323ff5: mov    rax,QWORD PTR [rdi+0x8]
    0x2323ff9: cmp    rax,QWORD PTR [rdi+0x10]
    0x2323ffd: jae    232400d
    0x2323fff: mov    rcx,QWORD PTR [rsp]
    0x2324003: mov    QWORD PTR [rax],rcx
    0x2324006: add    QWORD PTR [rdi+0x8],0x8
    0x232400b: pop    rax
    0x232400c: ret
    0x232400d: mov    rsi,rsp
    0x2324010: call   1f4b160 <void std::__1::vector<GameCore::Definition::UnitCapture const*, std::__1::allocator<GameCore::Definition::UnitCapture const*> >::__emplace_back_slow_path<GameCore::Definition::UnitCapture const*>(GameCore::Definition::UnitCapture const*&&)@plt>
    0x2324015: pop    rax
    0x2324016: ret
    */
    xp2::unimplemented(0x2323ff0);
}

// XP2 pending 0x2324280
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitCapture">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitCapture">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitCapture">> && rhs) {
    /* XP2 assembly
    0x2324280: push   rbx
    0x2324281: mov    rbx,rdi
    0x2324284: cmp    rbx,rsi
    0x2324287: je     2324291
    0x2324289: mov    rdi,rbx
    0x232428c: call   1e1c8e0 <std::__1::vector<GameCore::Definition::UnitCapture const*, std::__1::allocator<GameCore::Definition::UnitCapture const*> >::__move_assign(std::__1::vector<GameCore::Definition::UnitCapture const*, std::__1::allocator<GameCore::Definition::UnitCapture const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2324291: mov    rax,rbx
    0x2324294: pop    rbx
    0x2324295: ret
    */
    xp2::unimplemented(0x2324280);
}

// XP2 pending 0x22818a0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitPromotion">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22818a0: xorps  xmm0,xmm0
    0x22818a3: movups XMMWORD PTR [rdi],xmm0
    0x22818a6: mov    QWORD PTR [rdi+0x10],0x0
    0x22818ae: ret
    */
    xp2::unimplemented(0x22818a0);
}

// XP2 pending 0x2281910
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitPromotion">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281910: jmp    1f3ae90 <std::__1::__vector_base<GameCore::Definition::UnitPromotion const*, std::__1::allocator<GameCore::Definition::UnitPromotion const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2281910);
}

// XP2 pending 0x2325300
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitPromotion">>::push_back(const GameCore::Definition::UnitPromotion * ref) {
    /* XP2 assembly
    0x2325300: push   rax
    0x2325301: mov    QWORD PTR [rsp],rsi
    0x2325305: mov    rax,QWORD PTR [rdi+0x8]
    0x2325309: cmp    rax,QWORD PTR [rdi+0x10]
    0x232530d: jae    232531d
    0x232530f: mov    rcx,QWORD PTR [rsp]
    0x2325313: mov    QWORD PTR [rax],rcx
    0x2325316: add    QWORD PTR [rdi+0x8],0x8
    0x232531b: pop    rax
    0x232531c: ret
    0x232531d: mov    rsi,rsp
    0x2325320: call   1ef4a30 <void std::__1::vector<GameCore::Definition::UnitPromotion const*, std::__1::allocator<GameCore::Definition::UnitPromotion const*> >::__emplace_back_slow_path<GameCore::Definition::UnitPromotion const*>(GameCore::Definition::UnitPromotion const*&&)@plt>
    0x2325325: pop    rax
    0x2325326: ret
    */
    xp2::unimplemented(0x2325300);
}

// XP2 pending 0x2325580
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitPromotion">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitPromotion">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitPromotion">> && rhs) {
    /* XP2 assembly
    0x2325580: push   rbx
    0x2325581: mov    rbx,rdi
    0x2325584: cmp    rbx,rsi
    0x2325587: je     2325591
    0x2325589: mov    rdi,rbx
    0x232558c: call   1fa3550 <std::__1::vector<GameCore::Definition::UnitPromotion const*, std::__1::allocator<GameCore::Definition::UnitPromotion const*> >::__move_assign(std::__1::vector<GameCore::Definition::UnitPromotion const*, std::__1::allocator<GameCore::Definition::UnitPromotion const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2325591: mov    rax,rbx
    0x2325594: pop    rbx
    0x2325595: ret
    */
    xp2::unimplemented(0x2325580);
}

// XP2 pending 0x22817e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22817e0: xorps  xmm0,xmm0
    0x22817e3: movups XMMWORD PTR [rdi],xmm0
    0x22817e6: mov    QWORD PTR [rdi+0x10],0x0
    0x22817ee: ret
    */
    xp2::unimplemented(0x22817e0);
}

// XP2 pending 0x2281870
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281870: jmp    1f2f3e0 <std::__1::__vector_base<GameCore::Definition::UnitPromotionPrereq const*, std::__1::allocator<GameCore::Definition::UnitPromotionPrereq const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2281870);
}

// XP2 pending 0x2324f50
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">>::push_back(const GameCore::Definition::UnitPromotionPrereq * ref) {
    /* XP2 assembly
    0x2324f50: push   rax
    0x2324f51: mov    QWORD PTR [rsp],rsi
    0x2324f55: mov    rax,QWORD PTR [rdi+0x8]
    0x2324f59: cmp    rax,QWORD PTR [rdi+0x10]
    0x2324f5d: jae    2324f6d
    0x2324f5f: mov    rcx,QWORD PTR [rsp]
    0x2324f63: mov    QWORD PTR [rax],rcx
    0x2324f66: add    QWORD PTR [rdi+0x8],0x8
    0x2324f6b: pop    rax
    0x2324f6c: ret
    0x2324f6d: mov    rsi,rsp
    0x2324f70: call   1f6fb20 <void std::__1::vector<GameCore::Definition::UnitPromotionPrereq const*, std::__1::allocator<GameCore::Definition::UnitPromotionPrereq const*> >::__emplace_back_slow_path<GameCore::Definition::UnitPromotionPrereq const*>(GameCore::Definition::UnitPromotionPrereq const*&&)@plt>
    0x2324f75: pop    rax
    0x2324f76: ret
    */
    xp2::unimplemented(0x2324f50);
}

// XP2 pending 0x23251e0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">> && rhs) {
    /* XP2 assembly
    0x23251e0: push   rbx
    0x23251e1: mov    rbx,rdi
    0x23251e4: cmp    rbx,rsi
    0x23251e7: je     23251f1
    0x23251e9: mov    rdi,rbx
    0x23251ec: call   1f738a0 <std::__1::vector<GameCore::Definition::UnitPromotionPrereq const*, std::__1::allocator<GameCore::Definition::UnitPromotionPrereq const*> >::__move_assign(std::__1::vector<GameCore::Definition::UnitPromotionPrereq const*, std::__1::allocator<GameCore::Definition::UnitPromotionPrereq const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x23251f1: mov    rax,rbx
    0x23251f4: pop    rbx
    0x23251f5: ret
    */
    xp2::unimplemented(0x23251e0);
}

// XP2 pending 0x2c190c0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">>::begin() const {
    /* XP2 assembly
    0x2c190c0: mov    rax,QWORD PTR [rdi]
    0x2c190c3: ret
    */
    xp2::unimplemented(0x2c190c0);
}

// XP2 pending 0x2c190d0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotionPrereq>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitPromotionPrereq">>::end() const {
    /* XP2 assembly
    0x2c190d0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c190d4: ret
    */
    xp2::unimplemented(0x2c190d0);
}

// XP2 pending 0x22811c0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitReplace">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22811c0: xorps  xmm0,xmm0
    0x22811c3: movups XMMWORD PTR [rdi],xmm0
    0x22811c6: mov    QWORD PTR [rdi+0x10],0x0
    0x22811ce: ret
    */
    xp2::unimplemented(0x22811c0);
}

// XP2 pending 0x2281390
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitReplace">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281390: jmp    1e8e280 <std::__1::__vector_base<GameCore::Definition::UnitReplace const*, std::__1::allocator<GameCore::Definition::UnitReplace const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2281390);
}

// XP2 pending 0x2324580
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitReplace">>::push_back(const GameCore::Definition::UnitReplace * ref) {
    /* XP2 assembly
    0x2324580: push   rax
    0x2324581: mov    QWORD PTR [rsp],rsi
    0x2324585: mov    rax,QWORD PTR [rdi+0x8]
    0x2324589: cmp    rax,QWORD PTR [rdi+0x10]
    0x232458d: jae    232459d
    0x232458f: mov    rcx,QWORD PTR [rsp]
    0x2324593: mov    QWORD PTR [rax],rcx
    0x2324596: add    QWORD PTR [rdi+0x8],0x8
    0x232459b: pop    rax
    0x232459c: ret
    0x232459d: mov    rsi,rsp
    0x23245a0: call   1e5e630 <void std::__1::vector<GameCore::Definition::UnitReplace const*, std::__1::allocator<GameCore::Definition::UnitReplace const*> >::__emplace_back_slow_path<GameCore::Definition::UnitReplace const*>(GameCore::Definition::UnitReplace const*&&)@plt>
    0x23245a5: pop    rax
    0x23245a6: ret
    */
    xp2::unimplemented(0x2324580);
}

// XP2 pending 0x2324810
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitReplace">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitReplace">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitReplace">> && rhs) {
    /* XP2 assembly
    0x2324810: push   rbx
    0x2324811: mov    rbx,rdi
    0x2324814: cmp    rbx,rsi
    0x2324817: je     2324821
    0x2324819: mov    rdi,rbx
    0x232481c: call   1e7b2c0 <std::__1::vector<GameCore::Definition::UnitReplace const*, std::__1::allocator<GameCore::Definition::UnitReplace const*> >::__move_assign(std::__1::vector<GameCore::Definition::UnitReplace const*, std::__1::allocator<GameCore::Definition::UnitReplace const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2324821: mov    rax,rbx
    0x2324824: pop    rbx
    0x2324825: ret
    */
    xp2::unimplemented(0x2324810);
}

// XP2 pending 0x26aeb60
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitReplace">>::begin() const {
    /* XP2 assembly
    0x26aeb60: mov    rax,QWORD PTR [rdi]
    0x26aeb63: ret
    */
    xp2::unimplemented(0x26aeb60);
}

// XP2 pending 0x26aeb70
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitReplace">>::end() const {
    /* XP2 assembly
    0x26aeb70: mov    rax,QWORD PTR [rdi+0x8]
    0x26aeb74: ret
    */
    xp2::unimplemented(0x26aeb70);
}

// XP2 pending 0x21d55f0
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">>::begin() const {
    /* XP2 assembly
    0x21d55f0: mov    rax,QWORD PTR [rdi]
    0x21d55f3: ret
    */
    xp2::unimplemented(0x21d55f0);
}

// XP2 pending 0x21d5600
xp2::Type<"GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>::const_iterator"> DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">>::end() const {
    /* XP2 assembly
    0x21d5600: mov    rax,QWORD PTR [rdi+0x8]
    0x21d5604: ret
    */
    xp2::unimplemented(0x21d5600);
}

// XP2 pending 0x22811a0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">>::DefinitionReferenceCollection() {
    /* XP2 assembly
    0x22811a0: xorps  xmm0,xmm0
    0x22811a3: movups XMMWORD PTR [rdi],xmm0
    0x22811a6: mov    QWORD PTR [rdi+0x10],0x0
    0x22811ae: ret
    */
    xp2::unimplemented(0x22811a0);
}

// XP2 pending 0x2281380
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">>::~DefinitionReferenceCollection() {
    /* XP2 assembly
    0x2281380: jmp    1fa9560 <std::__1::__vector_base<GameCore::Definition::UnitUpgrade const*, std::__1::allocator<GameCore::Definition::UnitUpgrade const*> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2281380);
}

// XP2 pending 0x2323c40
void DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">>::push_back(const GameCore::Definition::UnitUpgrade * ref) {
    /* XP2 assembly
    0x2323c40: push   rax
    0x2323c41: mov    QWORD PTR [rsp],rsi
    0x2323c45: mov    rax,QWORD PTR [rdi+0x8]
    0x2323c49: cmp    rax,QWORD PTR [rdi+0x10]
    0x2323c4d: jae    2323c5d
    0x2323c4f: mov    rcx,QWORD PTR [rsp]
    0x2323c53: mov    QWORD PTR [rax],rcx
    0x2323c56: add    QWORD PTR [rdi+0x8],0x8
    0x2323c5b: pop    rax
    0x2323c5c: ret
    0x2323c5d: mov    rsi,rsp
    0x2323c60: call   1e5e840 <void std::__1::vector<GameCore::Definition::UnitUpgrade const*, std::__1::allocator<GameCore::Definition::UnitUpgrade const*> >::__emplace_back_slow_path<GameCore::Definition::UnitUpgrade const*>(GameCore::Definition::UnitUpgrade const*&&)@plt>
    0x2323c65: pop    rax
    0x2323c66: ret
    */
    xp2::unimplemented(0x2323c40);
}

// XP2 pending 0x2323ed0
DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">> & DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">>::operator=(DefinitionReferenceCollection<xp2::Type<"GameCore::Definition::UnitUpgrade">> && rhs) {
    /* XP2 assembly
    0x2323ed0: push   rbx
    0x2323ed1: mov    rbx,rdi
    0x2323ed4: cmp    rbx,rsi
    0x2323ed7: je     2323ee1
    0x2323ed9: mov    rdi,rbx
    0x2323edc: call   1ea6a80 <std::__1::vector<GameCore::Definition::UnitUpgrade const*, std::__1::allocator<GameCore::Definition::UnitUpgrade const*> >::__move_assign(std::__1::vector<GameCore::Definition::UnitUpgrade const*, std::__1::allocator<GameCore::Definition::UnitUpgrade const*> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2323ee1: mov    rax,rbx
    0x2323ee4: pop    rbx
    0x2323ee5: ret
    */
    xp2::unimplemented(0x2323ed0);
}

} // namespace GameCore::Definition
