#pragma once

#if 0 // XP2 scaffold
// GameEffects::IAllianceInterface
namespace GameEffects {
class IAllianceInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x242fb80
    IAllianceInterface();
    // XP2 declaration 0x2561e60  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual const GameEffects::AllianceReference GetAlliance() const = 0;  // virtual slot 0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IBeliefInterface
namespace GameEffects {
class IBeliefInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x242fbc0
    IBeliefInterface();
    // XP2 declaration 0x24d1530  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual const GameEffects::BeliefReference GetBelief() const = 0;  // virtual slot 0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ICityInterface
namespace GameEffects {
class ICityInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x242fc20
    ICityInterface();
    // XP2 declaration 0x24569c0  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual GameCore::City::Instance * EditCity() = 0;  // virtual slot 0
    // No separate body
    virtual const GameCore::City::Instance * GetCity() const = 0;  // virtual slot 1
    // No separate body
    virtual GameCore::Player::ComponentID GetCityComponentId() const = 0;  // virtual slot 2
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ICombatResultsInterface
namespace GameEffects {
class ICombatResultsInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2424a70
    ICombatResultsInterface();
    // XP2 declaration 0x245cd80  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual const GameCore::Combat::Results * GetCombatResults() const = 0;  // virtual slot 0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IDistrictInterface
namespace GameEffects {
class IDistrictInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x242fcb0
    IDistrictInterface();
    // XP2 declaration 0x24569e0  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual GameCore::District::Instance * EditDistrict() = 0;  // virtual slot 0
    // No separate body
    virtual const GameCore::District::Instance * GetDistrict() const = 0;  // virtual slot 1
    // No separate body
    virtual GameCore::Player::ComponentID GetDistrictComponentId() const = 0;  // virtual slot 2
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IEmergencyInterface
namespace GameEffects {
class IEmergencyInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x242fd10
    IEmergencyInterface();
    // XP2 declaration 0x25672b0  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual const GameEffects::EmergencyReference GetEmergency() const = 0;  // virtual slot 0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IGameInterface
namespace GameEffects {
class IGameInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2424970
    IGameInterface();
    // XP2 declaration 0x2459c00  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual GameCore::Game::Instance * EditGame() = 0;  // virtual slot 0
    // No separate body
    virtual const GameCore::Game::Instance * GetGame() const = 0;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IGovernorInterface
namespace GameEffects {
class IGovernorInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x242fd80
    IGovernorInterface();
    // XP2 declaration 0x2583550  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual GameCore::Governor::Instance * EditGovernor() = 0;  // virtual slot 0
    // No separate body
    virtual const GameCore::Governor::Instance * GetGovernor() const = 0;  // virtual slot 1
    // No separate body
    virtual GameCore::Player::ComponentID GetGovernorComponentId() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::GovernorTypes GetGovernorType() const = 0;  // virtual slot 3
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IImprovementInterface
namespace GameEffects {
class IImprovementInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x242fe20
    IImprovementInterface();
    // No separate body
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual GameCore::ImprovementTypes GetImprovement() const = 0;  // virtual slot 0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IPlayerInterface
namespace GameEffects {
class IPlayerInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x242fc30
    IPlayerInterface();
    // XP2 declaration 0x2456a00  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual GameCore::Player::Instance * EditPlayer() = 0;  // virtual slot 0
    // No separate body
    virtual const GameCore::Player::Instance * GetPlayer() const = 0;  // virtual slot 1
    // No separate body
    virtual const GameCore::PlayerTypes GetPlayerId() const = 0;  // virtual slot 2
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IPlotInterface
namespace GameEffects {
class IPlotInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2424980
    IPlotInterface();
    // XP2 declaration 0x24652c0  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual const GameEffects::PlotReference GetPlot() const = 0;  // virtual slot 0
    // No separate body
    virtual const GameEffects::PlotIndex GetPlotIndex() const = 0;  // virtual slot 1
    // No separate body
    virtual const GameCore::PlotCoord GetPlotLocation() const = 0;  // virtual slot 2
    // No separate body
    virtual bool IsFixedLocation() const = 0;  // virtual slot 3
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IPlotYieldsInterface
namespace GameEffects {
class IPlotYieldsInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x242fed0
    IPlotYieldsInterface();
    // XP2 declaration 0x2459c20  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual GameEffects::PlotYieldData & EditPlotYields() = 0;  // virtual slot 0
    // No separate body
    virtual const GameEffects::PlotYieldData & GetPlotYields() const = 0;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IProposedCombatInterface
namespace GameEffects {
class IProposedCombatInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x242ff50
    IProposedCombatInterface();
    // XP2 declaration 0x2462910  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual GameEffects::ProposedCombat * EditCombat() = 0;  // virtual slot 0
    // No separate body
    virtual const GameEffects::ProposedCombat * GetCombat() const = 0;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IRandomInterface
namespace GameEffects {
class IRandomInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2424990
    IRandomInterface();
    // XP2 declaration 0x254e760
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual int GetRandomValue(int) const = 0;  // virtual slot 0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IReligionInterface
namespace GameEffects {
class IReligionInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x242fbd0
    IReligionInterface();
    // XP2 declaration 0x24fee20  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual const GameEffects::ReligionReference GetReligion() const = 0;  // virtual slot 0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ITeamInterface
namespace GameEffects {
class ITeamInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x242fc40
    ITeamInterface();
    // XP2 declaration 0x245d690  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual const GameCore::TeamTypes GetTeam() const = 0;  // virtual slot 0
    // No separate body
    virtual const GameCore::Player::List * GetTeamPlayers() const = 0;  // virtual slot 1
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ITradeRouteInterface
namespace GameEffects {
class ITradeRouteInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x242fee0
    ITradeRouteInterface();
    // XP2 declaration 0x25a3b60  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual GameCore::Trade::Route * EditRoute() = 0;  // virtual slot 0
    // No separate body
    virtual const GameCore::Trade::Route * GetRoute() const = 0;  // virtual slot 1
    // No separate body
    virtual const GameCore::Player::CityID GetOriginCity() const = 0;  // virtual slot 2
    // No separate body
    virtual const GameCore::Player::CityID GetDestinationCity() const = 0;  // virtual slot 3
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IUnitDeathInterface
namespace GameEffects {
class IUnitDeathInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2424a80
    IUnitDeathInterface();
    // XP2 declaration 0x2556550
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual const GameCore::UnitTypes GetVictimUnitType() const = 0;  // virtual slot 0
    // No separate body
    virtual const GameCore::PlayerTypes GetVictimPlayerType() const = 0;  // virtual slot 1
    // No separate body
    virtual const GameCore::UnitTypes GetKillerUnitType() const = 0;  // virtual slot 2
    // No separate body
    virtual const GameCore::DistrictTypes GetKillerDistrictType() const = 0;  // virtual slot 3
    // No separate body
    virtual const GameCore::PlayerTypes GetKillerPlayerType() const = 0;  // virtual slot 4
    // No separate body
    virtual const int GetTurnOfDeath() const = 0;  // virtual slot 5
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IUnitInterface
namespace GameEffects {
class IUnitInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x24300f0
    IUnitInterface();
    // XP2 declaration 0x2456a20  stock effect-adapter
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    // No separate body
    virtual GameCore::Unit::Instance * EditUnit() = 0;  // virtual slot 0
    // No separate body
    virtual const GameCore::Unit::Instance * GetUnit() const = 0;  // virtual slot 1
    // No separate body
    virtual GameCore::Player::ComponentID GetUnitComponentId() const = 0;  // virtual slot 2
};
}
#endif // XP2 scaffold
