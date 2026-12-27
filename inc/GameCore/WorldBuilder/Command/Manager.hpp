#pragma once

#include "Libraries.hpp"

namespace GameCore::WorldBuilder::Command { class Instance; }

#include "GameCore/WorldBuilder/Command/InstanceList.hpp"
#include "GameCore/WorldBuilder/Command/InstancePtr.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Command {

class Manager {
    GameCore::WorldBuilder::Command::InstanceList m_kUndoList;
    GameCore::WorldBuilder::Command::InstanceList m_kRedoList;
    uint m_uiBlockReferenceCount;
public:
    // XP2 declaration 0x2d5cfb0
    Manager();
    // XP2 declaration 0x2d5cff0
    ~Manager();
    // XP2 declaration 0x2d5d050
    void Initialize();
    // XP2 declaration 0x2d5d030
    void Uninitialize();
    // XP2 declaration 0x2d5d090
    void Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance);
    // XP2 declaration 0x2d5a660
    void Add(GameCore::WorldBuilder::Command::Instance * pkInstance);
    // XP2 declaration 0x2d5d150
    bool CanUndo();
    // XP2 declaration 0x2d5d160
    bool Undo();
    // XP2 declaration 0x2d5d210
    bool CanRedo();
    // XP2 declaration 0x2d5d230
    bool Redo();
    // XP2 declaration 0x2d5d070
    void ClearUndo();
    // XP2 declaration 0x2d5d060
    void ClearRedo();
    // XP2 declaration 0x2d5d2f0
    void StartBlock();
    // XP2 declaration 0x2d5d3c0
    void EndBlock();
    // XP2 declaration 0x2d5d430
    static GameCore::WorldBuilder::Command::Manager & GetInstance();
private:
    Manager(const GameCore::WorldBuilder::Command::Manager &);
    GameCore::WorldBuilder::Command::Manager & operator=(const GameCore::WorldBuilder::Command::Manager &);
public:
    // XP2 declaration 0x2d61550
    // XP2 declaration 0x2d61680
    // XP2 declaration 0x2d617b0
    // XP2 declaration 0x2d618f0
    // XP2 declaration 0x2d61a20
    // XP2 declaration 0x2d61b50
    // XP2 declaration 0x2d61c80
    // XP2 declaration 0x2d61db0
    // XP2 declaration 0x2d61f00
    // XP2 declaration 0x2d62030
    // XP2 declaration 0x2d6e6f0
    template<class MethodT0, class... MethodArgs>
    bool Do(MethodArgs &&... args);
};

} // namespace GameCore::WorldBuilder::Command
