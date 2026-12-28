#pragma once
#include "GameCore/WorldBuilder/Command/Manager.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/WorldBuilder/Command/Manager.inl"
namespace GameCore::WorldBuilder::Command {
inline void Manager::Initialize() {
    return;
}
}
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
