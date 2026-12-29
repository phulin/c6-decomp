#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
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
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"

namespace Serialization {

static const int CurrentVersion = 10;

// Linux XP2 RVA 0x28c6190
OStream& operator<<(OStream& stream, const GameCore::City::Resources& value) {
    stream << CurrentVersion;
    stream << value.GetCity().GetComponentID();
    stream << value.m_HarvestBonusModifier;
    stream << value.m_aResourceYieldByCount;
    stream << value.m_aYieldByNumberOfResources;
    stream << value.m_iExtraAccumulationModifier;
    stream << value.m_iExtraAccumulationForStrategicDiversityModifier;
    stream << value.m_iExtraAmenityModifier;
    WriteIndexHashArray(stream, value.m_aiExtraAccumulationTerrainModifier.data(),
                        GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexHashArray(stream, value.m_aiExtraAccumulationSpecificResourceModifier.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x28c6270
IStream& operator>>(IStream& stream, GameCore::City::Resources& value) {
    int version;
    stream >> version;

    GameCore::Player::ComponentID cityID;
    stream >> cityID;
    value.Initialize(GameCore::City::CManager::EditCity(cityID));

    if (version <= 2) {
        if (version == 2) {
            Types::Vector<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >,
                          Types::LinearAlloc::Default<1, 0> > v;
            int numResources = static_cast<int>(
                GameCore::Definitions::GetResourceDefinitions().GetCount());
            v.resize(numResources);
            for (auto& vOwnership : v) {
                int zero = 0;
                vOwnership.resize(3, zero);
            }
            ReadIndexHashArray(stream, v.data(),
                               GameCore::Definitions::GetResourceDefinitions());
        } else {
            Types::Vector<int, Types::LinearAlloc::Default<1, 0> > v;
            int numResources =
                GameCore::Definitions::GetResourceDefinitions().GetCount();
            int zero = 0;
            v.resize(numResources, zero);
            ReadIndexHashArray(stream, v.data(),
                               GameCore::Definitions::GetResourceDefinitions());
        }
    }

    ReadVersioned(stream, value.m_HarvestBonusModifier, version, 4, 0);
    if (version >= 9) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(stream, value.m_aResourceYieldByCount, false);
        if (version >= 10) {
            GameCore::IndexSerializer::YieldTypes_ReadArray(
                stream, value.m_aYieldByNumberOfResources, false);
        } else {
            value.m_aYieldByNumberOfResources.Reset(0);
        }
    } else {
        value.m_aResourceYieldByCount.Reset(0);
    }

    ReadVersioned(stream, value.m_iExtraAccumulationModifier, version, 5, 0);
    ReadVersioned(stream, value.m_iExtraAccumulationForStrategicDiversityModifier,
                  version, 7, 0);
    ReadVersioned(stream, value.m_iExtraAmenityModifier, version, 5, 0);

    value.m_aiExtraAccumulationTerrainModifier.resize(
        GameCore::Definitions::GetTerrainDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiExtraAccumulationTerrainModifier.data(),
                                GameCore::Definitions::GetTerrainDefinitions(), version, 6, 0);
    value.m_aiExtraAccumulationSpecificResourceModifier.resize(
        GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiExtraAccumulationSpecificResourceModifier.data(),
                                GameCore::Definitions::GetResourceDefinitions(), version, 8, 0);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetTerrainDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::City {

// Linux XP2 RVA 0x28c66b0
Resources::Resources() : m_pCity(nullptr) {}

// Linux XP2 RVA 0x28c65d0
void Resources::Initialize(GameCore::City::Instance * city) {
    m_pCity = city;
    m_HarvestBonusModifier = 0;
    m_aResourceYieldByCount.Reset(0);
    m_aYieldByNumberOfResources.Reset(0);
    m_iExtraAccumulationModifier = 0;
    m_iExtraAccumulationForStrategicDiversityModifier = 0;
    m_iExtraAmenityModifier = 0;

    const int terrainCount = GameCore::Definitions::GetTerrainDefinitions().GetCount();
    m_aiExtraAccumulationTerrainModifier.clear();
    {
        int zero = 0;
        m_aiExtraAccumulationTerrainModifier.resize(terrainCount, zero);
    }

    const int resourceCount = GameCore::Definitions::GetResourceDefinitions().GetCount();
    m_aiExtraAccumulationSpecificResourceModifier.clear();
    {
        int zero = 0;
        m_aiExtraAccumulationSpecificResourceModifier.resize(resourceCount, zero);
    }
}

// Linux XP2 RVA 0x28c6780
int Resources::CountLocalResources(GameCore::ResourceClassTypes eResourceClass) const {
    const auto & city = GetCity();
    const auto & player = GameCore::Context::Globals::GetPlayer(city.GetOwner());
    int count = 0;
    for (int i = 0, n_end = GameCore::City::CityHexspace::GetNumPlots(); i < n_end; ++i) {
        const auto * plot = GameCore::City::CityHexspace::GetPlotFromCityIndex(m_pCity.get(), i);
        if (plot == nullptr) continue;

        const auto * workingCity = GameCore::Context::Globals::GetMap()->GetCityPlots().GetWorkingCity(plot->GetLocation());
        if (workingCity == nullptr) continue;
        if (workingCity->GetID() != GetCity().GetID()) continue;

        const auto visibleResource = player.GetResources().GetVisibleResource(plot->GetResourceType());
        if (visibleResource == GameCore::ResourceTypes::NO_RESOURCE) continue;

        switch (eResourceClass) {
        case GameCore::ResourceClassTypes::RESOURCECLASS_BONUS:
            count += GameCore::Definition::Utility::IsResourceBonus(visibleResource);
            break;
        case GameCore::ResourceClassTypes::RESOURCECLASS_LUXURY:
            count += GameCore::Definition::Utility::IsResourceLuxury(visibleResource);
            break;
        case GameCore::ResourceClassTypes::RESOURCECLASS_STRATEGIC:
            count += GameCore::Definition::Utility::IsResourceStrategic(visibleResource);
            break;
        case GameCore::ResourceClassTypes::RESOURCECLASS_ARTIFACT:
            count += GameCore::Definition::Utility::IsResourceArtifact(visibleResource);
            break;
        }
    }
    return count;
}

// Linux XP2 RVA 0x28c68f0
int Resources::CountLocalResourceTypes(GameCore::ResourceTypes eResourceType, bool bImproved) const {
    const auto & city = GetCity();
    const auto & player = GameCore::Context::Globals::GetPlayer(city.GetOwner());
    int count = 0;
    const int numPlots = GameCore::City::CityHexspace::GetNumPlots();
    for (int i = 0; i < numPlots; ++i) {
        const auto * plot = GameCore::City::CityHexspace::GetPlotFromCityIndex(m_pCity.get(), i);
        if (plot == nullptr) continue;

        const auto * workingCity = GameCore::Context::Globals::GetMap()->GetCityPlots().GetWorkingCity(plot->GetLocation());
        if (workingCity == nullptr) continue;
        if (workingCity->GetID() != GetCity().GetID()) continue;

        const auto visibleResource = player.GetResources().GetVisibleResource(plot->GetResourceType());
        if (visibleResource == GameCore::ResourceTypes::NO_RESOURCE) continue;
        if (visibleResource != eResourceType) continue;
        if (bImproved) {
            if (plot->GetImprovementType() == GameCore::ImprovementTypes::NO_IMPROVEMENT) continue;
            count += !plot->IsImprovementPillaged();
            continue;
        }
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x28c6a40
void Resources::GetLocalResourceTypes(::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & resourceCounts, bool improved) const {
    if (resourceCounts.size() != GameCore::Definitions::GetResourceDefinitions().GetCount()) return;

    resourceCounts.assign(GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    const auto & player = GameCore::Context::Globals::GetPlayer(GetCity().GetOwner());
    const int numPlots = GameCore::City::CityHexspace::GetNumPlots();
    for (int i = 0; i < numPlots; ++i) {
        const auto * plot = GameCore::City::CityHexspace::GetPlotFromCityIndex(m_pCity.get(), i);
        if (plot == nullptr) continue;

        const auto * workingCity = GameCore::Context::Globals::GetMap()->GetCityPlots().GetWorkingCity(plot->GetLocation());
        if (workingCity == nullptr || workingCity->GetID() != GetCity().GetID()) continue;

        const auto visibleResource = player.GetResources().GetVisibleResource(plot->GetResourceType());
        if (visibleResource == GameCore::ResourceTypes::NO_RESOURCE) continue;
        if (improved) {
            if (plot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT && !plot->IsImprovementPillaged())
                ++resourceCounts[static_cast<std::uint64_t>(visibleResource)];
        } else {
            ++resourceCounts[static_cast<std::uint64_t>(visibleResource)];
        }
    }
}

// Linux XP2 RVA 0x28c6bc0
int Resources::GetCalculatedResourceYieldByCount(GameCore::YieldTypes eYield) const {
    int total = 0;
    if (eYield == GameCore::YieldTypes::NO_YIELD || GetResourceYieldByCount(eYield) <= 0) return total;

    const int yield = GetResourceYieldByCount(eYield);
    for (auto it = GameCore::Definitions::GetResourceDefinitions().begin(); it != GameCore::Definitions::GetResourceDefinitions().end(); ++it) {
        const int count = CountLocalResourceTypes(
            static_cast<GameCore::ResourceTypes>((*it)->GetCollectionIndex()), true);
        if (count > 0) total += count * yield * count;
    }
    return total;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28c6d50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Resources & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::City {
Resources::~Resources() = default;
}

// Linux XP2 RVA 0x28c65c0
void GameCore::City::Resources::Uninitialize() {}

namespace GameCore::City {

// Linux XP2 RVA 0x28c6c70
int Resources::GetCalculatedYieldByNumberOfResources(GameCore::YieldTypes eYield) const {
    if (eYield == GameCore::YieldTypes::NO_YIELD) return 0;
    if (GetYieldByNumberOfResources(eYield) <= 0) return 0;

    const int yield = GetYieldByNumberOfResources(eYield);
    int count = 0;
    const auto & resourceDefinitions = GameCore::Definitions::GetResourceDefinitions();
    for (auto it = resourceDefinitions.begin(); it != resourceDefinitions.end(); ++it) {
        if (CountLocalResourceTypes(
                static_cast<GameCore::ResourceTypes>((*it)->GetCollectionIndex()), true) > 0) {
            ++count;
        }
    }
    return count * yield;
}

// Linux XP2 RVA 0x28c6d10
AutoVariableString Resources::toString() const {
    AutoVariableString text;
    text += "";
    return text;
}

} // namespace GameCore::City
