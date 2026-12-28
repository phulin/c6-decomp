#include "GameCore/WorldBuilder/Command/Manager.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/WorldBuilder/Command/Manager.inl"
#include "GameCore/WorldBuilder/Map/CommandEditCliff.hpp"
#include "GameCore/WorldBuilder/Map/CommandEditRiver.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetFeature.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetImprovement.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetResource.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetRevealed.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetRoute.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetTerrain.hpp"
#include "GameCore/WorldBuilder/Player/CommandSetStartPos.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/Command/BlockCommand.hpp"
#include "GameCore/WorldBuilder/Command/Instance.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "au/GameCore/WorldBuilder/Command/Manager.cpp.h"

namespace GameCore::WorldBuilder::Command {

// Linux XP2 RVA 0x2d5cfb0
Manager::Manager()
    : m_uiBlockReferenceCount(0) {}

// Linux XP2 RVA 0x2d5cff0
Manager::~Manager() {
    Uninitialize();
}

// Linux XP2 RVA 0x2d5d030
void Manager::Uninitialize() {
    m_uiBlockReferenceCount = 0;
    ClearRedo();
    ClearUndo();
}

// Linux XP2 RVA 0x2d5d050
void Manager::Initialize() {
    return;
}

// Linux XP2 RVA 0x2d5d060
void Manager::ClearRedo() {
    m_kRedoList.clear();
}

// Linux XP2 RVA 0x2d5d070
void Manager::ClearUndo() {
    m_kUndoList.clear();
    m_uiBlockReferenceCount = 0;
}

// Linux XP2 RVA 0x2d5d090
void Manager::Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance) {
    ClearRedo();
    if (m_kUndoList.size() && m_kUndoList.front()->GetType() == 0x16244647u &&
        !static_cast<BlockCommand*>(m_kUndoList.front().get())->IsClosed()) {
        static_cast<BlockCommand*>(m_kUndoList.front().get())->Add(pkInstance);
        return;
    }
    m_kUndoList.push_front(pkInstance);
}

// Linux XP2 RVA 0x2d5d150
bool Manager::CanUndo() {
    return m_kUndoList.size() != 0;
}

// Linux XP2 RVA 0x2d5d210
bool Manager::CanRedo() {
    return m_kRedoList.size() != 0;
}

template bool Manager::Do<Map::CommandSetTerrain, TerrainTypes&, ContinentTypes&, GameCore::Map::Plot::Instance*&>(
    TerrainTypes&, ContinentTypes&, GameCore::Map::Plot::Instance*&);
template bool Manager::Do<Map::CommandSetTerrain, TerrainTypes, ContinentTypes&, GameCore::Map::Plot::Instance*&>(
    TerrainTypes&&, ContinentTypes&, GameCore::Map::Plot::Instance*&);
template bool Manager::Do<Map::CommandSetFeature, FeatureTypes&, DirectionTypes&, GameCore::Map::Plot::Instance*&>(
    FeatureTypes&, DirectionTypes&, GameCore::Map::Plot::Instance*&);
template bool Manager::Do<Map::CommandSetImprovement, ImprovementTypes&, PlayerTypes&, GameCore::Map::Plot::Instance*&>(
    ImprovementTypes&, PlayerTypes&, GameCore::Map::Plot::Instance*&);
template bool Manager::Do<Map::CommandSetResource, ResourceTypes&, int&, GameCore::Map::Plot::Instance*&>(
    ResourceTypes&, int&, GameCore::Map::Plot::Instance*&);
template bool Manager::Do<Map::CommandSetRoute, RouteTypes&, bool&, GameCore::Map::Plot::Instance*&>(
    RouteTypes&, bool&, GameCore::Map::Plot::Instance*&);
template bool Manager::Do<Map::CommandEditRiver, bool&, DirectionTypes&, GameCore::Map::Plot::Instance*&>(
    bool&, DirectionTypes&, GameCore::Map::Plot::Instance*&);
template bool Manager::Do<Map::CommandEditCliff, bool&, DirectionTypes&, GameCore::Map::Plot::Instance*&>(
    bool&, DirectionTypes&, GameCore::Map::Plot::Instance*&);
template bool Manager::Do<Map::CommandSetRevealed, bool&, PlayerTypes&, const PlotCoord&>(
    bool&, PlayerTypes&, const PlotCoord&);
template bool Manager::Do<Map::CommandSetRevealed, bool&, PlayerTypes&, PlotCoord>(
    bool&, PlayerTypes&, PlotCoord&&);
template bool Manager::Do<Player::CommandSetStartPos, const PlotCoord&, GameCore::Map::StartPosInfo>(
    const PlotCoord&, GameCore::Map::StartPosInfo&&);

} // namespace GameCore::WorldBuilder::Command

namespace GameCore::WorldBuilder::Command {

// Linux XP2 RVA 0x2d5d430
GameCore::WorldBuilder::Command::Manager & Manager::GetInstance() {
    return GameCore::WorldBuilder::Manager::GetInstance().GetCommandManager();
}

} // namespace GameCore::WorldBuilder::Command
