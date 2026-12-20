#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/Command/Instance.hpp"

#include <EASTL/list.h>
#include <memory>
#include <utility>

namespace GameCore::WorldBuilder::Command {

class Manager {
public:
    // XP2 declaration 0x2d5a660
    void Add(GameCore::WorldBuilder::Command::Instance * pkInstance);
    Manager();
    ~Manager();
    void Uninitialize();
    // XP2 declaration 0x2d5d050
    void Initialize();
    void ClearRedo();
    void ClearUndo();
    void Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance);
    bool CanUndo();
    // XP2 declaration 0x2d5d160
    bool Undo();
    bool CanRedo();
    // XP2 declaration 0x2d5d230
    bool Redo();
    // XP2 declaration 0x2d5d2f0
    void StartBlock();
    // XP2 declaration 0x2d5d3c0
    void EndBlock();
    // XP2 declaration 0x2d5d430
    static GameCore::WorldBuilder::Command::Manager & GetInstance();
    template<class tCommand, class... tCtorArgs>
    bool Do(tCtorArgs&&... args);
private:
    GameCore::WorldBuilder::Command::InstanceList m_kUndoList;  // 0x0
    GameCore::WorldBuilder::Command::InstanceList m_kRedoList;  // 0x18
    unsigned int m_uiBlockReferenceCount;  // 0x30
};

// Linux XP2 RVA 0x2d61550
// Linux XP2 RVA 0x2d61680
// Linux XP2 RVA 0x2d617b0
// Linux XP2 RVA 0x2d618f0
// Linux XP2 RVA 0x2d61a20
// Linux XP2 RVA 0x2d61b50
// Linux XP2 RVA 0x2d61c80
// Linux XP2 RVA 0x2d61db0
// Linux XP2 RVA 0x2d61f00
// Linux XP2 RVA 0x2d62030
// Linux XP2 RVA 0x2d6e6f0
template<class tCommand, class... tCtorArgs>
bool Manager::Do(tCtorArgs&&... args) {
    InstancePtr command(new tCommand(std::forward<tCtorArgs>(args)...));
    if (!command->IsValid()) return false;
    Add(command);
    return true;
}

} // namespace GameCore::WorldBuilder::Command
