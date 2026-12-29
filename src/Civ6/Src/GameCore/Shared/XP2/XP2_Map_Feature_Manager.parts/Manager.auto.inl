#pragma once
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
namespace GameCore::Map {
inline int Feature::Manager::GetDefaultEruptionDuration(GameCore::RandomEventSeverityTypes eSeverity) {
    if (eSeverity == static_cast<RandomEventSeverityTypes>(2)) return 3;
    return eSeverity == static_cast<RandomEventSeverityTypes>(1) ? 2 : 1;
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.parts/RealismSetting.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.parts/RandomEvent_Damage.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.parts/NamedVolcanoCivilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.parts/NamedVolcano.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Reconstruction/inc/AutoVariableBodies.hpp"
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
