#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StrategyCondition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
inline uint32 GameCore::Definition::StrategyCondition::GetConditionFunctionHash() const {
    return m_ConditionFunctionHash;
}
inline int32 GameCore::Definition::StrategyCondition::GetThresholdValue() const {
    return m_ThresholdValue;
}
inline bool GameCore::Definition::StrategyCondition::IsExclusive() const {
    return m_Exclusive;
}
inline bool GameCore::Definition::StrategyCondition::IsDisqualifier() const {
    return m_Disqualifier;
}
inline bool GameCore::Definition::StrategyCondition::IsForbidden() const {
    return m_Forbidden;
}
inline void GameCore::Definition::StrategyCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::StrategyCondition::SetIsDisqualifier(bool disqualifier) {
    this->m_Disqualifier = disqualifier;
}
inline void GameCore::Definition::StrategyCondition::SetIsExclusive(bool exclusive) {
    this->m_Exclusive = exclusive;
}
inline void GameCore::Definition::StrategyCondition::SetIsForbidden(bool forbidden) {
    this->m_Forbidden = forbidden;
}
inline void GameCore::Definition::StrategyCondition::SetThresholdValue(int32 thresholdValue) {
    this->m_ThresholdValue = thresholdValue;
}
inline void GameCore::Definition::StrategyCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::StrategyCondition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const char * StrategyCondition::GetStringValue() const {
    return m_StringValue.IsValid() ? m_StringValue.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline void StrategyCondition::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void StrategyCondition::SetStrategyReference(const GameCore::Definition::Strategy * strategyReference) { m_StrategyReference = strategyReference; }
}
namespace GameCore::Definition {
}
