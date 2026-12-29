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

class TradeRoute : public GameEffects::Objects::ModifierObject, public GameEffects::ITradeRouteInterface, public GameEffects::IGameInterface, public GameEffects::IPlayerInterface {
    GameCore::Player::CityID m_OriginCity;
    GameCore::Player::CityID m_DestinationCity;
public:
    // XP2 declaration 0x23effa0
    TradeRoute(const GameCore::Trade::Route * route);
    // XP2 declaration 0x23f0080
    TradeRoute(const GameCore::Player::CityID & start, const GameCore::Player::CityID & end);
    // XP2 declaration 0x23f0150
    virtual ~TradeRoute() = default;
    // XP2 declaration 0x23f0170
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23f0370
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23f0460
    virtual std::string ToString() const;
    // XP2 declaration 0x23f0640
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23f0190
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23f01d0
    virtual std::string GetName() const;
    // XP2 declaration 0x23f0650
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23f0720
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23f07e0
    virtual GameCore::Trade::Route * EditRoute();
    // XP2 declaration 0x23f0850
    virtual const GameCore::Trade::Route * GetRoute() const;
    // XP2 declaration 0x23f08c0
    virtual const GameCore::Player::CityID GetOriginCity() const;
    // XP2 declaration 0x23f0900
    virtual const GameCore::Player::CityID GetDestinationCity() const;
    // XP2 declaration 0x23f07a0
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23f07c0
    virtual const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x23f0940
    virtual GameCore::Player::Instance * EditPlayer();
    // XP2 declaration 0x23f0980
    virtual const GameCore::Player::Instance * GetPlayer() const;
    // XP2 declaration 0x23f09c0
    virtual const GameCore::PlayerTypes GetPlayerId() const;
};

} // namespace GameEffects::Objects
