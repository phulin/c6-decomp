#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Unit::BaseCommand
namespace GameCore::WorldBuilder::Unit {
class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
public:
    // XP2 declaration 0x2d74420
    virtual ~BaseCommand();  // virtual slot 0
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
protected:
    GameCore::Player::UnitID m_eID;  // offset 0x8
    GameCore::UnitTypes m_eUnitType;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Unit::CommandCreate
namespace GameCore::WorldBuilder::Unit {
class CommandCreate : public GameCore::WorldBuilder::Unit::BaseCommand {
public:
    // XP2 declaration 0x2d74390
    virtual ~CommandCreate();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = 2063948460, };
public:
    // XP2 declaration 0x2d743b0
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d73cc0
    CommandCreate(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2d73d20
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d73dc0
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d73dd0
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d73d30
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d73d40
    virtual bool Redo();  // virtual slot 7
protected:
    GameCore::PlotCoord m_kLocation;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Unit::CommandRemove
namespace GameCore::WorldBuilder::Unit {
class CommandRemove : public GameCore::WorldBuilder::Unit::BaseCommand {
public:
    // XP2 declaration 0x2d743c0
    // XP2 declaration 0x2d743f0
    virtual ~CommandRemove();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = -1672239257, };
public:
    // XP2 declaration 0x2d74410
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d73e00
    CommandRemove(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2d73ef0
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d73f40
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d73f50
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d73f00
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d73f10
    virtual bool Redo();  // virtual slot 7
protected:
    GameCore::WorldBuilder::Command::InstanceList m_kCommandList;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Unit::Manager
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
    // No separate body
    Manager(const GameCore::WorldBuilder::Unit::Manager &);
    // No separate body
    GameCore::WorldBuilder::Unit::Manager & operator=(const GameCore::WorldBuilder::Unit::Manager &);
};
}
#endif // XP2 scaffold
