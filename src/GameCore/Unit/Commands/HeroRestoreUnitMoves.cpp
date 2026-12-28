#include "GameCore/Unit/Commands/HeroRestoreUnitMoves.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/HeroRestoreUnitMoves.cpp.h"

namespace GameCore::Unit::Commands {



















} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

bool HeroRestoreUnitMoves::PlotHasValidTarget(const GameCore::Unit::Instance* pkUnit,
                                              const GameCore::Map::Plot::Instance& kPlot) {
    if (!kPlot.GetUnitCount()) return false;

    const auto* map = Context::Globals::GetMap();
    if (!map) return false;

    const auto& unitContainer = map->GetUnits();
    const auto layer = pkUnit->GetLocationLayer();
    const auto location = kPlot.GetLocation();
    const auto& units = unitContainer.GetUnits(location, layer);
    auto unit = units.begin();
    const auto end = units.end();
    for (; unit != end; ++unit) {
        if (unit->GetOwner() != pkUnit->GetOwner()) continue;
        if (unit->GetID() == pkUnit->GetID()) continue;

        const auto* target = GameCore::Unit::CManager::GetUnit(*unit);
        if (target && target->HasMoved()) return true;
    }
    return false;
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

SharedParameters::InstanceRef HeroRestoreUnitMoves::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_RestoreUnitMoves.cpp",
        166, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Commands
