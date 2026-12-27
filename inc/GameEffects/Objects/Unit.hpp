#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/List.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/TeamTypes.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/ModifierObjectTypeId.hpp"
#include "GameEffects/Objects/ModifierObject.hpp"
#include "GameEffects/PlotIndex.hpp"
#include "GameEffects/PlotReference.hpp"
#include "GameEffects/UnitSubType.hpp"

namespace GameEffects::Objects {

class Unit : public GameEffects::Objects::ModifierObject, public GameEffects::IUnitInterface, public GameEffects::IPlayerInterface, public GameEffects::IPlotInterface, public GameEffects::ITeamInterface, public GameEffects::IGameInterface {
    GameCore::Player::ComponentID m_Unit;
    GameEffects::UnitSubType m_SubType;
    int32_t m_SubValue;
public:
    // XP2 declaration 0x23f0b90
    Unit(const GameCore::Unit::Instance * unit, GameEffects::UnitSubType subType, int32_t subValue);
    // XP2 declaration 0x23f0cc0
    virtual ~Unit() = default;
    // XP2 declaration 0x23f0ce0
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23f0d00
    virtual GameEffects::ModifierObjectReference GetPrimaryObject();
    // XP2 declaration 0x23f0dd0
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23f0f20
    virtual std::string ToString() const;
    // XP2 declaration 0x23f12b0
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23f0d30
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23f0d70
    virtual std::string GetName() const;
    // XP2 declaration 0x23f1160
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23f1230
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23f12c0
    GameEffects::UnitSubType GetUnitSubType() const;
    // XP2 declaration 0x23f12d0
    int32_t GetUnitSubValue() const;
    // XP2 declaration 0x23f1530
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23f1550
    virtual const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x23f14c0
    virtual const GameCore::TeamTypes GetTeam() const;
    // XP2 declaration 0x23f14f0
    virtual const GameCore::Player::List * GetTeamPlayers() const;
    // XP2 declaration 0x23f1350
    virtual GameCore::Player::Instance * EditPlayer();
    // XP2 declaration 0x23f1390
    virtual const GameCore::Player::Instance * GetPlayer() const;
    // XP2 declaration 0x23f13d0
    virtual const GameCore::PlayerTypes GetPlayerId() const;
    // XP2 declaration 0x23f13f0
    virtual const GameEffects::PlotReference GetPlot() const;
    // XP2 declaration 0x23f1420
    virtual const GameEffects::PlotIndex GetPlotIndex() const;
    // XP2 declaration 0x23f1450
    virtual const GameCore::PlotCoord GetPlotLocation() const;
    // XP2 declaration 0x23f14a0
    virtual bool IsFixedLocation() const;
    // XP2 declaration 0x23f12e0
    virtual GameCore::Unit::Instance * EditUnit();
    // XP2 declaration 0x23f0d20
    virtual const GameCore::Unit::Instance * GetUnit() const;
    // XP2 declaration 0x23f1310
    virtual GameCore::Player::ComponentID GetUnitComponentId() const;
};

} // namespace GameEffects::Objects
