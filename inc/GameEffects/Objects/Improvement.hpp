#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Player/List.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/TeamTypes.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IImprovementInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/ImprovementReference.hpp"
#include "GameEffects/ModifierObjectTypeId.hpp"
#include "GameEffects/Objects/ModifierObject.hpp"
#include "GameEffects/PlotIndex.hpp"
#include "GameEffects/PlotReference.hpp"

namespace GameEffects::Objects {

class Improvement : public GameEffects::Objects::ModifierObject, public GameEffects::ICityInterface, public GameEffects::IImprovementInterface, public GameEffects::IPlotInterface, public GameEffects::IPlayerInterface, public GameEffects::ITeamInterface, public GameEffects::IGameInterface {
    GameEffects::ImprovementReference m_Improvement;
public:
    // XP2 declaration 0x23ec890
    Improvement(const GameEffects::ImprovementReference & Improvement);
    // XP2 declaration 0x23ec980
    virtual ~Improvement() = default;
    // XP2 declaration 0x23ec9a0
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23eca80
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23ecc60
    virtual std::string ToString() const;
    // XP2 declaration 0x23ecdf0
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23ec9c0
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23eca00
    virtual std::string GetName() const;
    // XP2 declaration 0x23ece00
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23ece90
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23ecf00
    virtual GameCore::ImprovementTypes GetImprovement() const;
    // XP2 declaration 0x23ecf20
    virtual GameCore::City::Instance * EditCity();
    // XP2 declaration 0x23ecc10
    virtual const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x23ecf70
    virtual GameCore::Player::ComponentID GetCityComponentId() const;
    // XP2 declaration 0x23ed1b0
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23ed1d0
    virtual const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x23ed0d0
    virtual GameCore::Player::Instance * EditPlayer();
    // XP2 declaration 0x23ecf90
    virtual const GameCore::Player::Instance * GetPlayer() const;
    // XP2 declaration 0x23ed100
    virtual const GameCore::PlayerTypes GetPlayerId() const;
    // XP2 declaration 0x23ed140
    virtual const GameCore::TeamTypes GetTeam() const;
    // XP2 declaration 0x23ed170
    virtual const GameCore::Player::List * GetTeamPlayers() const;
    // XP2 declaration 0x23ed000
    virtual const GameEffects::PlotReference GetPlot() const;
    // XP2 declaration 0x23ed040
    virtual const GameEffects::PlotIndex GetPlotIndex() const;
    // XP2 declaration 0x23ed060
    virtual const GameCore::PlotCoord GetPlotLocation() const;
    // XP2 declaration 0x23ed0b0
    virtual bool IsFixedLocation() const;
};

} // namespace GameEffects::Objects
