#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"
#include "uint.hpp"

namespace GameCore::WorldBuilder::Map {

class CommandSetImprovement : public GameCore::WorldBuilder::Map::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-1527335420), };
protected:
    GameCore::ImprovementTypes m_eImprovementType;
    GameCore::PlayerTypes m_eOwner;
public:
    // XP2 declaration 0x2d62210
    virtual uint GetType() const;
    // XP2 declaration 0x2d5f1a0
    CommandSetImprovement(GameCore::ImprovementTypes eImprovementType, GameCore::PlayerTypes eOwner, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d5f1e0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d5f210
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d5f220
    virtual bool Undo();
    // XP2 declaration 0x2d5f1f0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d5f200
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f1a0
inline CommandSetImprovement::CommandSetImprovement(GameCore::ImprovementTypes eImprovementType, GameCore::PlayerTypes eOwner, GameCore::Map::Plot::Instance * pkPlot) : GameCore::WorldBuilder::Map::BaseCommand(static_cast<GameCore::WorldBuilder::Map::BaseCommand::Type>(1), pkPlot) {
    m_eImprovementType = eImprovementType;
    m_eOwner = eOwner;
}

} // namespace GameCore::WorldBuilder::Map
