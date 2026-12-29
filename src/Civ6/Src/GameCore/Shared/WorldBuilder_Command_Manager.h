#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Instance.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::WorldBuilder::Command {

class BlockCommand : public GameCore::WorldBuilder::Command::Instance {
    enum class CommandType : uint { COMMAND_TYPE = 371476039, };
protected:
    GameCore::WorldBuilder::Command::InstanceList m_kChildInstances;
    bool m_bIsClosed;
    bool m_bCanUndo;
public:
    // XP2 declaration 0x2d5d6f0
    virtual uint GetType() const;
    // XP2 declaration 0x2d5cd40
    BlockCommand();
    // XP2 declaration 0x2d5cd70
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5cd80
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5cd90
    virtual bool Undo();
    // XP2 declaration 0x2d5ce30
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5ced0
    virtual bool Redo();
    // XP2 declaration 0x2d5d600
    bool IsClosed() const;
    // XP2 declaration 0x2d5cf70
    void SetClosed(bool bState);
    // XP2 declaration 0x2d5cf80
    void Add(GameCore::WorldBuilder::Command::InstancePtr pkInstance);
};

} // namespace GameCore::WorldBuilder::Command

namespace GameCore::WorldBuilder::Command { class Instance; }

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

inline uint BlockCommand::GetType() const {
    return 0x16244647;
}
}

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include <utility>

namespace GameCore::WorldBuilder::Command {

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
template<class CommandType, class... Args>
bool Manager::Do(Args&&... args) {
    InstancePtr command(new (Platform::GetMemBlockType(),
                             "../../../Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h",
                             76, 51, 0) CommandType(std::forward<Args>(args)...));
    if (command->Redo()) {
        Add(command);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d5d600
inline bool BlockCommand::IsClosed() const {
    return m_bIsClosed;
}

} // namespace GameCore::WorldBuilder::Command
