#include "FixedPointT.inl"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/CulturalIdentity.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Trade/Route.hpp"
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
