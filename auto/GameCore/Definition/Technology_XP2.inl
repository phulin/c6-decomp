#pragma once
#include "GameCore/Definition/Technology_XP2.hpp"
#include "GameCore/Definition/Technology_XP2.inl"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Technology_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Technology_XP2::SetIsHiddenUntilPrereqComplete(bool hiddenUntilPrereqComplete) {
    this->m_HiddenUntilPrereqComplete = hiddenUntilPrereqComplete;
}
inline void GameCore::Definition::Technology_XP2::SetIsRandomPrereqs(bool randomPrereqs) {
    this->m_RandomPrereqs = randomPrereqs;
}
inline void GameCore::Definition::Technology_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Technology_XP2::GetTypeHash() const {
    return m_TechnologyTypeHash;
}
inline bool GameCore::Definition::Technology_XP2::IsHiddenUntilPrereqComplete() const {
    return m_HiddenUntilPrereqComplete;
}
namespace GameCore::Definition {
inline void Technology_XP2::SetTechnologyType(const char * value) {
    if (value) {
        m_TechnologyType = value;
        m_TechnologyTypeHash = GameCore::Utilities::MakeHash(value);
    } else {
        m_TechnologyType.Empty();
        m_TechnologyTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Technology_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Technology_XP2::~Technology_XP2() = default;
}
