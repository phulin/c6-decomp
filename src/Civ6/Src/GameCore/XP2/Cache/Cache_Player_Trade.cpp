#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "au/GameCore/Cache/Player/Trade.cpp.h"
#include <cstring>
#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameCore/Cache/Player/TradeUpdate.cpp.h"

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

Trade::~Trade() = default;

} // namespace GameCore::Cache::Player

void GameCore::Cache::Player::Trade::Uninitialize() {
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27eedc0
void Trade::Initialize(const GameCore::Player::Trade* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27eedd0
void Trade::Update(const GameCore::Player::Trade* pkSource, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::PlayerTrade::Reflection::Variants1 kVariants;
        std::memset(static_cast<void*>(&kVariants), 0, sizeof(kVariants));
        Fill(pkSource, &kVariants);
    }
    Fill(pkSource, &m_Variants);
}

// Linux XP2 RVA 0x27eee60
void Trade::Fill(const GameCore::Player::Trade* pkTrade, GameCore::PlayerTrade::Reflection::Variants1* pkBuffer) {
    pkBuffer->m_iNumOutgoingRoutes = pkTrade->CountOutgoingRoutes();
    pkBuffer->m_iOutgoingRouteCapacity = pkTrade->GetOutgoingRouteCapacity();
    pkBuffer->m_iFavorPerTurnFromTradingPartners = pkTrade->CalcFavorPerTurnFromTradePartners();
    pkBuffer->m_iLandRangeRefuel = pkTrade->GetLandRangeRefuel();
    pkBuffer->m_iWaterRangeRefuel = pkTrade->GetWaterRangeRefuel();
    const uint uiYields = Definitions::GetYieldDefinitions().GetCount();
    pkBuffer->m_axInternationalYieldMultipliers.resize(uiYields);
    for (uint i = 0; i < uiYields; ++i)
        pkBuffer->m_axInternationalYieldMultipliers[i] = pkTrade->GetInternationalYieldModifier(static_cast<YieldTypes>(i));
}

} // namespace GameCore::Cache::Player
