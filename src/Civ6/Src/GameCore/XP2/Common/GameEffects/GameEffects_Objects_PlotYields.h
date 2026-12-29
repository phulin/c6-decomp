#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Objects_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"

namespace GameEffects::Objects {

class PlotYields final : public GameEffects::Objects::ModifierObject, public GameEffects::ICityInterface, public GameEffects::IGameInterface, public GameEffects::IPlayerInterface, public GameEffects::IPlotInterface, public GameEffects::IPlotYieldsInterface, public GameEffects::ITeamInterface {
    GameEffects::PlotYieldData m_PlotYields;
public:
    // XP2 declaration 0x23edd30
    PlotYields(const GameCore::Map::Plot::Instance * pPlot, const GameCore::City::Instance * pCity, GameCore::ImprovementTypes eImprovementOverride);
    // XP2 declaration 0x2438c80
    // XP2 declaration 0x2438d00
    virtual ~PlotYields() = default;
    // XP2 declaration 0x23ede20
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x23edec0
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x23ee010
    virtual std::string ToString() const;
    // XP2 declaration 0x23ee240
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23ede40
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x23ede80
    virtual std::string GetName() const;
    // XP2 declaration 0x23ee150
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23ee1e0
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23ee250
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x23ee270
    virtual const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x23ee290
    virtual GameEffects::PlotYieldData & EditPlotYields();
    // XP2 declaration 0x23ee2b0
    virtual const GameEffects::PlotYieldData & GetPlotYields() const;
    // XP2 declaration 0x23ee2d0
    virtual const GameEffects::PlotReference GetPlot() const;
    // XP2 declaration 0x23ee300
    virtual const GameEffects::PlotIndex GetPlotIndex() const;
    // XP2 declaration 0x23ee460
    virtual bool IsFixedLocation() const;
    // XP2 declaration 0x23ee320
    virtual GameCore::Player::Instance * EditPlayer();
    // XP2 declaration 0x23ee3b0
    virtual const GameCore::Player::Instance * GetPlayer() const;
    // XP2 declaration 0x23ee350
    virtual const GameCore::PlayerTypes GetPlayerId() const;
    // XP2 declaration 0x23ee400
    virtual const GameCore::PlotCoord GetPlotLocation() const;
    // XP2 declaration 0x23ee480
    virtual GameCore::City::Instance * EditCity();
    // XP2 declaration 0x23ee550
    virtual const GameCore::City::Instance * GetCity() const;
    // XP2 declaration 0x23ee4e0
    virtual GameCore::Player::ComponentID GetCityComponentId() const;
    // XP2 declaration 0x23ee5e0
    virtual const GameCore::TeamTypes GetTeam() const;
    // XP2 declaration 0x23ee610
    virtual const GameCore::Player::List * GetTeamPlayers() const;
};

} // namespace GameEffects::Objects
