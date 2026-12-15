#include "GameCore/AI/CityTradeInfo.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fffbe0
void CityTradeInfo::Clear() {
    m_kFromCity.Reset();
    m_kToCity.Reset();

    m_kTradeYieldValuesForOriginCity.clear();
    const auto originCount = Definitions::GetYieldDefinitions().GetCount();
    m_kTradeYieldValuesForOriginCity.resize(originCount, FixedPointT<8>{});
    m_kTradeYieldValuesForDestinationCity.clear();
    const auto destinationCount = Definitions::GetYieldDefinitions().GetCount();
    m_kTradeYieldValuesForDestinationCity.resize(destinationCount, FixedPointT<8>{});

    m_eBestYieldForOriginCity = YieldTypes{-1};
    m_eBestYieldForDestinationCity = YieldTypes{-1};
    m_xTotalValue = 0;
}

// Linux XP2 RVA 0x20038b0
CityTradeInfo::CityTradeInfo() {
    Clear();
}

// Linux XP2 RVA 0x2003920
CityTradeInfo::~CityTradeInfo() = default;

// Linux XP2 RVA 0x2003a70
GameCore::AI::CityTradeInfo & CityTradeInfo::operator=(GameCore::AI::CityTradeInfo &&) = default;

// Linux XP2 RVA 0x21b1330
GameCore::AI::CityTradeInfo & CityTradeInfo::operator=(const GameCore::AI::CityTradeInfo &) = default;

} // namespace GameCore::AI
