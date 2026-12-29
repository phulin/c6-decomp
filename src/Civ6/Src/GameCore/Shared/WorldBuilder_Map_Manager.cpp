#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.parts/Handle.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.parts/Handle.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Values.parts/PlotFeatureHandler.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/WorldBuilder/Map/Manager.cpp.h"

static const char* const mapManagerSource = "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/WorldBuilder_Map_Manager.cpp";

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d600a0
void Manager::Uninitialize() {
    ClearValueHandlers();
}

// Linux XP2 RVA 0x2d5ffc0
void Manager::ClearValueHandlers() {
    for (auto it = m_kValueHandlers.begin(); it != m_kValueHandlers.end(); ++it)
        delete it->second;
    m_kValueHandlers.clear();
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5ff30
void Manager::Initialize() {
    ClearValueHandlers();
    RegisterValueHandler(0x2f95b305u, new (Platform::GetMemBlockType(), mapManagerSource, 921, 51, 0) PlotFeatureHandler(&m_kChangedObjects));
}

// Linux XP2 RVA 0x2d60020
void Manager::RegisterValueHandler(uint uiType, PlotValueHandler* pkHandler) {
    const auto it = m_kValueHandlers.find(uiType);
    if (it != m_kValueHandlers.end()) {
        delete it->second;
        if (pkHandler) {
            it->second = pkHandler;
        } else {
            m_kValueHandlers.erase(it);
            return;
        }
    }
    if (pkHandler) m_kValueHandlers[uiType] = pkHandler;
}

// Linux XP2 RVA 0x2d60d10
Manager& Manager::GetInstance() { return WorldBuilder::Manager::GetInstance().GetMapManager(); }

// Linux XP2 RVA 0x2d60d20
void Manager::SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, const char* pszName, Data::TypedVariant&& kValue) {
    ValueEntry entry;
    entry.SetName(pszName);
    entry.SetValue(std::move(kValue));
    SetPlotValue(iPlotIndex, ePropertyType, std::move(entry));
}

// Linux XP2 RVA 0x2d60da0
void Manager::SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, ValueEntry&& kValue) {
    const GameCore::Player::ComponentID id(static_cast<GameCore::PlayerTypes>(-1), iPlotIndex, static_cast<GameCore::Player::ComponentID::Type>(78));
    if (PlotValueHandler* handler = FindValueHandler(static_cast<uint>(ePropertyType)))
        handler->Set(id, static_cast<uint>(ePropertyType), std::move(kValue));
}

