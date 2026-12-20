#include "GameCore/WorldBuilder/Command/Manager.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/Command/BlockCommand.hpp"
#include "GameCore/WorldBuilder/Command/Instance.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"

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
    if (!m_kUndoList.empty() && m_kUndoList.front()->GetType() == 0x16244647u) {
        auto* block = static_cast<BlockCommand*>(m_kUndoList.front().get());
        if (!block->IsClosed()) {
            block->Add(pkInstance);
            return;
        }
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

} // namespace GameCore::WorldBuilder::Command
