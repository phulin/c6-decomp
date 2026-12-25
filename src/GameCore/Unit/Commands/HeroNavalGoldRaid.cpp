#include "GameCore/Unit/Commands/HeroNavalGoldRaid.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Types/Functions.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "FixedPointT.hpp"
#include "FixedPointT.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Types/Vector.inl"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d88a90
GameCore::Unit::Commands::HeroNavalGoldRaid::ClassParameters * HeroNavalGoldRaid::EditParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<ClassParameters*>(parameters.get());
}

// Linux XP2 RVA 0x2d87f00
void HeroNavalGoldRaid::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d87f80
HeroNavalGoldRaid* HeroNavalGoldRaid::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_NavalGoldRaid.cpp",
        38, 51, 0) HeroNavalGoldRaid();
}

// Linux XP2 RVA 0x2d88840
SharedParameters::InstanceRef HeroNavalGoldRaid::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_NavalGoldRaid.cpp",
        210, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d88a80
const HeroNavalGoldRaid::ClassParameters* HeroNavalGoldRaid::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d87ff0
HeroNavalGoldRaid::HeroNavalGoldRaid() {
    m_uiCommandTypeHash = Types::NAVAL_GOLD_RAID;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iBaseRaidGold = static_cast<int>(command->GetProperty(0xef58e16au));
    }
    Initialize();
}

// Linux XP2 RVA 0x2d88070
bool HeroNavalGoldRaid::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                                 bool bIsExclusionTest, ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    bool bValidTarget = false;
    GameCore::PlotCoord kSourceLocation(pkUnit->GetLocation());
    const auto* pkMap = Context::Globals::GetMap();
    if (!pkMap) return false;
    pkMap->GetUnits();
    const int iRange = 1;

    GameCore::PlotCoord kTargetLocation;
    if (kRequest.pkParameters) {
        kTargetLocation = GetParameters(kRequest.pkParameters)->AsLocation();
    }

    if (!kTargetLocation.IsValid()) {
        eastl::vector<unsigned int> aTargetPlots;
        aTargetPlots.reserve(32);

        auto iterateLocalPlotsFcn = [pkUnit, &aTargetPlots](const GameCore::Map::Plot::Instance* plot) {
            if (plot && PlotHasValidTarget(pkUnit, *plot)) {
                aTargetPlots.push_back(plot->GetIndex());
            }
        };
        pkMap->IterateNeighbors(kSourceLocation, iRange, iterateLocalPlotsFcn);

        if (aTargetPlots.size() > 0) {
            if (pkResults) {
                pkResults->SetVariant(0x7341ab55u, &aTargetPlots.front(), aTargetPlots.size());
            }
            return true;
        }
    } else {
        bValidTarget = true;
        const auto* pTargetPlot = pkMap->GetPlot(kTargetLocation);
        if (!pTargetPlot || !PlotHasValidTarget(pkUnit, *pTargetPlot)) {
            bValidTarget = false;
        }
        if (pkMap->GetPlotDistance(pkUnit->GetLocation(), kTargetLocation) > iRange) {
            bValidTarget = false;
        }
    }

    if (!bValidTarget && pkResults) {
        Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NO_TARGETS");
        Reporting::AddString(*pkResults, 0x87150719u, error);
    }
    return bValidTarget || bIsExclusionTest;
}

// Linux XP2 RVA 0x2d88310
bool HeroNavalGoldRaid::PlotHasValidTarget(const GameCore::Unit::Instance* pkUnit,
                                            const GameCore::Map::Plot::Instance& kPlot) {
    const auto& kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto& kPlayerVis = kPlayer.GetVisibility();
    if (!kPlayerVis.IsVisible(kPlot.GetLocation())) return false;

    const auto* pkMap = GameCore::Context::Globals::GetMap();
    if (!pkMap) return false;
    const auto& kMapUnits = pkMap->GetUnits();
    const auto uiLayerID = pkUnit->GetLocationLayer();
    const auto& kPlotUnits = kMapUnits.GetUnits(kPlot.GetLocation(), uiLayerID);
    for (const auto& kTargetUnitID : kPlotUnits) {
        const auto& kDiplomacy = kPlayer.GetDiplomacy();
        if (!kDiplomacy.IsAtWarWith(kTargetUnitID.GetOwner())) continue;

        const auto* pkTargetUnit = GameCore::Unit::CManager::GetUnit(kTargetUnitID);
        if (!pkTargetUnit) continue;
        if (!pkTargetUnit->IsCombat()) continue;
        if (pkTargetUnit->GetDomain() == static_cast<GameCore::DomainTypes>(0)) return true;
    }

    const auto ePlotImprovement = kPlot.GetImprovementType();
    if (ePlotImprovement != static_cast<GameCore::ImprovementTypes>(-1)) {
        const auto eBarbarianCampHash = static_cast<GameCore::ImprovementTypes>(
            GameCore::Utilities::MakeHash("IMPROVEMENT_BARBARIAN_CAMP"));
        const auto eBarbarianImprovementType = GameCore::Types::GetIndexT<GameCore::ImprovementTypes>(
            GameCore::HashID(static_cast<int>(eBarbarianCampHash)));
        if (ePlotImprovement == eBarbarianImprovementType) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d88480
void HeroNavalGoldRaid::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const auto location = GetParameters(kCommand.pkParameters)->AsLocation();
    if (!location.IsValid()) return;
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;

    auto& player = GameCore::Context::Globals::EditPlayer(pkUnit->GetOwner());
    const auto& unitContainer = map->GetUnits();
    const auto layer = pkUnit->GetLocationLayer();
    const auto& occupants = unitContainer.GetUnits(location, layer);
    bool hasLandUnit = false;
    if (occupants.size()) {
        auto unit = occupants.begin();
        const auto end = occupants.end();
        for (; unit != end; ++unit) {
            const auto* target = GameCore::Unit::CManager::GetUnit(*unit);
            if (!target) continue;
            if (target->GetDomain() != static_cast<GameCore::DomainTypes>(0)) continue;

            auto* editTarget = GameCore::Unit::CManager::EditUnit(*unit);
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x202a89ddu), pkUnit->GetComponentID(),
                editTarget->GetLocation(), editTarget->GetX(), editTarget->GetY());
            GameCore::Unit::Manager::Edit().ChangeDamage(editTarget, 50, player.GetID());
            hasLandUnit = true;
            break;
        }
    }

    if (!hasLandUnit) {
        auto& clans = GameCore::Barbarian::Manager::Edit().EditClansManager();
        if (clans.IsActive()) {
            clans.ClearCamp(location, pkUnit->GetOwner(), pkUnit);
        } else {
            auto* plot = GameCore::Context::Globals::EditMap()->EditPlot(location);
            GameCore::Rules::Improvements::Get().UnitActivateImprovement(pkUnit, plot);
        }
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x202a89ddu), pkUnit->GetComponentID(), location,
            location.x, location.y);
    }
    const int gold = GetCurrentScaledValue(player.GetID(), m_iBaseRaidGold, true);
    player.GrantYield(GameCore::YIELD_GOLD, FixedPointT<8>(gold));
    Localization::String message = Localization::Lookup("LOC_WORLD_GOLD_INCREASE_FLOATER");
    message << gold;
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x45b517d6u, 0), pkUnit->GetComponentID(),
        pkUnit->GetLocation(), message);

    HeroBaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d887d0
Localization::String HeroNavalGoldRaid::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    const int iGold = GetCurrentScaledValue(ePlayer, m_iBaseRaidGold, true);
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    text << iGold;
    return text;
}

} // namespace GameCore::Unit::Commands
