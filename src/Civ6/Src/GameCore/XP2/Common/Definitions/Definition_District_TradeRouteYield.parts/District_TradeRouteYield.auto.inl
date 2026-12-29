#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_TradeRouteYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::District_TradeRouteYield::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::District_TradeRouteYield::SetYieldChangeAsDomesticDestination(float yieldChangeAsDomesticDestination) {
    this->m_YieldChangeAsDomesticDestination = yieldChangeAsDomesticDestination;
}
inline void GameCore::Definition::District_TradeRouteYield::SetYieldChangeAsInternationalDestination(float yieldChangeAsInternationalDestination) {
    this->m_YieldChangeAsInternationalDestination = yieldChangeAsInternationalDestination;
}
inline void GameCore::Definition::District_TradeRouteYield::SetYieldChangeAsOrigin(float yieldChangeAsOrigin) {
    this->m_YieldChangeAsOrigin = yieldChangeAsOrigin;
}
inline int32 GameCore::Definition::District_TradeRouteYield::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::District_TradeRouteYield::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline float GameCore::Definition::District_TradeRouteYield::GetYieldChangeAsOrigin() const {
    return m_YieldChangeAsOrigin;
}
inline float GameCore::Definition::District_TradeRouteYield::GetYieldChangeAsDomesticDestination() const {
    return m_YieldChangeAsDomesticDestination;
}
inline float GameCore::Definition::District_TradeRouteYield::GetYieldChangeAsInternationalDestination() const {
    return m_YieldChangeAsInternationalDestination;
}
namespace GameCore::Definition {
inline void District_TradeRouteYield::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void District_TradeRouteYield::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void District_TradeRouteYield::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }
}
namespace GameCore::Definition {
inline void District_TradeRouteYield::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void District_TradeRouteYield::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * District_TradeRouteYield::GetYieldReference() const { return m_YieldReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * District_TradeRouteYield::GetDistrictReference() const { return m_DistrictReference; }
}
namespace GameCore::Definition {
}
