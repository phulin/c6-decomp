#include "GameCore/City/Resources.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/ParentPtr.inl"

// Linux XP2 RVA 0x28c6da0
const GameCore::City::Instance & GameCore::City::Resources::GetCity() const {
    return *m_pCity;
}

#include "Types/Vector.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
#include "GameCore/Definitions/GetTerrainDefinitions.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/Validation.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28c66b0
Resources::Resources() : m_pCity(nullptr) {}

// Linux XP2 RVA 0x28c6740
Resources::~Resources() = default;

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

// Linux XP2 RVA 0x2be5980
const int Resources::GetHarvestBonusModifier() const {
    return m_HarvestBonusModifier;
}

// Linux XP2 RVA 0x28c6780
int Resources::CountLocalResources(GameCore::ResourceClassTypes eResourceClass) const {
    const auto & city = GetCity();
    const auto & player = GameCore::Context::Globals::GetPlayer(city.GetOwner());
    const int numPlots = GameCore::City::CityHexspace::GetNumPlots();
    int count = 0;
    for (int i = 0; i < numPlots; ++i) {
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
    const int numPlots = GameCore::City::CityHexspace::GetNumPlots();
    int count = 0;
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

    int zero = 0;
    resourceCounts.assign(GameCore::Definitions::GetResourceDefinitions().GetCount(), zero);
    const auto & city = GetCity();
    const auto & player = GameCore::Context::Globals::GetPlayer(city.GetOwner());
    const int numPlots = GameCore::City::CityHexspace::GetNumPlots();
    for (int i = 0; i < numPlots; ++i) {
        const auto * plot = GameCore::City::CityHexspace::GetPlotFromCityIndex(m_pCity.get(), i);
        if (plot == nullptr) continue;

        const auto * workingCity = GameCore::Context::Globals::GetMap()->GetCityPlots().GetWorkingCity(plot->GetLocation());
        if (workingCity == nullptr) continue;
        if (workingCity->GetID() != GetCity().GetID()) continue;

        const auto visibleResource = player.GetResources().GetVisibleResource(plot->GetResourceType());
        if (visibleResource == GameCore::ResourceTypes::NO_RESOURCE) continue;
        if (improved) {
            if (plot->GetImprovementType() == GameCore::ImprovementTypes::NO_IMPROVEMENT) continue;
            if (plot->IsImprovementPillaged()) continue;
        }
        ++resourceCounts[static_cast<unsigned long>(visibleResource)];
    }
}

// Linux XP2 RVA 0x24286c0
void Resources::ChangeHarvestBonusModifier(int iBonusDelta) {
    m_HarvestBonusModifier += iBonusDelta;
}

// Linux XP2 RVA 0x242b280
void Resources::ChangeExtraAccumulationModifier(int iBonusDelta) {
    m_iExtraAccumulationModifier += iBonusDelta;
}

// Linux XP2 RVA 0x242b2a0
void Resources::ChangeExtraAccumulationForStrategicDiversityModifier(int iBonusDelta) {
    m_iExtraAccumulationForStrategicDiversityModifier += iBonusDelta;
}

// Linux XP2 RVA 0x242b2f0
void Resources::ChangeExtraAmenityModifier(int iBonusDelta) {
    m_iExtraAmenityModifier += iBonusDelta;
}

// Linux XP2 RVA 0x28c6fb0
int Resources::GetResourceYieldByCount(GameCore::YieldTypes eYield) const {
    return m_aResourceYieldByCount[int(eYield)];
}

// Linux XP2 RVA 0x24222f0
void Resources::ChangeResourceYieldByCount(GameCore::YieldTypes eYield, int iAmount) {
    m_aResourceYieldByCount[int(eYield)] += iAmount;
}

// Linux XP2 RVA 0x28c6fc0
int Resources::GetYieldByNumberOfResources(GameCore::YieldTypes eYield) const {
    return m_aYieldByNumberOfResources[int(eYield)];
}

// Linux XP2 RVA 0x28c6bc0
int Resources::GetCalculatedResourceYieldByCount(GameCore::YieldTypes eYield) const {
    int total = 0;
    if (eYield == GameCore::YieldTypes::NO_YIELD) return total;
    if (GetResourceYieldByCount(eYield) <= 0) return total;

    const int yield = GetResourceYieldByCount(eYield);
    const auto & resourceDefinitions = GameCore::Definitions::GetResourceDefinitions();
    for (auto it = resourceDefinitions.begin(); it != resourceDefinitions.end(); ++it) {
        const int count = CountLocalResourceTypes(
            static_cast<GameCore::ResourceTypes>((*it)->GetCollectionIndex()), true);
        if (count > 0) total += count * yield * count;
    }
    return total;
}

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

// Linux XP2 RVA 0x2423340
void Resources::ChangeYieldByNumberOfResources(GameCore::YieldTypes eYield, int iAmount) {
    m_aYieldByNumberOfResources[int(eYield)] += iAmount;
}

// Linux XP2 RVA 0x242b6d0
void Resources::ChangeExtraAccumulationTerrainModifier(GameCore::TerrainTypes eTerrain, int iBonusDelta) {
    m_aiExtraAccumulationTerrainModifier[int(eTerrain)] += iBonusDelta;
}

// Linux XP2 RVA 0x242b2c0
void Resources::ChangeExtraAccumulationSpecificResourceModifier(GameCore::ResourceTypes eResource, int iBonusDelta) {
    m_aiExtraAccumulationSpecificResourceModifier[int(eResource)] += iBonusDelta;
}

} // namespace GameCore::City

// Linux XP2 RVA 0x28c65c0
void GameCore::City::Resources::Uninitialize() {}

// Linux XP2 RVA 0x2b74d20
const int GameCore::City::Resources::GetExtraAccumulationModifier() const {
    return m_iExtraAccumulationModifier;
}

// Linux XP2 RVA 0x2b74d50
const int GameCore::City::Resources::GetExtraAccumulationForStrategicDiversityModifier() const {
    return m_iExtraAccumulationForStrategicDiversityModifier;
}

// Linux XP2 RVA 0x288c730
const int GameCore::City::Resources::GetExtraAmenityModifier() const {
    return m_iExtraAmenityModifier;
}

namespace GameCore::City {

// Linux XP2 RVA 0x21d5f70
const int Resources::GetExtraAccumulationTerrainModifier(GameCore::TerrainTypes eTerrain) const {
    return m_aiExtraAccumulationTerrainModifier[static_cast<int>(eTerrain)];
}

// Linux XP2 RVA 0x2b74d30
const int Resources::GetExtraAccumulationSpecificResourceModifier(GameCore::ResourceTypes eResource) const {
    return m_aiExtraAccumulationSpecificResourceModifier[static_cast<int>(eResource)];
}

} // namespace GameCore::City
