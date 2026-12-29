#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_ResourceInspire.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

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

void HeroResourceInspire::Register() {
    Manager{}.Edit().Register(Create());
}

Localization::String HeroResourceInspire::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    const int iScience = GetCurrentScaledValue(ePlayer, m_iRewardScience, true);
    const int iCulture = GetCurrentScaledValue(ePlayer, m_iRewardCulture, true);
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    text << iScience;
    text << iCulture;
    return text;
}

// Linux XP2 RVA 0x2d88b40
HeroResourceInspire* HeroResourceInspire::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Hero_ResourceInspire.cpp"),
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

} // namespace GameCore::Unit::Commands
