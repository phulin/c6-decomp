#pragma once
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Definition/Feature.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"
namespace GameCore::Map {
inline int Feature::Manager::GetDefaultEruptionDuration(GameCore::RandomEventSeverityTypes eSeverity) {
    if (eSeverity == static_cast<RandomEventSeverityTypes>(2)) return 3;
    return eSeverity == static_cast<RandomEventSeverityTypes>(1) ? 2 : 1;
}
}
#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "c6elems.hpp"
#include "GameCore/Definition/Feature_XP2.inl"
#include "GameCore/Definition/RealismSetting.inl"
#include "GameCore/Definition/RandomEvent_Damage.inl"
#include "GameCore/Context/Configuration.inl"
#include "GameCore/Player/AliveIDs.inl"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Definition/RandomEvent.inl"
#include "GameCore/Definition/NamedVolcanoCivilization.inl"
#include "GameCore/Definition/NamedVolcano.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Definition/Civilization.inl"
#include "GameCore/Map/Feature/Volcano.inl"
#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/IndexList.inl"
#include "FAutoVariableCopy.inl"
#include "FAutoArchiveClassContainer.inl"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/NamedVolcanoCivilization.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_Damage.hpp"
#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/HistoricalEvent.hpp"
#include "GameCore/Game/PossibleEvent.inl"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/PlayerRandomDamageArray.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Map/Feature/IVolcano.hpp"
#include "GameCore/Map/Feature/FeatureYields.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "Localization/Functions.hpp"
#include "AutoVariable/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Context/Instance.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "AutoVariableBodies.hpp"
inline void GameCore::Map::Feature::Manager::Uninitialize() {
}
namespace GameCore::Map::Feature {
inline void Manager::RemoveBonusResource(int iPlotIndex) {
    GameCore::Map::Instance & kMap = GameCore::Map::EditInstance();
    GameCore::Map::Plot::Instance * pkPlot = kMap.EditPlot(iPlotIndex);
    const GameCore::ResourceTypes eResource = pkPlot->GetResourceType();
    if (eResource == static_cast<GameCore::ResourceTypes>(-1)) return;
    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
    const auto * resource = kResources.At(static_cast<uint>(eResource));
    if (resource->GetResourceClassTypeHash() == 0xa3fcd07bu)
        kMap.GetResourceBuilder().SetResourceType(pkPlot, static_cast<GameCore::ResourceTypes>(-1), 0);
}
}
namespace GameCore::Map {
inline const GameCore::Map::Feature::Manager & Feature::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Feature::Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline const GameCore::Map::Feature::Manager & Feature::Manager::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Feature::Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline GameCore::Map::Feature::Manager & Feature::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Feature::Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline GameCore::Map::Feature::Manager & Feature::Manager::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Feature::Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline uint Feature::Manager::GetNumVolcanoes() const {
    return m_aVolcanoes.get().size();
}
}
namespace GameCore::Map {
inline uint Feature::Manager::GetNumNaturalWonderVolcanoes() const {
    return m_aNaturalWonderVolcanoes.get().size();
}
}
namespace GameCore::Map::Feature {
inline const XP2::Map::Instance & Manager::GetParent() const {
    return *static_cast<const XP2::Map::Instance*>(m_pkParent);
}
}
namespace GameCore::Map::Feature {
inline const Volcano * Manager::GetVolcano(NamedVolcanoTypes volcano) const {
    const auto& sites = m_aVolcanoes.get();
    auto it = std::find_if(sites.begin(), sites.end(), [volcano](const Volcano& site) {
        return site.m_eVolcano == volcano;
    });
    return it != sites.end() ? &*it : nullptr;
}
}
namespace GameCore::Map::Feature {
inline bool Manager::IsVolcanoInGame(NamedVolcanoTypes eVolcano) const {
    const auto& volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it)
        if (it->m_eVolcano == eVolcano) return true;
    return false;
}
}
