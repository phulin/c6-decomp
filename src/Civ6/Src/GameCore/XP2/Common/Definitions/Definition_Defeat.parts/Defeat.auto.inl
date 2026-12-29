#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Defeat.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Defeat::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Defeat::SetIsEnabledByDefault(bool enabledByDefault) {
    this->m_EnabledByDefault = enabledByDefault;
}
inline void GameCore::Definition::Defeat::SetIsGlobal(bool global) {
    this->m_Global = global;
}
inline void GameCore::Definition::Defeat::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Defeat::GetTypeHash() const {
    return m_DefeatTypeHash;
}
inline bool GameCore::Definition::Defeat::IsEnabledByDefault() const {
    return m_EnabledByDefault;
}
namespace GameCore::Definition {
inline void Defeat::SetBlurb(const char * blurb) {
    if (blurb) m_Blurb = blurb;
    else m_Blurb.Empty();
}
}
namespace GameCore::Definition {
inline void Defeat::SetDefeatType(const char * defeatType) {
    if (defeatType) {
        m_DefeatType = defeatType;
        m_DefeatTypeHash = GameCore::Utilities::MakeHash(defeatType);
    } else {
        m_DefeatType.Empty();
        m_DefeatTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Defeat::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void Defeat::SetRequirementSetId(const char * requirementSetId) {
    if (requirementSetId) m_RequirementSetId = requirementSetId;
    else m_RequirementSetId.Empty();
}
}
namespace GameCore::Definition {
inline void Defeat::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Defeat::GetTypeName() const { return m_DefeatType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Defeat::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const char * Defeat::GetRequirementSetId() const { return m_RequirementSetId.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void Defeat::SetIsOneMoreTurn(const GameCore::Optional<bool> & oneMoreTurn) {
    m_OneMoreTurn = oneMoreTurn;
}
}
