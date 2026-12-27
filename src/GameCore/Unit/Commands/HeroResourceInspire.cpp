#include "GameCore/Definition/Resource.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Unit/Commands/HeroResourceInspire.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "FixedPointT.hpp"
#include "FixedPointT.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/HeroResourceInspire.cpp.h"

namespace GameCore { extern YieldTypes YIELD_CULTURE, YIELD_SCIENCE; }

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d88ac0
void HeroResourceInspire::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d88b40
HeroResourceInspire* HeroResourceInspire::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_ResourceInspire.cpp",
        34, 51, 0) HeroResourceInspire();
}

// Linux XP2 RVA 0x2d88bb0
HeroResourceInspire::HeroResourceInspire() {
    m_uiCommandTypeHash = Types::RESOURCE_INSPIRE;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iRewardScience = static_cast<int>(command->GetProperty(0xb831a0ccu));
        m_iRewardCulture = static_cast<int>(command->GetProperty(0x698f0d8fu));
    }
    Initialize();
}

// Linux XP2 RVA 0x2d88c40
bool HeroResourceInspire::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                                   bool bIsExclusionTest, ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    const auto* map = Context::Globals::GetMap();
    if (!map) return false;

    const auto* plot = map->GetPlot(location);
    if (!plot) return false;

    return PlotHasValidTarget(pkUnit, *plot, pkResults) || bIsExclusionTest;
}

// Linux XP2 RVA 0x2d88cc0
bool HeroResourceInspire::PlotHasValidTarget(const GameCore::Unit::Instance* pkUnit,
                                             const GameCore::Map::Plot::Instance& kPlot,
                                             ResultsType* pkResults) {
    const auto& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto& visibility = player.GetVisibility();
    if (!visibility.IsVisible(kPlot.GetLocation())) return false;

    eastl::vector<Localization::String> errors;
    const auto resourceType = kPlot.GetResourceType();
    bool canStart = true;
    if (resourceType != static_cast<GameCore::ResourceTypes>(-1)) {
        if (kPlot.IsCity()) {
            if (pkResults) {
                Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_ON_CITY_CENTER");
                errors.push_back(error);
            }
            canStart = false;
        }

        const auto* resource = Definitions::GetResourceDefinitions().At(
            static_cast<unsigned int>(resourceType));
        if (!resource) return false;
        const auto resourceClass = resource->GetResourceClassTypeHash();
        if (resourceClass != 0xa3fcd07bu && resourceClass != 0xa9f06a65u) {
            if (pkResults) {
                Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NOT_ON_LUXURY_OR_BONUS_RESOURCE");
                errors.push_back(error);
            }
            canStart = false;
        }

        if (kPlot.GetOwner() != static_cast<GameCore::PlayerTypes>(-1) &&
            (player.GetDiplomacy().HasAllied(kPlot.GetOwner()) ||
             player.GetDiplomacy().HasPermanentAlliance(kPlot.GetOwner()))) {
            if (pkResults) {
                Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_ON_ALLIED_PLOT");
                errors.push_back(error);
            }
            canStart = false;
        }
    } else {
        if (pkResults) {
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NOT_ON_LUXURY_OR_BONUS_RESOURCE");
            errors.push_back(error);
        }
        canStart = false;
    }

    if (!canStart && pkResults && errors.size()) {
        auto error = errors.begin();
        const auto end = errors.end();
        for (; error != end; ++error) {
            Localization::String text(*error);
            Reporting::AddString(*pkResults, 0x87150719u, text);
        }
    }
    return canStart;
}

// Linux XP2 RVA 0x2d88f50
void HeroResourceInspire::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    auto* map = Context::Globals::EditMap();
    auto* plot = map->EditPlot(location);
    map->GetResourceBuilder().SetResourceType(plot, static_cast<GameCore::ResourceTypes>(-1), 0);
    if (plot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1)) {
        map->GetImprovementBuilder().SetImprovementType(
            plot, static_cast<GameCore::ImprovementTypes>(-1), static_cast<GameCore::PlayerTypes>(-1),
            static_cast<GameCore::DirectionTypes>(-1), false);
    }

    const int science = GetCurrentScaledValue(pkUnit->GetOwner(), m_iRewardScience, true);
    const int culture = GetCurrentScaledValue(pkUnit->GetOwner(), m_iRewardCulture, true);
    auto& player = Context::Globals::EditPlayer(pkUnit->GetOwner());
    if (science > 0) {
        player.GrantYield(GameCore::YIELD_SCIENCE, FixedPointT<8>(science));
        Localization::String floater = Localization::Lookup("LOC_WORLD_SCIENCE_INCREASE_FLOATER");
        floater << science;
        Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u, 0), pkUnit->GetComponentID(),
                               pkUnit->GetLocation(), floater);
    }

    if (culture > 0) {
        player.GrantYield(GameCore::YIELD_CULTURE, FixedPointT<8>(culture));
        Localization::String floater = Localization::Lookup("LOC_WORLD_CULTURE_INCREASE_FLOATER");
        floater << culture;
        Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u, 0), pkUnit->GetComponentID(),
                               pkUnit->GetLocation(), floater);
    }

    Reporting::Event::Send(0x81748a58u, pkUnit->GetComponentID(),
                           pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
    Reporting::Event::Send(0x1f1c4132u, location,
                           pkUnit->GetX(), pkUnit->GetY());

    if (m_iGrievances > 0) {
        const auto plotOwner = plot->GetOwner();
        if (plotOwner != static_cast<GameCore::PlayerTypes>(-1) && plotOwner != pkUnit->GetOwner()) {
            auto& diplomacy = Context::Globals::EditPlayer(plot->GetOwner()).EditDiplomacy();
            const auto owner = pkUnit->GetOwner();
            diplomacy.ApplyGrievancesFromPlayer(owner, m_iGrievances,
                                                "LOC_DIPLO_GRIEVANCE_LOG_HERO_ACTION_TERRITORY",
                                                pkUnit->GetName(), false);
        }
    }

    HeroBaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d892e0
Localization::String HeroResourceInspire::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    const int iScience = GetCurrentScaledValue(ePlayer, m_iRewardScience, true);
    const int iCulture = GetCurrentScaledValue(ePlayer, m_iRewardCulture, true);
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    text << iScience;
    text << iCulture;
    return text;
}

} // namespace GameCore::Unit::Commands
