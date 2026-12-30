#pragma once

#include <cstdint>
#include <string>

namespace GameCore::City { class Instance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Objects_ModifierObject.h"

namespace GameEffects::Objects {

class City final : public GameEffects::Objects::ModifierObject, public GameEffects::ICityInterface, public GameEffects::IPlayerInterface, public GameEffects::IPlotInterface, public GameEffects::ITeamInterface, public GameEffects::IGameInterface {
    GameCore::Player::ComponentID m_City;
    GameEffects::CitySubType m_SubType;
    int32_t m_SubValue;
public:
    // XP2 declaration 0x23e8d70
    City(const GameCore::City::Instance * city, GameEffects::CitySubType subType, int32_t subValue);
    // XP2 declaration 0x23e8ea0
    virtual ~City() = default;
    // XP2 declaration 0x23e8ec0
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23e8ee0
    virtual GameEffects::ModifierObjectReference GetPrimaryObject();
    // XP2 declaration 0x23e8ff0
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23e9140
    virtual std::string ToString() const;
    // XP2 declaration 0x23e9460
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23e8f50
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23e8f90
    virtual std::string GetName() const;
    // XP2 declaration 0x23e9310
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23e93e0
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23e9470
    GameEffects::CitySubType GetCitySubType() const;
    // XP2 declaration 0x23e9480
    int32_t GetCitySubValue() const;
    // XP2 declaration 0x23e9490
    virtual GameCore::City::Instance * EditCity();
    // XP2 declaration 0x23e8f00
    virtual const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x23e9530
    virtual GameCore::Player::ComponentID GetCityComponentId() const;
    // XP2 declaration 0x23e9720
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23e9740
    virtual const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x23e96b0
    virtual const GameCore::TeamTypes GetTeam() const;
    // XP2 declaration 0x23e96e0
    virtual const GameCore::Player::List * GetTeamPlayers() const;
    // XP2 declaration 0x23e9570
    virtual GameCore::Player::Instance * EditPlayer();
    // XP2 declaration 0x23e94e0
    virtual const GameCore::Player::Instance * GetPlayer() const;
    // XP2 declaration 0x23e95c0
    virtual const GameCore::PlayerTypes GetPlayerId() const;
    // XP2 declaration 0x23e95e0
    virtual const GameEffects::PlotReference GetPlot() const;
    // XP2 declaration 0x23e9610
    virtual const GameEffects::PlotIndex GetPlotIndex() const;
    // XP2 declaration 0x23e9640
    virtual const GameCore::PlotCoord GetPlotLocation() const;
    // XP2 declaration 0x23e9690
    virtual bool IsFixedLocation() const;
};

} // namespace GameEffects::Objects

namespace GameEffects::Serialization {

struct CityObject_t {
};

} // namespace GameEffects::Serialization

namespace GameEffects::Serialization { struct CityObject_t; }
namespace GameEffects::Serialization { struct GovernorObject_t; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameEffects::Serialization {

// XP2 declaration 0x23e9760
bool Load(::Serialization::IStream & loadFrom, GameEffects::ModifierObjectReference & object, GameEffects::Serialization::CityObject_t);
// XP2 declaration 0x23e98d0
bool Save(::Serialization::OStream & saveTo, const GameEffects::ModifierObjectReference & object, GameEffects::Serialization::CityObject_t);

} // namespace GameEffects::Serialization
