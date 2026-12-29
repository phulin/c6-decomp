#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantEnvoy.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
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

namespace GameCore::Unit::Commands {

HeroBaseHandler::TargetResult HeroGrantEnvoy::AnalyzePlotTarget(const GameCore::Unit::Instance* unit,
                                                               const Map::Plot::Instance& plot) {
    if (plot.IsCity()) {
        const auto& owner = Context::Globals::GetPlayer(plot.GetOwner());
        if (!owner.IsMinor()) return NO_TARGET;
        const auto& diplomacy = owner.GetDiplomacy();
        if (diplomacy.IsAtWarWith(unit->GetOwner())) return INVALID_CITY_AT_WAR;
        const auto owningCity = plot.GetCityAttributes().GetOwningCity();
        if (City::CManager::GetCity(owningCity)) return VALID_CITY;
    }
    return NO_TARGET;
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

Localization::String HeroGrantEnvoy::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    const int iFaith = GetCurrentScaledValue(ePlayer, m_iSuzerainFaith, true);
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    text << iFaith;
    return text;
}

} // namespace GameCore::Unit::Commands
