#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.parts/Victory.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::Victory::GetCriticalPercentage() const {
    return m_CriticalPercentage;
}
inline uint32 GameCore::Definition::Victory::GetVictoryTypeHash() const {
    return m_VictoryTypeHash;
}
inline void GameCore::Definition::Victory::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Victory::SetCriticalPercentage(int32 criticalPercentage) {
    this->m_CriticalPercentage = criticalPercentage;
}
inline void GameCore::Definition::Victory::SetIsEnabledByDefault(bool enabledByDefault) {
    this->m_EnabledByDefault = enabledByDefault;
}
inline void GameCore::Definition::Victory::SetIsRequiresMultipleTeams(bool requiresMultipleTeams) {
    this->m_RequiresMultipleTeams = requiresMultipleTeams;
}
inline void GameCore::Definition::Victory::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Victory::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline bool GameCore::Definition::Victory::IsEnabledByDefault() const {
    return m_EnabledByDefault;
}
namespace GameCore::Definition {
inline void Victory::SetBlurb(const char * blurb) {
    if (blurb) m_Blurb = blurb;
    else m_Blurb.Empty();
}
}
namespace GameCore::Definition {
inline void Victory::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void Victory::SetRequirementSetId(const char * requirementSetId) {
    if (requirementSetId) m_RequirementSetId = requirementSetId;
    else m_RequirementSetId.Empty();
}
}
namespace GameCore::Definition {
inline void Victory::SetVictoryType(const char * victoryType) {
    if (victoryType) {
        m_VictoryType = victoryType;
        m_VictoryTypeHash = GameCore::Utilities::MakeHash(victoryType);
    } else {
        m_VictoryType.Empty();
        m_VictoryTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Victory::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Victory::GetTypeName() const { return m_VictoryType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Victory::GetVictoryType() const {
    return m_VictoryType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Victory::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const char * Victory::GetRequirementSetId() const { return m_RequirementSetId.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void Victory::SetIsOneMoreTurn(const GameCore::Optional<bool> & oneMoreTurn) {
    m_OneMoreTurn = oneMoreTurn;
}
}
