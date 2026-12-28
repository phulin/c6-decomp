#include "GameCore/Unit/Commands/HeroForceLevyMilitary.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "FixedPointT.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Commands/HeroForceLevyMilitary.cpp.h"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Unit::Commands {











// Linux XP2 RVA 0x2d86390
void HeroForceLevyMilitary::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;

    const auto* plot = map->GetPlot(location);
    if (!plot) return;

    auto& ownerPlayer = GameCore::Context::Globals::EditPlayer(pkUnit->GetOwner());
    const auto cost = ownerPlayer.GetInfluence().GetLevyMilitaryCost(plot->GetOwner());
    const GameCore::FixedPoint amount(cost);
    ownerPlayer.GrantYield(GameCore::YIELD_GOLD, amount);
    ownerPlayer.EditInfluence().LevyMilitary(plot->GetOwner());

    GameCore::Reporting::Event::Send(
        0xfe5ae7d7u, pkUnit->GetComponentID(),
        pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
    HeroBaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands
