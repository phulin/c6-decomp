#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/CityTradeInfo.hpp"
#include "au/GameCore/AI/CityTradeInfo.cpp.h"

namespace GameCore::AI {



// Linux XP2 RVA 0x1fffbe0
void CityTradeInfo::Clear() {
    m_kFromCity.Reset();
    m_kToCity.Reset();

    m_kTradeYieldValuesForOriginCity.clear();
    m_kTradeYieldValuesForOriginCity.resize(Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));
    m_kTradeYieldValuesForDestinationCity.clear();
    m_kTradeYieldValuesForDestinationCity.resize(Definitions::GetYieldDefinitions().GetCount(), FixedPointT<8>(0));

    m_eBestYieldForOriginCity = static_cast<YieldTypes>(-1);
    m_eBestYieldForDestinationCity = static_cast<YieldTypes>(-1);
    m_xTotalValue = 0;
}

} // namespace GameCore::AI
