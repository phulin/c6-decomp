#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Reconstruction/inc/GameCore/Rules/Appeal/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Appeal_Shared.h"

namespace GameCore::Rules::Appeal {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bd3460
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Appeal.cpp"),
            42, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bd34e0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bd34f0
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0x997e7b28) return true;
    return false;
}

// Linux XP2 RVA 0x2bd3510
bool Instance::IsFinalKindOf(uint type) const { return type == 0x997e7b28; }

// Linux XP2 RVA 0x2bd3550
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bd3570
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bd3590
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bd35c0
int Instance::GetAppeal(const GameCore::Map::Plot::Instance* plot) {
    int total = 0;
    const auto* attributes = &plot->GetCityAttributes();
    const auto* city = GameCore::City::CManager::GetCity(attributes->GetOwningCity());
    if (city) total += city->GetGrowth().GetExtraAppeal();
    if (plot->IsNaturalWonder()) {
        total += 5;
        return total;
    }
    if (plot->IsWater()) return 0;
    if (plot->IsMountain()) {
        total += 4;
        return total;
    }
    if (plot->IsRiver() || plot->IsLake()) ++total;
    if (city) {
        const auto* district = GameCore::City::CManager::GetDistrict(attributes->GetDistrict());
        if (district && district->IsComplete() && district->IsPillaged()) --total;
    }
    if (plot->IsImprovementPillaged()) --total;

    // Linux XP2 RVA 0x2bd3ab0
    const auto accumulateAdjacent = [&total](const GameCore::Map::Plot::Instance* adjacent) {
        const auto& adjacentAttributes = adjacent->GetCityAttributes();
        const auto* district = GameCore::City::CManager::GetDistrict(adjacentAttributes.GetDistrict());
        const auto* adjacentCity = GameCore::City::CManager::GetCity(adjacentAttributes.GetOwningCity());
        if (district && adjacentCity) {
            const auto districtType = district->GetType();
            const auto* definition = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint>(districtType));
            if (definition) {
                const auto wonder = adjacentAttributes.GetWonderType();
                if (wonder != GameCore::BuildingTypes::NO_BUILDING) {
                    if (adjacentCity->GetBuildings().HasBuilding(wonder)) total += definition->GetAppeal();
                } else if (district->IsComplete()) {
                    total += definition->GetAppeal();
                    if (district->IsPillaged()) --total;
                }
            }
        }

        const auto feature = adjacent->GetFeatureType();
        if (feature != GameCore::FeatureTypes::NO_FEATURE) {
            const auto* definition = GameCore::Definitions::GetFeatureDefinitions().At(static_cast<uint>(feature));
            if (definition) {
                total += definition->GetAppeal();
                if (adjacentCity) total += adjacentCity->GetGrowth().GetFeatureAppealModifier(feature);
            }
        }
        const auto terrain = adjacent->GetTerrainType();
        if (terrain != GameCore::TerrainTypes::NO_TERRAIN) {
            const auto* definition = GameCore::Definitions::GetTerrainDefinitions().At(static_cast<uint>(terrain));
            if (definition) total += definition->GetAppeal();
        }
        if (adjacent->IsImprovementPillaged()) --total;
        const auto improvement = adjacent->GetImprovementType();
        if (improvement != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
            const auto* definition = GameCore::Definitions::GetImprovementDefinitions().At(static_cast<uint>(improvement));
            if (definition) total += definition->GetAppeal();
        }
        if (adjacentCity) {
            const auto owner = adjacentCity->GetOwner();
            const auto* governor = GameCore::Player::Governors::Get(owner).GetAssignedGovernor(adjacentCity);
            if (governor && governor->IsEstablished()) {
                const auto bonus = governor->GetFeatureNoImprovementAppealModifier();
                if (feature != GameCore::FeatureTypes::NO_FEATURE &&
                    improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT && bonus > 0)
                    total += governor->GetFeatureNoImprovementAppealModifier();
            }
        }
    };
    GameCore::Map::GetInstance().IterateRing(plot, 1, accumulateAdjacent);

    if (plot->HasFeatureBeenAdded()) return total;
    const auto feature = plot->GetFeatureType();
    const auto owner = plot->GetOwner();
    if (feature == GameCore::FeatureTypes::NO_FEATURE || owner == GameCore::PlayerTypes::NO_PLAYER) return total;
    const auto* featureDefinition = GameCore::Definitions::GetFeatureDefinitions().At(static_cast<uint>(feature));
    if (!featureDefinition) return total;
    const auto* civic = featureDefinition->GetAddCivicReference();
    if (!civic) return total;
    const auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(owner);
    const auto& culture = player.GetCulture();
    if (culture.HasCivic(static_cast<GameCore::CivicTypes>(civic->GetCollectionIndex())) ||
        culture.HasFeaturesModifiedUnlock(feature)) ++total;
    return total;
}

// Linux XP2 RVA 0x2bd37f0
void Instance::UpdateOnly(GameCore::Map::Plot::Instance* plot) {
    if (!plot) return;
    const int value = GetAppeal(plot);
    if (value == plot->GetCachedAppeal()) return;
    plot->SetAppeal(value);
    GameCore::Context::Globals::GetGame()->GetSignals().OnPlotAppealChanged.Dispatch(plot, value);
    GameCore::Reporting::Event::Send(0x359703a2, plot->GetLocation());
}

// Linux XP2 RVA 0x2bd3870
void Instance::Update(GameCore::Map::Plot::Instance* plot) {
    if (!plot) return;
    UpdateOnly(plot);
    const auto center = plot->GetLocation();
    auto& map = GameCore::Map::EditInstance();
    for (int direction = 0; direction < 6; ++direction) {
        const auto location = map.GetAdjacentPlotLocation(center, static_cast<GameCore::DirectionTypes>(direction));
        if (location.IsValid()) UpdateOnly(map.EditPlot(location));
    }
}

// Linux XP2 RVA 0x2bd3900
void Instance::Update(GameCore::PlotCoord location) {
    if (location.IsValid()) Update(GameCore::Map::EditInstance().EditPlot(location));
}

// Linux XP2 RVA 0x2bd3930
void Instance::UpdateAndTestAdjacent(
    GameCore::Map::Plot::Instance* plot,
    std::function<bool(const GameCore::Map::Plot::Instance*)> test) {
    if (!plot) return;
    const auto center = plot->GetLocation();
    auto& map = GameCore::Map::EditInstance();
    for (int direction = 0; direction < 6; ++direction) {
        const auto location = map.GetAdjacentPlotLocation(center, static_cast<GameCore::DirectionTypes>(direction));
        if (!location.IsValid()) continue;
        auto* adjacent = map.EditPlot(location);
        if (!adjacent) continue;
        UpdateOnly(adjacent);
        if (test(adjacent)) UpdateOnly(adjacent);
    }
}

// Linux XP2 RVA 0x2bd3520
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Appeal

// Linux XP2 RVA 0x2bd3560
void GameCore::Rules::Appeal::Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2bd3580
void GameCore::Rules::Appeal::Instance::InitializePostLoad() {
}
