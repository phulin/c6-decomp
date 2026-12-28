#include "FixedPointT.inl"
#include "GameCore/Cache/Player/Trade.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerTrade/EventStream/Entry.hpp"
#include "GameCore/Player/Trade.hpp"
#include "au/GameCore/Cache/Player/Trade.cpp.h"



namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27eeda0
Trade::Trade(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27eef20
void Trade::Update(const GameCore::Cache::PlayerTrade::EventStream::Entry & kEventData, bool) {
    m_Variants = kEventData.m_kVariants;
}





// Linux XP2 RVA 0x27eef50
int Trade::CalcFavorPerTurnFromTradePartners() const {
    return m_Variants.m_iFavorPerTurnFromTradingPartners;
}

// Linux XP2 RVA 0x27eef60
int Trade::GetLandRangeRefuel() const {
    return m_Variants.m_iLandRangeRefuel;
}

// Linux XP2 RVA 0x27eef70
int Trade::GetWaterRangeRefuel() const {
    return m_Variants.m_iWaterRangeRefuel;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {


} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {



} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

}

namespace GameCore::Cache::Player {

Trade::~Trade() = default;

} // namespace GameCore::Cache::Player

void GameCore::Cache::Player::Trade::Uninitialize() {
}
