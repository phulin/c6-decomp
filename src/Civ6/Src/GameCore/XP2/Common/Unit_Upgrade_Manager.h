#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Unit::Upgrade {

class Manager : public GameCore::Game::Component::IInstance {
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
public:
    // XP2 declaration 0x2c48a20
    static const GameCore::Unit::Upgrade::Manager & Get();
    // XP2 declaration 0x2c48a40
    static GameCore::Unit::Upgrade::Manager & Edit();
    // XP2 declaration 0x2c48a60
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2c48ae0
    static GameCore::Unit::Upgrade::Manager * CreateComponent();
    // XP2 declaration 0x2c48b80
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2c48b90
    virtual void Uninitialize();
    // XP2 declaration 0x2c48ba0
    virtual void Reset();
    // XP2 declaration 0x2c48b60
    const GameCore::Game::Instance & GetParent() const;
    // XP2 declaration 0x2c48b70
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2c48bd0
    GameCore::UnitTypes GetUpgradeUnitType(const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2c48c40
    int GetUpgradeCost(const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2c48ce0
    bool CanUpgrade(const GameCore::Unit::Instance * pkUnit, bool exclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) const;
    // XP2 declaration 0x2c49340
    GameCore::ResourceTypes ResourceForUpgrade(const GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2c49380
    GameCore::Unit::Instance * GoodyHutUpgradeUnit(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2c49160
    int GetUpgradeResourceCost(const GameCore::Unit::Instance * pkUnit) const;
};

} // namespace GameCore::Unit::Upgrade
