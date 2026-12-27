#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/CityTradeInfo.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20038b0
CityTradeInfo::CityTradeInfo() {
    Clear();
}

// Linux XP2 RVA 0x1fffbe0
void CityTradeInfo::Clear() {
    m_kFromCity.Reset();
    m_kToCity.Reset();

    m_kTradeYieldValuesForOriginCity.clear();
    const auto originCount = Definitions::GetYieldDefinitions().GetCount();
    m_kTradeYieldValuesForOriginCity.resize(originCount, FixedPointT<8>(0));
    m_kTradeYieldValuesForDestinationCity.clear();
    const auto destinationCount = Definitions::GetYieldDefinitions().GetCount();
    m_kTradeYieldValuesForDestinationCity.resize(destinationCount, FixedPointT<8>(0));

    m_eBestYieldForOriginCity = static_cast<YieldTypes>(-1);
    m_eBestYieldForDestinationCity = static_cast<YieldTypes>(-1);
    m_xTotalValue = 0;
}

} // namespace GameCore::AI
