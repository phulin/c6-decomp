#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Instance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/BlockCommand.auto.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Map_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"

// Linux XP2 RVA 0x2d5a810
bool GameCore::WorldBuilder::Command::Instance::IsValid() const {
    return true;
}

namespace GameCore::WorldBuilder::Command {
Instance::Instance() = default;
}

namespace GameCore::WorldBuilder::Command {
Instance::~Instance() = default;
}

namespace GameCore::WorldBuilder::Command {

// Linux XP2 RVA 0x2d5cd80
bool BlockCommand::CanUndo() const {
    return m_bCanUndo;
}

// Linux XP2 RVA 0x2d5cd70
const char * BlockCommand::GetName() const {
    return "Block Command";
}

// Linux XP2 RVA 0x2d5d600
bool BlockCommand::IsClosed() const {
    return m_bIsClosed;
}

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

// Linux XP2 RVA 0x2d5d430
GameCore::WorldBuilder::Command::Manager & Manager::GetInstance() {
    return GameCore::WorldBuilder::Manager::GetInstance().GetCommandManager();
}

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

} // namespace GameCore::WorldBuilder::Command
