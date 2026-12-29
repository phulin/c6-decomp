#pragma once
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
namespace GameCore::WorldBuilder::Command {
inline void Manager::ClearRedo() {
    m_kRedoList.clear();
}
}
namespace GameCore::WorldBuilder::Command {
inline void Manager::ClearUndo() {
    m_kUndoList.clear();
    m_uiBlockReferenceCount = 0;
}
}
