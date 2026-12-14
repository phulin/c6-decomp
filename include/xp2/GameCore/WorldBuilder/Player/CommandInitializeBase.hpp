#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/WorldBuilder/Player/BaseCommand.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

class CommandInitializeBase : public GameCore::WorldBuilder::Player::BaseCommand {
public:
    class State;
protected:
    CommandInitializeBase() = default;
public:
    // XP2 declaration 0x2d6c970
    CommandInitializeBase(GameCore::PlayerTypes ePlayer);
protected:
    // XP2 declaration 0x2d6ca30
    // DWARF: void CopyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States eState);
    void CopyState(xp2::Type<"GameCore::WorldBuilder::Player::CommandInitializeBase::States"> eState);
    // XP2 declaration 0x2d6cac0
    // DWARF: void ApplyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States eState);
    void ApplyState(xp2::Type<"GameCore::WorldBuilder::Player::CommandInitializeBase::States"> eState);
public:
    // XP2 declaration 0x2d6cb50
    virtual void Close();
    // XP2 declaration 0x2d6e800
    // XP2 declaration 0x2d6e840
    virtual ~CommandInitializeBase();
private:
    xp2::Type<"GameCore::WorldBuilder::Player::CommandInitializeBase::State[2]"> m_kStates;  // 0x10
};

class CommandInitializeBase::State {
public:
    // XP2 declaration 0x2d6e690
    State();
    // XP2 declaration 0x2d6e6d0
    ~State();
private:
    GameCore::SlotStatus m_eSlotStatus;  // 0x0
    String::BasicU8 m_szLeaderTypeName;  // 0x8
    String::BasicU8 m_szCivilizationTypeName;  // 0x10
};

} // namespace xp2::GameCore::WorldBuilder::Player
