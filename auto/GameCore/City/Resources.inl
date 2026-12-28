#pragma once
#include "GameCore/City/Resources.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/ParentPtr.inl"
#include "Types/Vector.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
#include "GameCore/Definitions/GetTerrainDefinitions.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/Validation.hpp"
inline const GameCore::City::Instance & GameCore::City::Resources::GetCity() const {
    return *m_pCity;
}
namespace GameCore::City {
inline void Resources::ChangeHarvestBonusModifier(int iBonusDelta) {
    m_HarvestBonusModifier += iBonusDelta;
}
}
namespace GameCore::City {
inline void Resources::ChangeExtraAccumulationModifier(int iBonusDelta) {
    m_iExtraAccumulationModifier += iBonusDelta;
}
}
namespace GameCore::City {
inline void Resources::ChangeExtraAccumulationForStrategicDiversityModifier(int iBonusDelta) {
    m_iExtraAccumulationForStrategicDiversityModifier += iBonusDelta;
}
}
namespace GameCore::City {
inline void Resources::ChangeExtraAmenityModifier(int iBonusDelta) {
    m_iExtraAmenityModifier += iBonusDelta;
}
}
namespace GameCore::City {
inline void Resources::ChangeResourceYieldByCount(GameCore::YieldTypes eYield, int iAmount) {
    m_aResourceYieldByCount[int(eYield)] += iAmount;
}
}
namespace GameCore::City {
inline int Resources::GetCalculatedYieldByNumberOfResources(GameCore::YieldTypes eYield) const {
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
}
namespace GameCore::City {
inline void Resources::ChangeYieldByNumberOfResources(GameCore::YieldTypes eYield, int iAmount) {
    m_aYieldByNumberOfResources[int(eYield)] += iAmount;
}
}
namespace GameCore::City {
inline void Resources::ChangeExtraAccumulationTerrainModifier(GameCore::TerrainTypes eTerrain, int iBonusDelta) {
    m_aiExtraAccumulationTerrainModifier[int(eTerrain)] += iBonusDelta;
}
}
namespace GameCore::City {
inline void Resources::ChangeExtraAccumulationSpecificResourceModifier(GameCore::ResourceTypes eResource, int iBonusDelta) {
    m_aiExtraAccumulationSpecificResourceModifier[int(eResource)] += iBonusDelta;
}
}
inline const int GameCore::City::Resources::GetExtraAmenityModifier() const {
    return m_iExtraAmenityModifier;
}
namespace GameCore::City {
inline const int Resources::GetExtraAccumulationTerrainModifier(GameCore::TerrainTypes eTerrain) const {
    return m_aiExtraAccumulationTerrainModifier[static_cast<int>(eTerrain)];
}
}
namespace GameCore::City {
inline const int Resources::GetExtraAccumulationSpecificResourceModifier(GameCore::ResourceTypes eResource) const {
    return m_aiExtraAccumulationSpecificResourceModifier[static_cast<int>(eResource)];
}
}
namespace GameCore::City {
inline int Resources::GetResourceYieldByCount(GameCore::YieldTypes eYield) const {
    return m_aResourceYieldByCount[int(eYield)];
}
}
namespace GameCore::City {
inline int Resources::GetYieldByNumberOfResources(GameCore::YieldTypes eYield) const {
    return m_aYieldByNumberOfResources[int(eYield)];
}
}
inline void GameCore::City::Resources::Uninitialize() {}
namespace GameCore::City {
inline AutoVariableString Resources::toString() const {
    AutoVariableString text;
    text += "";
    return text;
}
}
