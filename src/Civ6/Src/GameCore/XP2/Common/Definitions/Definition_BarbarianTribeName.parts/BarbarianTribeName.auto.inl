#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribeName.parts/BarbarianTribeName.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::BarbarianTribeName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::BarbarianTribeName::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BarbarianTribeName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BarbarianTribeName::GetTypeHash() const {
    return m_TribeNameTypeHash;
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetTribeDisplayName(const char * tribeDisplayName) {
    if (tribeDisplayName) m_TribeDisplayName = tribeDisplayName;
    else m_TribeDisplayName.Empty();
}
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetTribeNameType(const char * tribeNameType) {
    if (tribeNameType) {
        m_TribeNameType = tribeNameType;
        m_TribeNameTypeHash = GameCore::Utilities::MakeHash(tribeNameType);
    } else {
        m_TribeNameType.Empty();
        m_TribeNameTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetTribeType(const char * tribeType) {
    if (tribeType) m_TribeType = tribeType;
    else m_TribeType.Empty();
}
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference) { m_TribeTypeReference = tribeTypeReference; }
}
namespace GameCore::Definition {
inline void BarbarianTribeName::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribeName::GetTribeDisplayName() const { return m_TribeDisplayName.c_str(); }
}
namespace GameCore::Definition {
inline const char * BarbarianTribeName::GetTribeNameType() const {
    return m_TribeNameType.c_str();
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribeName::GetScoutingBehaviorTree() const {
    return m_ScoutingBehaviorTree.IsValid() ? m_ScoutingBehaviorTree.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribeName::GetRaidingBehaviorTree() const {
    return m_RaidingBehaviorTree.IsValid() ? m_RaidingBehaviorTree.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline GameCore::Optional<int> BarbarianTribeName::GetNumMilitary() const {
    return m_NumMilitary;
}
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetNumMilitary(const GameCore::Optional<int> & numMilitary) {
    m_NumMilitary = numMilitary;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> BarbarianTribeName::GetNumScouts() const {
    return m_NumScouts;
}
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetNumScouts(const GameCore::Optional<int> & numScouts) {
    m_NumScouts = numScouts;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> BarbarianTribeName::GetPercentRangedUnits() const {
    return m_PercentRangedUnits;
}
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetPercentRangedUnits(const GameCore::Optional<int> & percentRangedUnits) {
    m_PercentRangedUnits = percentRangedUnits;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> BarbarianTribeName::GetRaidingBoldness() const {
    return m_RaidingBoldness;
}
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetRaidingBoldness(const GameCore::Optional<int> & raidingBoldness) {
    m_RaidingBoldness = raidingBoldness;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> BarbarianTribeName::GetTurnsToWarriorSpawn() const {
    return m_TurnsToWarriorSpawn;
}
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetTurnsToWarriorSpawn(const GameCore::Optional<int> & turnsToWarriorSpawn) {
    m_TurnsToWarriorSpawn = turnsToWarriorSpawn;
}
}
namespace GameCore::Definition {
inline const BarbarianAttackForceReferenceCollection & BarbarianTribeName::GetAttackCollection() const {
    return m_AttackCollection;
}
}
namespace GameCore::Definition {
inline void BarbarianTribeName::SetAttackCollection(BarbarianAttackForceReferenceCollection && attackCollection) {
    m_AttackCollection = std::move(attackCollection);
}
}
