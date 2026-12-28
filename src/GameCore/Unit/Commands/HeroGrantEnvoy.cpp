#include "GameCore/Unit/Commands/HeroGrantEnvoy.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "FixedPointT.hpp"
#include "FixedPointT.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/HeroGrantEnvoy.cpp.h"

namespace GameCore { extern YieldTypes YIELD_FAITH; }

namespace GameCore::Unit::Commands {











// Linux XP2 RVA 0x2d86970
void HeroGrantEnvoy::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;

    for (int direction = 0; direction < 6; ++direction) {
        const auto* plot = map->GetAdjacentPlot(location, static_cast<GameCore::DirectionTypes>(direction));
        if (!plot || AnalyzePlotTarget(pkUnit, *plot) != VALID_CITY) continue;

        const auto owner = pkUnit->GetOwner();
        auto& ownerPlayer = GameCore::Context::Globals::EditPlayer(owner);
        auto& minorPlayer = GameCore::Context::Globals::EditPlayer(plot->GetOwner());
        if (minorPlayer.EditInfluence().GetSuzerain() == pkUnit->GetOwner()) {
            const int faith = GetCurrentScaledValue(ownerPlayer.GetID(), m_iSuzerainFaith, true);
            ownerPlayer.GrantYield(GameCore::YIELD_FAITH, GameCore::FixedPoint(faith));

            Localization::String floater = Localization::Lookup("LOC_WORLD_FAITH_INCREASE_FLOATER");
            floater << faith;
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x45b517d6u, 0), pkUnit->GetComponentID(),
                pkUnit->GetLocation(), floater);
        }

        GameCore::Reporting::Event::Send(0x956ea850u,
                                         plot->GetLocation(), plot->GetX(), plot->GetY());
        ownerPlayer.EditInfluence().GiveFreeTokenToPlayer(minorPlayer.GetID());
        break;
    }

    GameCore::Reporting::Event::Send(
        0x81748a58u, pkUnit->GetComponentID(),
        pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
    HeroBaseHandler::Start(pkUnit, kCommand);
}



} // namespace GameCore::Unit::Commands
