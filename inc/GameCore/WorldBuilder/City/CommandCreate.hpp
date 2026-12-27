#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }

#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/City/BaseCommand.hpp"
#include "String/BasicT.hpp"
#include "String/BasicU8.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::City {

class CommandCreate : public GameCore::WorldBuilder::City::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 957288884, };
protected:
    GameCore::PlotCoord m_kLocation;
    ::String::BasicU8 m_szName;
public:
    // XP2 declaration 0x2d5a800
    virtual uint GetType() const;
    // XP2 declaration 0x2d58760
    CommandCreate(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2d587f0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d588f0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d58900
    virtual bool Undo();
    // XP2 declaration 0x2d58800
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d58810
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::City
