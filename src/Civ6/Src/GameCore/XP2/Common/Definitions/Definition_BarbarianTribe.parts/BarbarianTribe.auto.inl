#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.parts/BarbarianTribe.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::BarbarianTribe::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BarbarianTribe::SetCityAttackBoldness(int32 cityAttackBoldness) {
    this->m_CityAttackBoldness = cityAttackBoldness;
}
inline void GameCore::Definition::BarbarianTribe::SetIsIsCoastal(bool isCoastal) {
    this->m_IsCoastal = isCoastal;
}
inline void GameCore::Definition::BarbarianTribe::SetPercentRangedUnits(int32 percentRangedUnits) {
    this->m_PercentRangedUnits = percentRangedUnits;
}
inline void GameCore::Definition::BarbarianTribe::SetRaidingBoldness(int32 raidingBoldness) {
    this->m_RaidingBoldness = raidingBoldness;
}
inline void GameCore::Definition::BarbarianTribe::SetResourceRange(int32 resourceRange) {
    this->m_ResourceRange = resourceRange;
}
inline void GameCore::Definition::BarbarianTribe::SetTurnsToWarriorSpawn(int32 turnsToWarriorSpawn) {
    this->m_TurnsToWarriorSpawn = turnsToWarriorSpawn;
}
inline int32 GameCore::Definition::BarbarianTribe::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BarbarianTribe::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BarbarianTribe::GetTypeHash() const {
    return m_TribeTypeHash;
}
inline bool GameCore::Definition::BarbarianTribe::IsIsCoastal() const {
    return m_IsCoastal;
}
inline int32 GameCore::Definition::BarbarianTribe::GetPercentRangedUnits() const {
    return m_PercentRangedUnits;
}
inline uint32 GameCore::Definition::BarbarianTribe::GetTribeTypeHash() const {
    return m_TribeTypeHash;
}
inline int32 GameCore::Definition::BarbarianTribe::GetTurnsToWarriorSpawn() const {
    return m_TurnsToWarriorSpawn;
}
inline int32 GameCore::Definition::BarbarianTribe::GetResourceRange() const {
    return m_ResourceRange;
}

namespace GameCore::Definition {
inline void BarbarianTribe::SetRequiredResourceReference(const GameCore::Definition::Resource * requiredResourceReference) { m_RequiredResourceReference = requiredResourceReference; }
}
namespace GameCore::Definition {
inline void BarbarianTribe::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetMeleeTag() const { return m_MeleeTag.c_str(); }
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetRangedTag() const { return m_RangedTag.c_str(); }
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetScoutTag() const { return m_ScoutTag.c_str(); }
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetDefenderTag() const { return m_DefenderTag.c_str(); }
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetSiegeTag() const { return m_SiegeTag.c_str(); }
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetSupportTag() const { return m_SupportTag.IsValid() ? m_SupportTag.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetScoutingBehaviorTree() const {
    return m_ScoutingBehaviorTree.c_str();
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetRaidingBehaviorTree() const {
    return m_RaidingBehaviorTree.c_str();
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe::GetCityAttackOperation() const {
    return m_CityAttackOperation.c_str();
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Resource * BarbarianTribe::GetRequiredResourceReference() const { return m_RequiredResourceReference; }
}
namespace GameCore::Definition {
inline const BarbarianAttackForceReferenceCollection & BarbarianTribe::GetAttackCollection() const {
    return m_AttackCollection;
}
}
namespace GameCore::Definition {
inline void BarbarianTribe::SetAttackCollection(BarbarianAttackForceReferenceCollection && attackCollection) {
    m_AttackCollection = std::move(attackCollection);
}
}
namespace GameCore::Definition {
inline void BarbarianTribe::SetTribeNames(BarbarianTribeNameReferenceCollection && tribeNames) {
    m_TribeNames = std::move(tribeNames);
}
}
