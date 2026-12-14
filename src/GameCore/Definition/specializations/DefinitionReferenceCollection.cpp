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
