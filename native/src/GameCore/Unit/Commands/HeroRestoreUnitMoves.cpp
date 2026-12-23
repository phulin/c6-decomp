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

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d89d70
GameCore::Unit::Commands::HeroRestoreUnitMoves::ClassParameters * HeroRestoreUnitMoves::EditParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<ClassParameters*>(parameters.get());
}

// Linux XP2 RVA 0x2d893e0
void HeroRestoreUnitMoves::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d89460
HeroRestoreUnitMoves* HeroRestoreUnitMoves::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_RestoreUnitMoves.cpp",
        35, 51, 0) HeroRestoreUnitMoves();
}

// Linux XP2 RVA 0x2d89b20
SharedParameters::InstanceRef HeroRestoreUnitMoves::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_RestoreUnitMoves.cpp",
        166, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d89d60
const HeroRestoreUnitMoves::ClassParameters* HeroRestoreUnitMoves::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d894d0
HeroRestoreUnitMoves::HeroRestoreUnitMoves() : m_iRange(1) {
    m_uiCommandTypeHash = Types::RESTORE_UNIT_MOVES;
    m_iChargesRequired = 0;
    m_bEndsTurn = false;
    m_bOneUsePerTurn = true;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iRange = static_cast<int>(command->GetProperty(0x9b2c6706u));
    }
    Initialize();
}

// Linux XP2 RVA 0x2d89560
bool HeroRestoreUnitMoves::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                                    bool bIsExclusionTest, ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    const GameCore::Map::IInstance* map = Context::Globals::GetMap();
    if (!map) return false;
    map->GetUnits();

    GameCore::PlotCoord target;
    if (kRequest.pkParameters) {
        target = GetParameters(kRequest.pkParameters)->AsLocation();
    }

    bool canStart = false;
    if (target.IsValid()) {
        const auto* plot = map->GetPlot(target);
        canStart = plot != nullptr;
        if (plot) {
            if (!PlotHasValidTarget(pkUnit, *plot)) canStart = false;
            canStart = map->GetPlotDistance(pkUnit->GetLocation(), target) <= m_iRange && canStart;
        }
    } else {
        eastl::vector<unsigned int> targetPlots;
        targetPlots.reserve(32);
        map->IterateNeighbors(location, m_iRange,
                              [pkUnit, &targetPlots](const GameCore::Map::Plot::Instance* plot) {
                                  if (plot && PlotHasValidTarget(pkUnit, *plot)) {
                                      targetPlots.push_back(plot->GetIndex());
                                  }
                              });
        if (targetPlots.size()) {
            if (pkResults) {
                pkResults->SetVariant(0x7341ab55u, &targetPlots.front(), targetPlots.size());
            }
            return true;
        }
    }

    if (pkResults && !canStart) {
        Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS");
        Reporting::AddString(*pkResults, 0x87150719u, error);
    }
    return canStart || bIsExclusionTest;
}

// Linux XP2 RVA 0x2d89810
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

// Linux XP2 RVA 0x2d89910
void HeroRestoreUnitMoves::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const auto owner = pkUnit->GetOwner();
    if (!kCommand.pkParameters) return;
    const auto location = GetParameters(kCommand.pkParameters)->AsLocation();
    if (!location.IsValid()) return;

    const auto* map = Context::Globals::GetMap();
    if (!map) return;

    const auto& units = map->GetUnits().GetUnits(location);
    auto unitID = units.begin();
    const auto end = units.end();
    for (; unitID != end; ++unitID) {
        if (unitID->GetOwner() != owner) continue;

        auto* unit = GameCore::Unit::CManager::EditUnit(*unitID);
        if (!unit) continue;

        GameCore::Unit::Manager::Edit().RestoreAttacksRemaining(unit);
        GameCore::Unit::Manager::Edit().RestoreMovement(unit->EditFormation());
        Reporting::Event::Send(Reporting::Event::Type(0x1a542b65u), unit->GetLocation(),
                               unit->GetX(), unit->GetY());
    }

    Reporting::Event::Send(Reporting::Event::Type(0x81748a58u), pkUnit->GetComponentID(),
                           pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
    HeroBaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands
