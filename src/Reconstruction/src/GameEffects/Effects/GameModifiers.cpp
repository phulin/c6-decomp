#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustGameRealismSetting.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustTradeRouteYieldChange.h"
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
