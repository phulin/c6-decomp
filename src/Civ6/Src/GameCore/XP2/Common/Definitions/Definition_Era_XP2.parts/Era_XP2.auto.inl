#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Era_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Era_XP2::SetGrievanceDecayRate(int32 grievanceDecayRate) {
    this->m_GrievanceDecayRate = grievanceDecayRate;
}
inline void GameCore::Definition::Era_XP2::SetTensionDecayRate(int32 tensionDecayRate) {
    this->m_TensionDecayRate = tensionDecayRate;
}
inline void GameCore::Definition::Era_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Era_XP2::GetTypeHash() const {
    return m_EraTypeHash;
}
namespace GameCore::Definition {
inline void Era_XP2::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Era_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Era_XP2::GetEraScoreThresholdShift() const {
    return m_EraScoreThresholdShift;
}
}
namespace GameCore::Definition {
inline void Era_XP2::SetEraScoreThresholdShift(const GameCore::Optional<int> & eraScoreThresholdShift) {
    m_EraScoreThresholdShift = eraScoreThresholdShift;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Era_XP2::GetTradeRouteMinimumEndTurnChange() const {
    return m_TradeRouteMinimumEndTurnChange;
}
}
namespace GameCore::Definition {
inline void Era_XP2::SetTradeRouteMinimumEndTurnChange(const GameCore::Optional<int> & tradeRouteMinimumEndTurnChange) {
    m_TradeRouteMinimumEndTurnChange = tradeRouteMinimumEndTurnChange;
}
}
