#include "FAutoVariableCopy.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Cache/Map/Terrain/Manager.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Terrain/Manager.inl"
#include "GameCore/Cache/City/Buildings.hpp"
#include "GameCore/Cache/City/BuildQueue.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/City/Manager.hpp"
#include "GameCore/Cache/Map/Terrain/CoastalLowlandDataHandler.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Reflection/CoastalLowLandProtection1.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "au/GameCore/Cache/Map/Terrain/Manager.cpp.h"

namespace GameCore::Cache::Map::Terrain {

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x2817210
CoastalLowlandDataHandler::CoastalLowlandDataHandler(ParentType* pkParent) : CoastalLowlandDataModel(pkParent) {}

// Linux XP2 RVA 0x2817220
void CoastalLowlandDataHandler::Update(const GameCore::Map::Terrain::CoastalLowlandDataModel& kSource) {
    m_aCoastalLowlands = kSource.*(&CoastalLowlandDataHandler::m_aCoastalLowlands);
}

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

// Linux XP2 RVA 0x2817320
const Manager& Manager::Get(const GameCore::Map::IInstance* pkParent) {
    return *static_cast<const Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2817340
const Manager& Manager::Get(const GameCore::Map::IInstance& kParent) {
    return *static_cast<const Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2817360
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2817380
Manager& Manager::Edit(GameCore::Map::IInstance* pkParent) {
    return *static_cast<Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x28173a0
Manager& Manager::Edit(GameCore::Map::IInstance& kParent) {
    return *static_cast<Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x28173c0
void Manager::RegisterComponent(const char* pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

// Linux XP2 RVA 0x2817430
Manager* Manager::CreateComponent(GameCore::Map::IInstance* pkParent) {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_Manager.cpp", 81, 51, 0) Manager(pkParent);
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

// Linux XP2 RVA 0x2817560
void Manager::FillCacheFromSource(CoastalLowlandDataHandler* pkBuffer) const {
    if (pkBuffer) pkBuffer->Update(GameCore::Map::Terrain::Manager::Get().GetCoastalLowlands());
}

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
                            const auto& map = Map::GetInstance();
                            const int location = progress == 100 ? city->GetBuildings().GetBuildingLocation(building)
                                                                 : city->GetBuildQueue().GetConstructionPlot(building);
                            pOut->m_kLocation = map.GetPlotXY(location);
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

} // namespace GameCore::Cache::Map::Terrain

#include "AutoVariableBodies.hpp"
