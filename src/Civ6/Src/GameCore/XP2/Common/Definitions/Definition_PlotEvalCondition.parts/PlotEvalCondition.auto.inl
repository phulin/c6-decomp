#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PlotEvalCondition.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::PlotEvalCondition::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline int32 GameCore::Definition::PlotEvalCondition::GetPoorValue() const {
    return m_PoorValue;
}
inline int32 GameCore::Definition::PlotEvalCondition::GetGoodValue() const {
    return m_GoodValue;
}
inline void GameCore::Definition::PlotEvalCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::PlotEvalCondition::SetGoodValue(int32 goodValue) {
    this->m_GoodValue = goodValue;
}
inline void GameCore::Definition::PlotEvalCondition::SetPoorValue(int32 poorValue) {
    this->m_PoorValue = poorValue;
}
inline void GameCore::Definition::PlotEvalCondition::SetValue(int32 value) {
    this->m_Value = value;
}
inline void GameCore::Definition::PlotEvalCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::PlotEvalCondition::GetTypeHash() const {
    return m_ConditionTypeHash;
}
namespace GameCore::Definition {
inline const char * PlotEvalCondition::GetPoorTooltipString() const {
    return m_PoorTooltipString.IsValid() ? m_PoorTooltipString.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * PlotEvalCondition::GetGoodTooltipString() const {
    return m_GoodTooltipString.IsValid() ? m_GoodTooltipString.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline void PlotEvalCondition::SetConditionType(const char * conditionType) {
    if (conditionType) {
        m_ConditionType = conditionType;
        m_ConditionTypeHash = GameCore::Utilities::MakeHash(conditionType);
    } else {
        m_ConditionType.Empty();
        m_ConditionTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void PlotEvalCondition::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * PlotEvalCondition::GetTypeName() const {
    return m_ConditionType.c_str();
}
}
namespace GameCore::Definition {
}
