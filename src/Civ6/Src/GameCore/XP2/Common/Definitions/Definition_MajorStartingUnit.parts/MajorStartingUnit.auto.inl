#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MajorStartingUnit.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::MajorStartingUnit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::MajorStartingUnit::SetIsAiOnly(bool aiOnly) {
    this->m_AiOnly = aiOnly;
}
inline void GameCore::Definition::MajorStartingUnit::SetDifficultyDelta(float difficultyDelta) {
    this->m_DifficultyDelta = difficultyDelta;
}
inline void GameCore::Definition::MajorStartingUnit::SetIsNotStartTile(bool notStartTile) {
    this->m_NotStartTile = notStartTile;
}
inline void GameCore::Definition::MajorStartingUnit::SetIsOnDistrictCreated(bool onDistrictCreated) {
    this->m_OnDistrictCreated = onDistrictCreated;
}
inline void GameCore::Definition::MajorStartingUnit::SetQuantity(int32 quantity) {
    this->m_Quantity = quantity;
}
inline int32 GameCore::Definition::MajorStartingUnit::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::MajorStartingUnit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::MajorStartingUnit::IsAiOnly() const {
    return m_AiOnly;
}
inline int32 GameCore::Definition::MajorStartingUnit::GetQuantity() const {
    return m_Quantity;
}
inline float GameCore::Definition::MajorStartingUnit::GetDifficultyDelta() const {
    return m_DifficultyDelta;
}
inline bool GameCore::Definition::MajorStartingUnit::IsOnDistrictCreated() const {
    return m_OnDistrictCreated;
}
inline uint32 GameCore::Definition::MajorStartingUnit::GetDistrictHash() const {
    return m_DistrictHash;
}
inline bool GameCore::Definition::MajorStartingUnit::IsNotStartTile() const {
    return m_NotStartTile;
}
namespace GameCore::Definition {
inline void MajorStartingUnit::SetDistrict(const char * district) {
    if (district) {
        m_District = district;
        m_DistrictHash = GameCore::Utilities::MakeHash(district);
    } else {
        m_District.Empty();
        m_DistrictHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void MajorStartingUnit::SetEra(const char * era) {
    if (era) m_Era = era;
    else m_Era.Empty();
}
}
namespace GameCore::Definition {
inline void MajorStartingUnit::SetUnit(const char * unit) {
    if (unit) m_Unit = unit;
    else m_Unit.Empty();
}
}
namespace GameCore::Definition {
inline void MajorStartingUnit::SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference) { m_DifficultyReference = difficultyReference; }
}
namespace GameCore::Definition {
inline void MajorStartingUnit::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }
}
namespace GameCore::Definition {
inline void MajorStartingUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }
}
namespace GameCore::Definition {
inline void MajorStartingUnit::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Unit * MajorStartingUnit::GetUnitReference() const { return m_UnitReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Difficulty * MajorStartingUnit::GetDifficultyReference() const { return m_DifficultyReference; }
}
namespace GameCore::Definition {
}
