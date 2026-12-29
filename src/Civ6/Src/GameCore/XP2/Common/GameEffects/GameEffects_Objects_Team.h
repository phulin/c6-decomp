#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Objects_ModifierObject.h"

namespace GameEffects::Objects {

class Team : public GameEffects::Objects::ModifierObject, public GameEffects::IPlayerInterface, public GameEffects::ITeamInterface, public GameEffects::IGameInterface {
    GameCore::TeamTypes m_Team;
public:
    // XP2 declaration 0x23ef780
    Team(const GameCore::TeamTypes eTeam);
    // XP2 declaration 0x23ef800
    virtual ~Team() = default;
    // XP2 declaration 0x23ef820
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23ef910
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23efaf0
    virtual std::string ToString() const;
    // XP2 declaration 0x23efc40
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23ef840
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23ef880
    virtual std::string GetName() const;
    // XP2 declaration 0x23efa00
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23efa90
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23efd60
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23efd80
    virtual const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x23efc50
    virtual GameCore::Player::Instance * EditPlayer();
    // XP2 declaration 0x23efc90
    virtual const GameCore::Player::Instance * GetPlayer() const;
    // XP2 declaration 0x23efcd0
    virtual const GameCore::PlayerTypes GetPlayerId() const;
    // XP2 declaration 0x23efda0
    virtual const GameCore::TeamTypes GetTeam() const;
    // XP2 declaration 0x23efdc0
    virtual const GameCore::Player::List * GetTeamPlayers() const;
};

} // namespace GameEffects::Objects
