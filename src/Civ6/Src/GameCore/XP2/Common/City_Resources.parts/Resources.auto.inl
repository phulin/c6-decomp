#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetTerrainDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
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
