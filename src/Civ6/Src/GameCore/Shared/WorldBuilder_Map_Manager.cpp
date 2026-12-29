#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.inl"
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
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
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
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Values.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Map_Visibility_Builder.h"
#include "Reconstruction/inc/GameCore/Map/Player/Visibility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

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

// Linux XP2 RVA 0x2d5ed20
void Manager::OnContinentTypeEdited(int iPlotID, GameCore::ContinentTypes eContinentType) {
    GameCore::Lua::Args::Handle handle;
    (handle.operator->())->Push(iPlotID);
    (handle.operator->())->Push(static_cast<int>(eContinentType));
    auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
    scriptSystem->SendLuaEvent(static_cast<GameCore::Interfaces::IScriptSystem1::EventTarget>(2), "WorldBuilder_ContinentTypeEdited", handle.get());
}

// Linux XP2 RVA 0x2d5eec0
const char * CommandSetFeature::GetName() const {
    return "Change Feature";
}

// Linux XP2 RVA 0x2d5eed0
bool CommandSetFeature::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f060
bool CommandSetFeature::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f070
bool CommandSetFeature::Undo() {
    auto* plot = GetPlot();
    if (plot) {
        auto& instance = GameCore::Map::EditInstance();
        auto& terrainBuilder = instance.GetTerrainBuilder();
        if (m_eFeatureType != static_cast<GameCore::FeatureTypes>(-1)) {
            terrainBuilder.SetFeatureType(plot, static_cast<GameCore::FeatureTypes>(-1), static_cast<GameCore::DirectionTypes>(-1));
            for (int i2 = 0; i2 < m_aFeaturePlots.size(); ++i2) {
                auto* plot2 = instance.EditPlot(m_aFeaturePlots[i2]);
                if (plot2) terrainBuilder.SetTerrainType(plot2, m_aTerrainTypes[i2]);
            }
        }
        if (m_ePrevFeatureType != static_cast<GameCore::FeatureTypes>(-1)) return terrainBuilder.SetFeatureType(plot, GameCore::Map::Terrain::Builder::FeatureParam(m_ePrevFeatureType, m_ePrevFeatureDirection));
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d5f2d0
const char * CommandSetResource::GetName() const {
    return "Change Resource";
}

// Linux XP2 RVA 0x2d5f2e0
bool CommandSetResource::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f300
bool CommandSetResource::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f310
bool CommandSetResource::Undo() {
    auto* plot = GetPlot();
    if (plot) {
        const auto resourceType = plot->GetResourceType();
        const auto resourceCount = plot->GetResourceCount();
        auto& resourceBuilder = GameCore::Map::EditInstance().GetResourceBuilder();
        resourceBuilder.SetResourceType(plot, m_eResourceType, m_iAmount);
        m_eResourceType = resourceType;
        m_iAmount = resourceCount;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d5f290
CommandSetResource::CommandSetResource(GameCore::ResourceTypes eResourceType, int iAmount, GameCore::Map::Plot::Instance * pkPlot) : GameCore::WorldBuilder::Map::BaseCommand(static_cast<GameCore::WorldBuilder::Map::BaseCommand::Type>(3), pkPlot) {
    m_eResourceType = eResourceType;
    m_iAmount = iAmount;
}

// Linux XP2 RVA 0x2d5f3c0
const char * CommandSetRoute::GetName() const {
    return "Change Route";
}

// Linux XP2 RVA 0x2d5f3d0
bool CommandSetRoute::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f460
bool CommandSetRoute::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f3e0
bool CommandSetRoute::Redo() {
    auto* plot = GetPlot();
    if (plot) {
        const auto routeType = plot->GetRouteType();
        const auto routePillaged = plot->IsRoutePillaged();
        auto& routeBuilder = GameCore::Map::EditInstance().GetRouteBuilder();
        routeBuilder.SetRouteType(plot, m_eRouteType, static_cast<GameCore::PlayerTypes>(-1));
        routeBuilder.SetRoutePillaged(plot, m_bPillaged);
        m_eRouteType = routeType;
        m_bPillaged = routePillaged;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d5f380
CommandSetRoute::CommandSetRoute(GameCore::RouteTypes eRoute, bool bPillaged, GameCore::Map::Plot::Instance * pkPlot) : GameCore::WorldBuilder::Map::BaseCommand(static_cast<GameCore::WorldBuilder::Map::BaseCommand::Type>(4), pkPlot) {
    m_eRouteType = eRoute;
    m_bPillaged = bPillaged;
}

// Linux XP2 RVA 0x2d5fe30
const char * CommandSetRevealed::GetName() const {
    return "Set Revealed";
}

// Linux XP2 RVA 0x2d5fe40
bool CommandSetRevealed::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5fec0
bool CommandSetRevealed::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5fe50
bool CommandSetRevealed::Redo() {
    if (GameCore::Map::EditInstance().GetPlayerVisibility().EditVisibility(m_ePlayer).IsRevealed(m_iPlotIndex) == m_bRevealed) return false;
    GameCore::Map::Player::Visibility::Builder::SetRevealed(m_ePlayer, m_iPlotIndex, m_bRevealed);
    GameCore::WorldBuilder::Manager::GetInstance().OnVisibilityChanged(m_ePlayer, m_iPlotIndex, m_bRevealed);
    return true;
}

// Linux XP2 RVA 0x2d5fdf0
CommandSetRevealed::CommandSetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation) : GameCore::WorldBuilder::Map::BaseCommand(static_cast<GameCore::WorldBuilder::Map::BaseCommand::Type>(7), kLocation) {
    m_ePlayer = ePlayer;
    m_bRevealed = bRevealed;
}

// Linux XP2 RVA 0x2d5fd30
const char * CommandEditCliff::GetName() const {
    return "Edit Cliff";
}

// Linux XP2 RVA 0x2d5fd40
bool CommandEditCliff::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5fdd0
bool CommandEditCliff::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5fd50
bool CommandEditCliff::Redo() {
    auto* plot = GetPlot();
    if (plot) {
        auto& terrainBuilder = GameCore::Map::EditInstance().GetTerrainBuilder();
        if (m_eSide != static_cast<GameCore::DirectionTypes>(3)) {
            if (m_eSide != static_cast<GameCore::DirectionTypes>(2)) {
                if (m_eSide == static_cast<GameCore::DirectionTypes>(1)) terrainBuilder.SetWOfCliff(plot, m_bAdd);
            } else {
                terrainBuilder.SetNWOfCliff(plot, m_bAdd);
            }
        } else {
            terrainBuilder.SetNEOfCliff(plot, m_bAdd);
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d5fcf0
CommandEditCliff::CommandEditCliff(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot) : GameCore::WorldBuilder::Map::BaseCommand(static_cast<GameCore::WorldBuilder::Map::BaseCommand::Type>(6), pkPlot) {
    m_eSide = eSide;
    m_bAdd = bAdd;
}

// Linux XP2 RVA 0x2d5f4c0
const char * CommandEditRiver::GetName() const {
    return "Edit River";
}

// Linux XP2 RVA 0x2d5fc50
bool CommandEditRiver::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f4d0
bool CommandEditRiver::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f480
CommandEditRiver::CommandEditRiver(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot) : GameCore::WorldBuilder::Map::BaseCommand(static_cast<GameCore::WorldBuilder::Map::BaseCommand::Type>(5), pkPlot) {
    m_eSide = eSide;
    m_bAdd = bAdd;
}

// Linux XP2 RVA 0x2d5f1e0
const char * CommandSetImprovement::GetName() const {
    return "Change Improvement";
}

// Linux XP2 RVA 0x2d5f1f0
bool CommandSetImprovement::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f210
bool CommandSetImprovement::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f220
bool CommandSetImprovement::Undo() {
    auto* plot = GetPlot();
    if (plot) {
        const auto improvementType = plot->GetImprovementType();
        const auto improvementOwner = plot->GetImprovementOwner();
        auto& improvementBuilder = GameCore::Map::EditInstance().GetImprovementBuilder();
        improvementBuilder.SetImprovementType(plot, m_eImprovementType, m_eOwner, static_cast<GameCore::DirectionTypes>(-1), false);
        m_eImprovementType = improvementType;
        m_eOwner = improvementOwner;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d5ec20
const char * CommandSetTerrain::GetName() const {
    return "Change Terrain";
}

// Linux XP2 RVA 0x2d5ec30
bool CommandSetTerrain::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5ec50
bool CommandSetTerrain::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5ec60
bool CommandSetTerrain::Undo() {
    auto* plot = GetPlot();
    if (plot) {
        const auto terrainType = plot->GetTerrainType();
        const auto continentType = plot->GetContinentType();
        auto& terrainBuilder = GameCore::Map::EditInstance().GetTerrainBuilder();
        if (m_eTerrainType == terrainType) {
            terrainBuilder.SetContinentType(plot, m_eContinentType);
            GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x13ae3a55), plot->GetLocation(), static_cast<int>(m_eTerrainType));
        } else {
            terrainBuilder.SetTerrainType(plot, m_eTerrainType, m_eContinentType);
        }
        if (m_eContinentType != continentType) GameCore::WorldBuilder::Map::Manager::OnContinentTypeEdited(m_iPlotIndex, m_eContinentType);
        m_eTerrainType = terrainType;
        m_eContinentType = continentType;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d5ebf0
CommandSetTerrain::CommandSetTerrain(GameCore::TerrainTypes eTerrainType, GameCore::ContinentTypes eContinentType, GameCore::Map::Plot::Instance * pkPlot) : GameCore::WorldBuilder::Map::BaseCommand(static_cast<GameCore::WorldBuilder::Map::BaseCommand::Type>(0), pkPlot) {
    m_eTerrainType = eTerrainType;
    m_eContinentType = eContinentType;
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5ebb0
const GameCore::Map::Plot::Instance * BaseCommand::GetPlot() const {
    return GameCore::Map::GetInstance().GetPlot(m_iPlotIndex);
}

// Linux XP2 RVA 0x2d5ebd0
bool BaseCommand::IsValidPlot() const {
    return GameCore::Map::GetInstance().GetPlot(m_iPlotIndex);
}

} // namespace GameCore::WorldBuilder::Map
