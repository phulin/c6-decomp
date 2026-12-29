#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Trade { class Route; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Objects_ModifierObject.h"

namespace GameEffects::Objects {

class PotentialTradeRoute : public GameEffects::Objects::ModifierObject, public GameEffects::ITradeRouteInterface, public GameEffects::IGameInterface, public GameEffects::IPlayerInterface {
    GameCore::Player::CityID m_OriginCity;
    GameCore::Player::CityID m_DestinationCity;
public:
    // XP2 declaration 0x23ee650
    PotentialTradeRoute(const GameCore::Player::CityID & start, const GameCore::Player::CityID & end);
    // XP2 declaration 0x23ee720
    virtual ~PotentialTradeRoute() = default;
    // XP2 declaration 0x23ee740
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23ee940
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23eea30
    virtual std::string ToString() const;
    // XP2 declaration 0x23eec10
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23ee760
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23ee7a0
    virtual std::string GetName() const;
    // XP2 declaration 0x23eec20
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23eecf0
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23eedb0
    virtual GameCore::Trade::Route * EditRoute();
    // XP2 declaration 0x23eee20
    virtual const GameCore::Trade::Route * GetRoute() const;
    // XP2 declaration 0x23eee90
    virtual const GameCore::Player::CityID GetOriginCity() const;
    // XP2 declaration 0x23eeed0
    virtual const GameCore::Player::CityID GetDestinationCity() const;
    // XP2 declaration 0x23eed70
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23eed90
    virtual const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x23eef10
    virtual GameCore::Player::Instance * EditPlayer();
    // XP2 declaration 0x23eef50
    virtual const GameCore::Player::Instance * GetPlayer() const;
    // XP2 declaration 0x23eef90
    virtual const GameCore::PlayerTypes GetPlayerId() const;
};

} // namespace GameEffects::Objects
