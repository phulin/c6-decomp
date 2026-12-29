#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasRiver.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::StartBiasRiver::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::StartBiasRiver::SetTier(int32 tier) {
    this->m_Tier = tier;
}
inline int32 GameCore::Definition::StartBiasRiver::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::StartBiasRiver::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::StartBiasRiver::GetTypeHash() const {
    return m_CivilizationTypeHash;
}
namespace GameCore::Definition {
inline void StartBiasRiver::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void StartBiasRiver::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void StartBiasRiver::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) { m_CivilizationReference = civilizationReference; }
}
namespace GameCore::Definition {
}
