#pragma once
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline int32 GameCore::Definition::CongressAiChange::GetValue() const {
    return m_Value;
}
inline void GameCore::Definition::CongressAiChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CongressAiChange::SetValue(int32 value) {
    this->m_Value = value;
}
inline int32 GameCore::Definition::CongressAiChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::CongressAiChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::PseudoYield * CongressAiChange::GetPseudoYieldReference() const { return m_PseudoYieldReference; }
}
namespace GameCore::Definition {
inline void CongressAiChange::SetDiscussionReference(const GameCore::Definition::Discussion * discussionReference) { m_DiscussionReference = discussionReference; }
}
namespace GameCore::Definition {
inline void CongressAiChange::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }
}
namespace GameCore::Definition {
inline void CongressAiChange::SetResolutionReference(const GameCore::Definition::Resolution * resolutionReference) { m_ResolutionReference = resolutionReference; }
}
namespace GameCore::Definition {
inline void CongressAiChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void CongressAiChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline CongressAiChange::~CongressAiChange() = default;
}
