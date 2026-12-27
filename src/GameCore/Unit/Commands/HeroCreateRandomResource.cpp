#include "GameCore/Unit/Commands/HeroCreateRandomResource.hpp"
#include "GameCore/Context/EditGame.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "au/GameCore/Unit/Commands/HeroCreateRandomResource.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d84b60
void HeroCreateRandomResource::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d84be0
HeroCreateRandomResource* HeroCreateRandomResource::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_CreateRandomResource.cpp",
        34, 51, 0) HeroCreateRandomResource();
}

// Linux XP2 RVA 0x2d84c50
HeroCreateRandomResource::HeroCreateRandomResource() {
    m_uiCommandTypeHash = Types::CREATE_RANDOM_RESOURCE;
    Initialize();
}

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

// Linux XP2 RVA 0x2d84f00
bool HeroCreateRandomResource::ResourceIsValidAtTarget(const Definition::Resource* resource,
                                                      const Map::Plot::Instance* plot) {
    if (!resource) return false;
    if (resource->GetResourceClassTypeHash() != 0xa3fcd07bu &&
        resource->GetResourceClassTypeHash() != 0xa9f06a65u) return false;
    if (resource->GetFrequency() <= 0 && resource->GetSeaFrequency() <= 0) return false;
    const auto* map = Context::Globals::GetMap();
    return map && map->GetResourceBuilder().CanHaveResource(
        plot, static_cast<ResourceTypes>(resource->GetCollectionIndex()), false);
}

} // namespace GameCore::Unit::Commands
