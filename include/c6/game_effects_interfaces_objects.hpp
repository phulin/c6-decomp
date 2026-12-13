#pragma once

#include "c6/effect_owners.hpp"

namespace c6::modifiers::events {

struct RandomInterface : ObjectInterface {
    virtual Id GetRandomValue(Id index) const = 0;
};

struct IRandomInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IUnitDeathInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IAllianceInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IBeliefInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct ICityInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct ICombatResultsInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IDistrictInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IEmergencyInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IGameInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IGovernorInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IPlayerInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IPlotInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IPlotYieldsInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IProposedCombatInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IReligionInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct ITeamInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct ITradeRouteInterface { static ObjectTypeId GetInterfaceTypeId(); };
struct IUnitInterface { static ObjectTypeId GetInterfaceTypeId(); };

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::IAllianceInterface
namespace GameEffects {
class IAllianceInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x242fb80
    IAllianceInterface();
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
    // No separate body
    virtual GameCore::Unit::Instance * EditUnit() = 0;  // virtual slot 0
    // No separate body
    virtual const GameCore::Unit::Instance * GetUnit() const = 0;  // virtual slot 1
    // No separate body
    virtual GameCore::Player::ComponentID GetUnitComponentId() const = 0;  // virtual slot 2
};
}
#endif // XP2 scaffold
