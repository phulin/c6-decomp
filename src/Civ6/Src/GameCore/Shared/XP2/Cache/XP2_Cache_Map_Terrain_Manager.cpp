#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Cache::Map::Terrain {

uint Manager::ms_uiComponentIndex = ~0u;

} // namespace GameCore::Cache::Map::Terrain

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

namespace GameCore::Cache::Map::Terrain {

// Linux XP2 RVA 0x2817210
CoastalLowlandDataHandler::CoastalLowlandDataHandler(ParentType* pkParent) : CoastalLowlandDataModel(pkParent) {}

// Linux XP2 RVA 0x2817230
void CoastalLowlandDataHandler::Update(const CoastalLowland& kSource) {
    for (auto& lowland : m_aCoastalLowlands.edit()) {
        if (lowland.m_iPlotIndex == kSource.m_iPlotIndex) {
            lowland = kSource;
            break;
        }
    }
}

// Linux XP2 RVA 0x2817290
void CoastalLowlandDataHandler::Add(const CoastalLowland& kSource) { m_aCoastalLowlands.edit().push_back(kSource); }

// Linux XP2 RVA 0x28172b0
void CoastalLowlandDataHandler::Remove(int iPlotIndex) {
    auto& lowlands = m_aCoastalLowlands.edit();
    for (auto it = lowlands.begin(); it != lowlands.end(); ++it) {
        if (it->m_iPlotIndex == iPlotIndex) {
            lowlands.erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x2817300
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2817360
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x28173c0
void Manager::RegisterComponent(const char* pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

// Linux XP2 RVA 0x2817430
Manager* Manager::CreateComponent(GameCore::Map::IInstance* pkParent) {
    return new (Platform::GetMemBlockType(),
                C6_GAME_FILE(R"(Shared\XP2\Cache\XP2_Cache_Map_Terrain_Manager.cpp)", "Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.cpp"), 81, 51, 0) Manager(pkParent);
}

// Linux XP2 RVA 0x28174b0
Manager::Manager(ParentType* pkParent)
    : GameCore::Cache::Map::Component::IInstance(pkParent), m_kCoastalLowlandData(pkParent) {}

// Linux XP2 RVA 0x2817500
void Manager::Initialize(GameCore::Map::IInstance* pkParent) {
    m_pkParent = pkParent;
    InitializeCache(true);
}

// Linux XP2 RVA 0x2817520
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2817530
void Manager::Reset() {}

// Linux XP2 RVA 0x2817540
void Manager::InitializeCache(bool bInitailizeChildObjects) {
    UpdateCache(bInitailizeChildObjects, false);
}

// Linux XP2 RVA 0x2817550
void Manager::UpdateCache(bool, bool) { FillCacheFromSource(&m_kCoastalLowlandData); }

// Linux XP2 RVA 0x2817590
bool Manager::FillCache(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1* pOut) const {
    if (pOut) {
        if (const auto* lowland = GetCoastalLowlands().GetCoastalLowLand(iPlotIndex)) {
            *pOut = *lowland;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x28175d0
bool Manager::FillCache(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLandProtection1* pOut) const {
    if (pOut) {
        if (const auto* lowland = GetCoastalLowlands().GetCoastalLowLand(iPlotIndex)) {
            pOut->m_eObjectKind = static_cast<GameCore::DefinitionTypes::TypeHash>(0);
            pOut->m_eObjectType.SetInvalid();
            pOut->m_iPercentComplete = 0;
            pOut->m_kLocation.SetInvalid();
            if (const auto* plot = Map::GetInstance().GetPlot(iPlotIndex)) {
                const GameCore::Player::CityID cityID = plot->GetCityAttributes().GetOwningCity();
                if (cityID.IsValid()) {
                    if (const auto* city = City::Manager::GetCity(cityID)) {
                        GameCore::BuildingTypes building;
                        int progress;
                        if (GetCoastalLowlands().HasFloodProtectionAt(cityID, plot->GetLocation(), &building, &progress)) {
                            pOut->m_eObjectKind = static_cast<GameCore::DefinitionTypes::TypeHash>(0xd8a30267u);
                            pOut->m_eObjectType = GameCore::HashID(static_cast<int>(building));
                            pOut->m_iPercentComplete = progress;
                            pOut->m_kCity = cityID;
                            const int location = progress == 100 ? city->GetBuildings().GetBuildingLocation(building)
                                                                 : city->GetBuildQueue().GetConstructionPlot(building);
                            pOut->m_kLocation = Map::GetInstance().GetPlotXY(location);
                        }
                    }
                }
            }
            if (lowland->m_bProtected) pOut->m_iPercentComplete = 100;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2817770
bool Manager::FillCacheFromSource(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1* pOut) const {
    if (pOut) {
        if (const auto* lowland = GameCore::Map::Terrain::Manager::Get().GetCoastalLowlands().GetCoastalLowLand(iPlotIndex)) {
            *pOut = *lowland;
            return true;
        }
    }
    return false;
}

void CoastalLowlandDataHandler::Update(const GameCore::Map::Terrain::CoastalLowlandDataModel& kSource) {
    m_aCoastalLowlands = kSource.*(&CoastalLowlandDataHandler::m_aCoastalLowlands);
}

const Manager& Manager::Get(const GameCore::Map::IInstance* pkParent) {
    return *static_cast<const Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

const Manager& Manager::Get(const GameCore::Map::IInstance& kParent) {
    return *static_cast<const Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

Manager& Manager::Edit(GameCore::Map::IInstance* pkParent) {
    return *static_cast<Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

Manager& Manager::Edit(GameCore::Map::IInstance& kParent) {
    return *static_cast<Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

void Manager::FillCacheFromSource(CoastalLowlandDataHandler* pkBuffer) const {
    if (pkBuffer) pkBuffer->Update(GameCore::Map::Terrain::Manager::Get().GetCoastalLowlands());
}

} // namespace GameCore::Cache::Map::Terrain
