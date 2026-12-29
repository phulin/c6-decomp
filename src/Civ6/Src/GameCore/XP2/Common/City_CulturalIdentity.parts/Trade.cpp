#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "au/GameCore/City/CulturalIdentity/Trade.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x2875b90
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const {
    GameCore::PlayerTypes ePlayer = GetCity().GetOwner();
    FixedPoint xIdentityPerTurnFromTradeRoutes(0);
    const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
    FixedPoint xIdentityPerDomesticRoute = kPlayer.GetCulturalIdentity()
        .GetIdentityPerTurnForDomesticTradeRouteOrigin();
    if (xIdentityPerDomesticRoute != FixedPoint(0)) {
        GetCity().GetTrade().IterateOutgoingRoutes(
            [ePlayer, xIdentityPerDomesticRoute, &xIdentityPerTurnFromTradeRoutes](
                    const GameCore::Trade::Route& kRoute) {
                if (kRoute.GetDestinationCity().GetOwner() == ePlayer)
                    xIdentityPerTurnFromTradeRoutes += xIdentityPerDomesticRoute;
            });
    }
    return xIdentityPerTurnFromTradeRoutes;
}

} // namespace GameCore::City
