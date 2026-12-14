#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/City/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::City {

class CommandCreate : public GameCore::WorldBuilder::City::BaseCommand {
public:
    // XP2 declaration 0x2d58760
    CommandCreate(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2d587f0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d58800
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d58810
    virtual bool Redo();
    // XP2 declaration 0x2d588f0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d58900
    virtual bool Undo();
    // XP2 declaration 0x2d5a7b0
    // XP2 declaration 0x2d5a7e0
    virtual ~CommandCreate();
    // XP2 declaration 0x2d5a800
    virtual unsigned int GetType() const;
private:
    GameCore::PlotCoord m_kLocation;  // 0x10
    String::BasicU8 m_szName;  // 0x18
};

} // namespace xp2::GameCore::WorldBuilder::City
