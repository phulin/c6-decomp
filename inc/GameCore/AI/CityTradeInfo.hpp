#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/YieldTypes.hpp"

namespace GameCore::AI {

class CityTradeInfo {
    using YieldTradeValueList = eastl::vector<FixedPointT<8>, eastl::allocator>;
public:
    GameCore::Player::CityID m_kFromCity;
    GameCore::Player::CityID m_kToCity;
    GameCore::AI::CityTradeInfo::YieldTradeValueList m_kTradeYieldValuesForOriginCity;
    GameCore::AI::CityTradeInfo::YieldTradeValueList m_kTradeYieldValuesForDestinationCity;
    GameCore::YieldTypes m_eBestYieldForOriginCity;
    GameCore::YieldTypes m_eBestYieldForDestinationCity;
    GameCore::FixedPoint m_xTotalValue;
    // XP2 declaration 0x20038b0
    CityTradeInfo();
    // XP2 declaration 0x1fffbe0
    void Clear();
};

} // namespace GameCore::AI
