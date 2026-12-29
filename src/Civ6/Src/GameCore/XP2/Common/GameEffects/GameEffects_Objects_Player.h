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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Objects_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Objects {

class Player : public GameEffects::Objects::ModifierObject, public GameEffects::IPlayerInterface, public GameEffects::ITeamInterface, public GameEffects::IGameInterface {
    GameCore::PlayerTypes m_Player;
    GameEffects::PlayerSubType m_SubType;
    int32_t m_SubValue;
public:
    // XP2 declaration 0x23ed4c0
    Player(const GameCore::Player::Instance * player, GameEffects::PlayerSubType subType, int32_t subValue);
    // XP2 declaration 0x23ed590
    virtual ~Player() = default;
    // XP2 declaration 0x23ed5b0
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23ed5d0
    virtual GameEffects::ModifierObjectReference GetPrimaryObject();
    // XP2 declaration 0x23ed690
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23ed8c0
    virtual std::string ToString() const;
    // XP2 declaration 0x23eda10
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23ed5f0
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23ed630
    virtual std::string GetName() const;
    // XP2 declaration 0x23ed780
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23ed840
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23eda20
    GameEffects::PlayerSubType GetPlayerSubType() const;
    // XP2 declaration 0x23eda30
    int32_t GetPlayerSubValue() const;
    // XP2 declaration 0x23edb30
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23edb50
    virtual const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x23edac0
    virtual const GameCore::TeamTypes GetTeam() const;
    // XP2 declaration 0x23edaf0
    virtual const GameCore::Player::List * GetTeamPlayers() const;
    // XP2 declaration 0x23eda40
    virtual GameCore::Player::Instance * EditPlayer();
    // XP2 declaration 0x23eda70
    virtual const GameCore::Player::Instance * GetPlayer() const;
    // XP2 declaration 0x23edaa0
    virtual const GameCore::PlayerTypes GetPlayerId() const;
};

} // namespace GameEffects::Objects
