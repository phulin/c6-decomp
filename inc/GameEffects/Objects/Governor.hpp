#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Governor { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "GameCore/GovernorTypes.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/List.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/TeamTypes.hpp"
#include "GameEffects/GovernorSubType.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IGovernorInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/ModifierObjectTypeId.hpp"
#include "GameEffects/Objects/ModifierObject.hpp"
#include "GameEffects/PlotIndex.hpp"
#include "GameEffects/PlotReference.hpp"

namespace GameEffects::Objects {

class Governor : public GameEffects::Objects::ModifierObject, public GameEffects::IGovernorInterface, public GameEffects::ICityInterface, public GameEffects::IGameInterface, public GameEffects::IPlayerInterface, public GameEffects::IPlotInterface, public GameEffects::ITeamInterface {
    GameCore::Player::ComponentID m_Governor;
    GameEffects::GovernorSubType m_SubType;
    int32_t m_SubValue;
public:
    // XP2 declaration 0x23ebac0
    Governor(const GameCore::Governor::Instance * governor, GameEffects::GovernorSubType subType, int32_t subValue);
    // XP2 declaration 0x23ebc00
    virtual ~Governor() = default;
    // XP2 declaration 0x23ebc20
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23ebd30
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23ebeb0
    virtual std::string ToString() const;
    // XP2 declaration 0x23ec250
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23ebc40
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23ebc80
    virtual std::string GetName() const;
    // XP2 declaration 0x23ec0b0
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23ec180
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23ec260
    GameEffects::GovernorSubType GetGovernorSubType() const;
    // XP2 declaration 0x23ec270
    int32_t GetGovernorSubValue() const;
    // XP2 declaration 0x23ec280
    virtual GameCore::City::Instance * EditCity();
    // XP2 declaration 0x23ebce0
    virtual const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x23ec3a0
    virtual GameCore::Player::ComponentID GetCityComponentId() const;
    // XP2 declaration 0x23ec410
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23ec430
    virtual const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x23ec300
    virtual GameCore::Governor::Instance * EditGovernor();
    // XP2 declaration 0x23ec200
    virtual const GameCore::Governor::Instance * GetGovernor() const;
    // XP2 declaration 0x23ec470
    virtual GameCore::Player::ComponentID GetGovernorComponentId() const;
    // XP2 declaration 0x23ec4b0
    virtual GameCore::GovernorTypes GetGovernorType() const;
    // XP2 declaration 0x23ec2d0
    virtual GameCore::Player::Instance * EditPlayer();
    // XP2 declaration 0x23ec360
    virtual const GameCore::Player::Instance * GetPlayer() const;
    // XP2 declaration 0x23ec500
    virtual const GameCore::PlayerTypes GetPlayerId() const;
    // XP2 declaration 0x23ec520
    virtual const GameEffects::PlotReference GetPlot() const;
    // XP2 declaration 0x23ec550
    virtual const GameEffects::PlotIndex GetPlotIndex() const;
    // XP2 declaration 0x23ec580
    virtual const GameCore::PlotCoord GetPlotLocation() const;
    // XP2 declaration 0x23ec5d0
    virtual bool IsFixedLocation() const;
    // XP2 declaration 0x23ec5f0
    virtual const GameCore::TeamTypes GetTeam() const;
    // XP2 declaration 0x23ec620
    virtual const GameCore::Player::List * GetTeamPlayers() const;
};

} // namespace GameEffects::Objects
