#pragma once

#include "XP2/Types.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/CityID.hpp"
#include <EASTL/vector.h>

namespace GameCore::AI {

class CityTradeInfo {
public:
    void Clear();
    CityTradeInfo();
    ~CityTradeInfo();
    GameCore::AI::CityTradeInfo & operator=(GameCore::AI::CityTradeInfo &&);
    // XP2 declaration 0x21b1330
    GameCore::AI::CityTradeInfo & operator=(const GameCore::AI::CityTradeInfo &);
private:
    friend struct CityTradeInfoTest;
    friend struct TradeKnowledgeTest;
    friend class TradeKnowledge;
    friend struct ValueManager;
    using YieldTradeValueList = eastl::vector<FixedPointT<8>>;
    GameCore::Player::CityID m_kFromCity;  // 0x0
    GameCore::Player::CityID m_kToCity;  // 0x8
    YieldTradeValueList m_kTradeYieldValuesForOriginCity;  // 0x10
    YieldTradeValueList m_kTradeYieldValuesForDestinationCity;  // 0x30
    GameCore::YieldTypes m_eBestYieldForOriginCity;  // 0x50
    GameCore::YieldTypes m_eBestYieldForDestinationCity;  // 0x54
    FixedPointT<8> m_xTotalValue;  // 0x58
};

} // namespace GameCore::AI
