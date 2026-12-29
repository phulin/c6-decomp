#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_ResourceInspire.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/HeroResourceInspire.cpp.h"

namespace GameCore { extern YieldTypes YIELD_CULTURE, YIELD_SCIENCE; }

namespace GameCore::Unit::Commands {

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

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

void HeroResourceInspire::Register() {
    Manager{}.Edit().Register(Create());
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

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
