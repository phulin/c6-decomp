#pragma once
namespace GameCore::WorldBuilder::Player { class CommandUninitialize; }
namespace GameCore::WorldBuilder::Player { class CommandInitialize; }

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/SlotStatus.hpp"
#include "GameCore/WorldBuilder/Player/BaseCommand.hpp"
#include "String/BasicT.hpp"
#include "String/BasicU8.hpp"

namespace GameCore::WorldBuilder::Player {

class CommandInitializeBase : public GameCore::WorldBuilder::Player::BaseCommand {
    friend class ::GameCore::WorldBuilder::Player::CommandUninitialize;
    friend class ::GameCore::WorldBuilder::Player::CommandInitialize;
    struct State;
    enum States { BEFORE = 0, AFTER = 1, };
    struct State {
        GameCore::SlotStatus m_eSlotStatus;
        ::String::BasicU8 m_szLeaderTypeName;
        ::String::BasicU8 m_szCivilizationTypeName;
    };
protected:
    GameCore::WorldBuilder::Player::CommandInitializeBase::State m_kStates[2];
public:
    // XP2 declaration 0x2d6c970
    CommandInitializeBase(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6cb50
    virtual void Close();
protected:
    // XP2 declaration 0x2d6ca30
    void CopyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States eState);
    // XP2 declaration 0x2d6cac0
    void ApplyState(GameCore::WorldBuilder::Player::CommandInitializeBase::States eState);
};

} // namespace GameCore::WorldBuilder::Player
