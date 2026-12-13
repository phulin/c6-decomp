#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Command::Instance
namespace GameCore::WorldBuilder::Command {
class Instance {
public:
    // XP2 declaration 0x2d5cd10
    Instance();
    // XP2 declaration 0x2d5cd20
    // XP2 declaration 0x2d5cd30
    virtual ~Instance();  // virtual slot 0
    // No separate body
    virtual uint GetType() const = 0;  // virtual slot 2
    // No separate body
    virtual const char * GetName() const = 0;  // virtual slot 3
    // No separate body
    virtual bool CanUndo() const = 0;  // virtual slot 4
    // No separate body
    virtual bool Undo() = 0;  // virtual slot 5
    // No separate body
    virtual bool CanRedo() const = 0;  // virtual slot 6
    // No separate body
    virtual bool Redo() = 0;  // virtual slot 7
    // XP2 declaration 0x2d5a810
    virtual bool IsValid() const;  // virtual slot 8
};
}
#endif // XP2 scaffold