// Linux XP2 RVA 0x2d60e00
PlotValueHandler* Manager::FindValueHandler(uint uiType) {
    const auto it = m_kValueHandlers.find(uiType);
    if (it != m_kValueHandlers.end()) return static_cast<PlotValueHandler*>(it->second);
    return nullptr;
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {
Manager::Manager() = default;
}

namespace GameCore::WorldBuilder::Map {
Manager::~Manager() = default;
}

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d60920
bool Manager::DoesPlotBorderRiver(const GameCore::PlotCoord & kLocation) {
    auto& instance = GameCore::Map::EditInstance();
    if (instance.IsPlot(kLocation)) {
        auto* plot = instance.EditPlot(kLocation);
        const auto nEOfRiver = plot->IsNEOfRiver();
        const auto wOfRiver = plot->IsWOfRiver();
        const auto nWOfRiver = plot->IsNWOfRiver();
        auto adjacentPlotLocation = instance.GetAdjacentPlotLocation(kLocation, static_cast<GameCore::DirectionTypes>(0));
        const auto plot2 = instance.IsPlot(adjacentPlotLocation);
        auto adjacentPlotLocation2 = instance.GetAdjacentPlotLocation(kLocation, static_cast<GameCore::DirectionTypes>(4));
        const auto plot3 = instance.IsPlot(adjacentPlotLocation2);
        auto adjacentPlotLocation3 = instance.GetAdjacentPlotLocation(kLocation, static_cast<GameCore::DirectionTypes>(5));
        if (instance.IsPlot(adjacentPlotLocation3)) return (plot3 ? (plot2 ? (nWOfRiver | (wOfRiver | nEOfRiver)) | instance.EditPlot(adjacentPlotLocation)->IsNEOfRiver() : nWOfRiver | (wOfRiver | nEOfRiver)) | instance.EditPlot(adjacentPlotLocation2)->IsWOfRiver() : (plot2 ? (nWOfRiver | (wOfRiver | nEOfRiver)) | instance.EditPlot(adjacentPlotLocation)->IsNEOfRiver() : nWOfRiver | (wOfRiver | nEOfRiver))) | instance.EditPlot(adjacentPlotLocation3)->IsNWOfRiver();
        return (plot3 ? (plot2 ? (nWOfRiver | (wOfRiver | nEOfRiver)) | instance.EditPlot(adjacentPlotLocation)->IsNEOfRiver() : nWOfRiver | (wOfRiver | nEOfRiver)) | instance.EditPlot(adjacentPlotLocation2)->IsWOfRiver() : (plot2 ? (nWOfRiver | (wOfRiver | nEOfRiver)) | instance.EditPlot(adjacentPlotLocation)->IsNEOfRiver() : nWOfRiver | (wOfRiver | nEOfRiver)));
    }
    return false;
}

// Linux XP2 RVA 0x2d60c00
bool Manager::SetAllRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer) {
    int result;
    int result2;
    if (ePlayer <= static_cast<GameCore::PlayerTypes>(63)) {
        auto& instance = GameCore::Map::GetInstance();
        auto& visibility = instance.GetPlayerVisibility().GetVisibility(ePlayer);
        const auto plotCount = instance.GetPlotCount();
        if (plotCount > 0) {
            int i2 = 0;
            int i3 = 0;
            do {
                if (visibility.GetVisibilityCount(i2) <= 0) {
                    if (visibility.IsRevealed(i2) != bRevealed) {
                        if ((i3 & 1) == 0) GameCore::WorldBuilder::Command::Manager::GetInstance().StartBlock();
                        auto& instance2 = GameCore::WorldBuilder::Command::Manager::GetInstance();
                        instance2.Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool&, GameCore::PlayerTypes&, GameCore::PlotCoord>(bRevealed, ePlayer, instance.GetPlotXY(i2));
                        result = 1;
                    } else {
                        result = i3;
                    }
                    result2 = result;
                } else {
                    result2 = i3;
                }
                ++i2;
                i3 = result2;
            } while (plotCount != i2);
            if ((i3 & 1) == 0) return false;
            GameCore::WorldBuilder::Command::Manager::GetInstance().EndBlock();
            return true;
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2d60610
bool Manager::SetContinent(GameCore::ContinentTypes eContinentType, const GameCore::PlotCoord & kLocation) {
    if (eContinentType != static_cast<GameCore::ContinentTypes>(-1) && GameCore::Definitions::GetContinentDefinitions().Find(static_cast<unsigned int>(eContinentType))) {
        auto* plot = GameCore::Map::EditInstance().EditPlot(kLocation);
        if (!plot->IsWater() || plot->IsLake()) {
            if (!plot) return false;
            if ((0 | (plot->GetContinentType() == eContinentType)) == 1) return false;
            auto& instance = GameCore::WorldBuilder::Command::Manager::GetInstance();
            return instance.Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes, GameCore::ContinentTypes&, GameCore::Map::Plot::Instance*&>(plot->GetTerrainType(), eContinentType, plot);
        }
        if (!plot || ((!plot->IsNaturalWonder()) | (plot->GetContinentType() == eContinentType))) return false;
        auto& instance2 = GameCore::WorldBuilder::Command::Manager::GetInstance();
        return instance2.Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes, GameCore::ContinentTypes&, GameCore::Map::Plot::Instance*&>(plot->GetTerrainType(), eContinentType, plot);
    }
    return false;
}

// Linux XP2 RVA 0x2d606f0
bool Manager::SetFeature(GameCore::FeatureTypes eFeatureType, GameCore::DirectionTypes eFeatureDirection, const GameCore::PlotCoord & kLocation) {
    auto* plot = GameCore::Map::EditInstance().EditPlot(kLocation);
    if (plot) {
        return GameCore::WorldBuilder::Command::Manager::GetInstance().Do<GameCore::WorldBuilder::Map::CommandSetFeature, GameCore::FeatureTypes&, GameCore::DirectionTypes&, GameCore::Map::Plot::Instance*&>(eFeatureType, eFeatureDirection, plot);
    }
    return false;
}

// Linux XP2 RVA 0x2d60830
bool Manager::SetResource(GameCore::ResourceTypes eResourceType, int iAmount, const GameCore::PlotCoord & kLocation) {
    auto* plot = GameCore::Map::EditInstance().EditPlot(kLocation);
    if (plot) {
        return GameCore::WorldBuilder::Command::Manager::GetInstance().Do<GameCore::WorldBuilder::Map::CommandSetResource, GameCore::ResourceTypes&, int&, GameCore::Map::Plot::Instance*&>(eResourceType, iAmount, plot);
    }
    return false;
}

// Linux XP2 RVA 0x2d60a60
bool Manager::SetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation) {
    auto& visibility = GameCore::Map::GetInstance().GetPlayerVisibility().GetVisibility(ePlayer);
    if (ePlayer > static_cast<GameCore::PlayerTypes>(63) || visibility.GetVisibilityCount(kLocation) > 0 || visibility.IsRevealed(kLocation) == bRevealed) return false;
    return GameCore::WorldBuilder::Command::Manager::GetInstance().Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool&, GameCore::PlayerTypes&, GameCore::PlotCoord const&>(bRevealed, ePlayer, kLocation);
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5ed20
void Manager::OnContinentTypeEdited(int iPlotID, GameCore::ContinentTypes eContinentType) {
    GameCore::Lua::Args::Handle handle;
    (handle.operator->())->Push(iPlotID);
    (handle.operator->())->Push(static_cast<int>(eContinentType));
    auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
    scriptSystem->SendLuaEvent(static_cast<GameCore::Interfaces::IScriptSystem1::EventTarget>(2), "WorldBuilder_ContinentTypeEdited", handle.get());
}

} // namespace GameCore::WorldBuilder::Map
