#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameCore::Player { class Units; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Instance.h"

namespace GameCore::WorldBuilder::Unit {

class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
protected:
    GameCore::Player::UnitID m_eID;
    GameCore::UnitTypes m_eUnitType;
public:
    // XP2 declaration 0x2d73b00
    BaseCommand(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2d73b80
    bool IsValidID() const;
    // XP2 declaration 0x2d73be0
    bool IsValidPlayer() const;
    // XP2 declaration 0x2d73c10
    GameCore::Player::Instance * GetPlayer();
    // XP2 declaration 0x2d73c60
    GameCore::Player::Units * GetPlayerUnits();
    // XP2 declaration 0x2d73c80
    GameCore::Unit::Instance * GetUnit();
};

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::Unit { class Instance; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::WorldBuilder::Unit {

class CommandCreate : public GameCore::WorldBuilder::Unit::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 2063948460, };
protected:
    GameCore::PlotCoord m_kLocation;
public:
    // XP2 declaration 0x2d743b0
    virtual uint GetType() const;
    // XP2 declaration 0x2d73cc0
    CommandCreate(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2d73d20
    virtual const char * GetName() const;
    // XP2 declaration 0x2d73dc0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d73dd0
    virtual bool Undo();
    // XP2 declaration 0x2d73d30
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d73d40
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::Unit { class Instance; }

namespace GameCore::WorldBuilder::Unit {

class CommandRemove : public GameCore::WorldBuilder::Unit::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-1672239257), };
protected:
    GameCore::WorldBuilder::Command::InstanceList m_kCommandList;
public:
    // XP2 declaration 0x2d74410
    virtual uint GetType() const;
    // XP2 declaration 0x2d73e00
    CommandRemove(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2d73ef0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d73f40
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d73f50
    virtual bool Undo();
    // XP2 declaration 0x2d73f00
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d73f10
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::Unit

namespace GameCore::Player { class UnitID; }
namespace GameCore { struct PlotCoord; }

namespace GameCore::WorldBuilder::Unit {

class Manager {
public:
    // XP2 declaration 0x2d73fe0
    Manager();
    // XP2 declaration 0x2d73ff0
    ~Manager();
    // XP2 declaration 0x2d74000
    void Initialize();
    // XP2 declaration 0x2d74010
    void Uninitialize();
    // XP2 declaration 0x2d74020
    GameCore::Player::UnitID Create(GameCore::UnitTypes eUnit, GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d74130
    void Remove(const GameCore::Player::UnitID & kUnit);
    // XP2 declaration 0x2d741e0
    void RemoveAll(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d74310
    static GameCore::WorldBuilder::Unit::Manager & GetInstance();
private:
    Manager(const GameCore::WorldBuilder::Unit::Manager &);
    GameCore::WorldBuilder::Unit::Manager & operator=(const GameCore::WorldBuilder::Unit::Manager &);
};

inline uint CommandCreate::GetType() const {
    return 0x7b055aac;
}
}

namespace GameCore::WorldBuilder::Unit {
inline uint CommandRemove::GetType() const {
    return 0x9c53a767;
}
}

namespace GameCore::WorldBuilder::Unit {
inline Manager::~Manager() = default;
}
