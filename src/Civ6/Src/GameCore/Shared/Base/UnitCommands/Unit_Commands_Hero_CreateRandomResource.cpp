#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_CreateRandomResource.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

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

// Linux XP2 RVA 0x2d84b60
void HeroCreateRandomResource::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d84be0
HeroCreateRandomResource* HeroCreateRandomResource::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Hero_CreateRandomResource.cpp"),
        34, 51, 0) HeroCreateRandomResource();
}

// Linux XP2 RVA 0x2d84c50
HeroCreateRandomResource::HeroCreateRandomResource() {
    m_uiCommandTypeHash = Types::CREATE_RANDOM_RESOURCE;
    Initialize();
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
