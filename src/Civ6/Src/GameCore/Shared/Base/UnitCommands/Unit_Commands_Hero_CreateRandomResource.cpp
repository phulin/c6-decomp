#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_CreateRandomResource.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "au/GameCore/Unit/Commands/HeroCreateRandomResource.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d84ca0
bool HeroCreateRandomResource::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                                        bool bIsExclusionTest, ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    bool bCanStartNow = false;
    eastl::vector<Localization::String> errors;
    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    const auto* map = Context::Globals::GetMap();
    if (!map) return false;

    const auto* plot = map->GetPlot(location);
    if (!plot) return false;

    bool bValidLocation = true;
    if (plot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
        Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_OWNED_PLOT");
        errors.push_back(error);
        bValidLocation = false;
    } else if (plot->GetResourceType() != static_cast<GameCore::ResourceTypes>(-1)) {
        Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_ON_RESOURCE");
        errors.push_back(error);
        bValidLocation = false;
    } else if (plot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1)) {
        Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_ON_IMPROVEMENT");
        errors.push_back(error);
        bValidLocation = false;
    } else {
        bool bFoundResource = false;
        for (auto* const pkResourceInfo : Definitions::GetResourceDefinitions()) {
            if (ResourceIsValidAtTarget(pkResourceInfo, plot)) {
                bFoundResource = true;
                break;
            }
        }

        if (!bFoundResource) {
            Localization::String error("LOC_UNITCOMMAND_FAILURE_HERO_NO_VALID_RESOURCES");
            errors.push_back(error);
            bValidLocation = false;
        }
    }

    bCanStartNow = bValidLocation;
    if (!bCanStartNow && pkResults) {
        if (errors.size() > 0) {
            for (Localization::String text : errors) {
                Reporting::AddString(*pkResults, 0x87150719u, text);
            }
        }
    }

    return bCanStartNow || bIsExclusionTest;
}

// Linux XP2 RVA 0x2d84f80
void HeroCreateRandomResource::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    const auto* map = Context::Globals::GetMap();
    if (!map) return;

    const auto* plot = map->GetPlot(location);
    if (!plot) return;

    const bool restrict = GameCore::Game::Economic::Manager::Get().IsActive();
    GameCore::Utilities::WeightedVector<GameCore::ResourceTypes, 1> choices;
    auto resourceType = static_cast<GameCore::ResourceTypes>(-1);
    for (auto* const pkResourceInfo : Definitions::GetResourceDefinitions()) {
        if (restrict && map->GetResourceCount(
                            static_cast<GameCore::ResourceTypes>(pkResourceInfo->GetCollectionIndex())) <= 0) continue;
        if (!ResourceIsValidAtTarget(pkResourceInfo, plot)) continue;

        int iWeight = 100;
        int iRandomVariance = Context::Globals::GetGame()->GetRandNum(
                                  20, "[HeroCreateRandomResource::Start] Random Weight Variance") - 10;
        iWeight += iRandomVariance;
        choices.push_back(
            static_cast<GameCore::ResourceTypes>(pkResourceInfo->GetCollectionIndex()), iWeight);
    }

    auto rndFcn = fastdelegate::MakeDelegate(Context::Globals::EditGame(),
                                             &GameCore::Game::Instance::GetRandNum);
    resourceType = choices.ChooseByWeight(
        &rndFcn, "[HeroCreateRandomResource::Start] Selecting ResourceType by weight");
    if (resourceType != static_cast<GameCore::ResourceTypes>(-1)) {
        auto* editMap = Context::Globals::EditMap();
        auto* editPlot = editMap->EditPlot(location);
        editMap->GetResourceBuilder().SetResourceType(editPlot, resourceType, 1);

        Reporting::Event::Send(
            0x869c969eu, pkUnit->GetComponentID(), pkUnit->GetLocation(),
            editPlot->GetX(), editPlot->GetY());
        Reporting::Event::Send(
            0x81748a58u, pkUnit->GetComponentID(), pkUnit->GetLocation(),
            pkUnit->GetX(), pkUnit->GetY());
        HeroBaseHandler::Start(pkUnit, kCommand);
    }
}

} // namespace GameCore::Unit::Commands
