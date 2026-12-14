#pragma once

#include "XP2/Types.hpp"
#include "GameCore/WorldBuilder/Player/BaseCommand.hpp"

namespace GameCore::WorldBuilder::Player {

class CommandInitializeBase : public GameCore::WorldBuilder::Player::BaseCommand {
    enum States { BEFORE = 0, AFTER = 1 };

    struct State {
        // XP2 declaration 0x2d6e690
        State();
        // XP2 declaration 0x2d6e6d0
        ~State();
        GameCore::SlotStatus m_eSlotStatus;  // 0x0
        String::BasicU8 m_szLeaderTypeName;  // 0x8
        String::BasicU8 m_szCivilizationTypeName;  // 0x10
    };

protected:
    CommandInitializeBase() = default;
public:
    // XP2 declaration 0x2d6c970
    CommandInitializeBase(GameCore::PlayerTypes ePlayer);
protected:
    // XP2 declaration 0x2d6ca30
    // DWARF: void CopyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States eState);
    void CopyState(States eState);
    // XP2 declaration 0x2d6cac0
    // DWARF: void ApplyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States eState);
    void ApplyState(States eState);
public:
    // XP2 declaration 0x2d6cb50
    virtual void Close();
    // XP2 declaration 0x2d6e800
    // XP2 declaration 0x2d6e840
    virtual ~CommandInitializeBase();
private:
    State m_kStates[2];  // 0x10
};

} // namespace GameCore::WorldBuilder::Player
