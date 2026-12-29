#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyGoalText.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::EmergencyGoalText::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::EmergencyGoalText::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::EmergencyGoalText::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::EmergencyGoalText::GetTypeHash() const {
    return m_GoalTypeHash;
}
namespace GameCore::Definition {
inline void EmergencyGoalText::SetGoalType(const char * goalType) {
    if (goalType) {
        m_GoalType = goalType;
        m_GoalTypeHash = GameCore::Utilities::MakeHash(goalType);
    } else {
        m_GoalType.Empty();
        m_GoalTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void EmergencyGoalText::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * EmergencyGoalText::GetGoalDescription() const {
    return m_GoalDescription.IsValid() ? m_GoalDescription.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyGoalText::GetTentativeGoalDescription() const {
    return m_TentativeGoalDescription.IsValid() ? m_TentativeGoalDescription.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyGoalText::GetShortGoalDescription() const {
    return m_ShortGoalDescription.IsValid() ? m_ShortGoalDescription.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyGoalText::GetShortTargetGoalDescription() const {
    return m_ShortTargetGoalDescription.IsValid() ? m_ShortTargetGoalDescription.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyGoalText::GetListGoal() const {
    return m_ListGoal.IsValid() ? m_ListGoal.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyGoalText::GetTargetListGoal() const {
    return m_TargetListGoal.IsValid() ? m_TargetListGoal.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
}
