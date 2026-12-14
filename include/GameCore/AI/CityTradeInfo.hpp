#pragma once

#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::AI {

class CityTradeInfo {
public:
    // XP2 declaration 0x1fffbe0
    void Clear();
    // XP2 declaration 0x20038b0
    CityTradeInfo();
    // XP2 declaration 0x2003920
    ~CityTradeInfo();
    // XP2 declaration 0x2003a70
    GameCore::AI::CityTradeInfo & operator=(GameCore::AI::CityTradeInfo &&);
    // XP2 declaration 0x21b1330
    GameCore::AI::CityTradeInfo & operator=(const GameCore::AI::CityTradeInfo &);
private:
    GameCore::Player::CityID m_kFromCity;  // 0x0
    GameCore::Player::CityID m_kToCity;  // 0x8
    xp2::Type<"GameCore::AI::CityTradeInfo::YieldTradeValueList"> m_kTradeYieldValuesForOriginCity;  // 0x10
    xp2::Type<"GameCore::AI::CityTradeInfo::YieldTradeValueList"> m_kTradeYieldValuesForDestinationCity;  // 0x30
    GameCore::YieldTypes m_eBestYieldForOriginCity;  // 0x50
    GameCore::YieldTypes m_eBestYieldForDestinationCity;  // 0x54
    GameCore::FixedPoint m_xTotalValue;  // 0x58
};

} // namespace GameCore::AI
