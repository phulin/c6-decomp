#include "FixedPointT.inl"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameEffects/Effects/AdjustGameRealismSetting.hpp"
#include "GameEffects/Effects/AdjustTradeRouteYieldChange.hpp"
#include "au/GameEffects/Effects/GameModifiers.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0530
bool AdjustGameRealismSetting::Apply(GameEffects::GameReference object) {
    GameCore::Game::RandomEvents::Edit().SetRealism(GameCore::RealismSettingTypes(m_Setting));
    return true;
}

// Linux XP2 RVA 0x23a8ae0
bool AdjustTradeRouteYieldChange::Apply(GameCore::Trade::Route & route) {
    if (m_AffectOrigin) route.AdjustOriginYieldAmount(m_Yield, GameCore::FixedPoint(m_Amount));
    if (m_AffectDestination) route.AdjustDestinationYieldAmount(m_Yield, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a8b50
bool AdjustTradeRouteYieldChange::Remove(GameCore::Trade::Route & route) {
    if (m_AffectOrigin) route.AdjustOriginYieldAmount(m_Yield, GameCore::FixedPoint(-m_Amount));
    if (m_AffectDestination) route.AdjustDestinationYieldAmount(m_Yield, GameCore::FixedPoint(-m_Amount));
    return true;
}

} // namespace GameEffects::Effects
