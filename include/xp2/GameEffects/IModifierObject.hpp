#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

// Native base: public std::__1::enable_shared_from_this<GameEffects::IModifierObject>
class IModifierObject {
public:
    // XP2 declaration 0x241cd60
    IModifierObject();
    // XP2 declaration 0x241ee30
    // DWARF: GameEffects::ICityInterface * TryQueryInterface<GameEffects::ICityInterface>();
    GameEffects::ICityInterface * TryQueryInterface(xp2::Specialization<"GameEffects::ICityInterface">);
    // XP2 declaration 0x241ee70
    // DWARF: GameEffects::IDistrictInterface * TryQueryInterface<GameEffects::IDistrictInterface>();
    GameEffects::IDistrictInterface * TryQueryInterface(xp2::Specialization<"GameEffects::IDistrictInterface">);
    // XP2 declaration 0x241eeb0
    // DWARF: GameEffects::IPlayerInterface * TryQueryInterface<GameEffects::IPlayerInterface>();
    GameEffects::IPlayerInterface * TryQueryInterface(xp2::Specialization<"GameEffects::IPlayerInterface">);
    // XP2 declaration 0x241eef0
    // DWARF: GameEffects::IUnitInterface * TryQueryInterface<GameEffects::IUnitInterface>();
    GameEffects::IUnitInterface * TryQueryInterface(xp2::Specialization<"GameEffects::IUnitInterface">);
    // XP2 declaration 0x241f180
    // DWARF: GameEffects::ICityInterface * QueryInterface<GameEffects::ICityInterface>();
    GameEffects::ICityInterface * QueryInterface(xp2::Specialization<"GameEffects::ICityInterface">);
    // XP2 declaration 0x241f270
    // DWARF: GameEffects::ITeamInterface * QueryInterface<GameEffects::ITeamInterface>();
    GameEffects::ITeamInterface * QueryInterface(xp2::Specialization<"GameEffects::ITeamInterface">);
    // XP2 declaration 0x241f3a0
    // DWARF: GameEffects::IPlayerInterface * QueryInterface<GameEffects::IPlayerInterface>();
    GameEffects::IPlayerInterface * QueryInterface(xp2::Specialization<"GameEffects::IPlayerInterface">);
    // XP2 declaration 0x241f420
    // DWARF: GameEffects::IUnitInterface * QueryInterface<GameEffects::IUnitInterface>();
    GameEffects::IUnitInterface * QueryInterface(xp2::Specialization<"GameEffects::IUnitInterface">);
    // XP2 declaration 0x241f4a0
    // DWARF: GameEffects::IProposedCombatInterface * QueryInterface<GameEffects::IProposedCombatInterface>();
    GameEffects::IProposedCombatInterface * QueryInterface(xp2::Specialization<"GameEffects::IProposedCombatInterface">);
    // XP2 declaration 0x241f640
    // DWARF: GameEffects::IPlotInterface * QueryInterface<GameEffects::IPlotInterface>();
    GameEffects::IPlotInterface * QueryInterface(xp2::Specialization<"GameEffects::IPlotInterface">);
    // XP2 declaration 0x241f680
    // DWARF: GameEffects::IPlotYieldsInterface * QueryInterface<GameEffects::IPlotYieldsInterface>();
    GameEffects::IPlotYieldsInterface * QueryInterface(xp2::Specialization<"GameEffects::IPlotYieldsInterface">);
    // XP2 declaration 0x2421a20
    // DWARF: GameEffects::IGameInterface * QueryInterface<GameEffects::IGameInterface>();
    GameEffects::IGameInterface * QueryInterface(xp2::Specialization<"GameEffects::IGameInterface">);
    // XP2 declaration 0x2423440
    // DWARF: GameEffects::IBeliefInterface * QueryInterface<GameEffects::IBeliefInterface>();
    GameEffects::IBeliefInterface * QueryInterface(xp2::Specialization<"GameEffects::IBeliefInterface">);
    // XP2 declaration 0x2423a20
    // DWARF: GameEffects::IDistrictInterface * QueryInterface<GameEffects::IDistrictInterface>();
    GameEffects::IDistrictInterface * QueryInterface(xp2::Specialization<"GameEffects::IDistrictInterface">);
    // XP2 declaration 0x2424af0
    // DWARF: GameEffects::IProposedCombatInterface * TryQueryInterface<GameEffects::IProposedCombatInterface>();
    GameEffects::IProposedCombatInterface * TryQueryInterface(xp2::Specialization<"GameEffects::IProposedCombatInterface">);
    // XP2 declaration 0x2424c50
    // DWARF: GameEffects::IReligionInterface * TryQueryInterface<GameEffects::IReligionInterface>();
    GameEffects::IReligionInterface * TryQueryInterface(xp2::Specialization<"GameEffects::IReligionInterface">);
    // XP2 declaration 0x2424fb0
    // DWARF: GameEffects::ICombatResultsInterface * QueryInterface<GameEffects::ICombatResultsInterface>();
    GameEffects::ICombatResultsInterface * QueryInterface(xp2::Specialization<"GameEffects::ICombatResultsInterface">);
    // XP2 declaration 0x2426330
    // DWARF: GameEffects::IReligionInterface * QueryInterface<GameEffects::IReligionInterface>();
    GameEffects::IReligionInterface * QueryInterface(xp2::Specialization<"GameEffects::IReligionInterface">);
    // XP2 declaration 0x2426cc0
    // DWARF: GameEffects::IPlotInterface * TryQueryInterface<GameEffects::IPlotInterface>();
    GameEffects::IPlotInterface * TryQueryInterface(xp2::Specialization<"GameEffects::IPlotInterface">);
    // XP2 declaration 0x2426d20
    // DWARF: GameEffects::IPlotYieldsInterface * TryQueryInterface<GameEffects::IPlotYieldsInterface>();
    GameEffects::IPlotYieldsInterface * TryQueryInterface(xp2::Specialization<"GameEffects::IPlotYieldsInterface">);
    // XP2 declaration 0x2427380
    // DWARF: GameEffects::IRandomInterface * QueryInterface<GameEffects::IRandomInterface>();
    GameEffects::IRandomInterface * QueryInterface(xp2::Specialization<"GameEffects::IRandomInterface">);
    // XP2 declaration 0x2427810
    // DWARF: GameEffects::IUnitDeathInterface * TryQueryInterface<GameEffects::IUnitDeathInterface>();
    GameEffects::IUnitDeathInterface * TryQueryInterface(xp2::Specialization<"GameEffects::IUnitDeathInterface">);
    // XP2 declaration 0x2427880
    // DWARF: GameEffects::IUnitDeathInterface * QueryInterface<GameEffects::IUnitDeathInterface>();
    GameEffects::IUnitDeathInterface * QueryInterface(xp2::Specialization<"GameEffects::IUnitDeathInterface">);
    // XP2 declaration 0x2427cf0
    // DWARF: GameEffects::IAllianceInterface * QueryInterface<GameEffects::IAllianceInterface>();
    GameEffects::IAllianceInterface * QueryInterface(xp2::Specialization<"GameEffects::IAllianceInterface">);
    // XP2 declaration 0x2427ef0
    // DWARF: GameEffects::IEmergencyInterface * QueryInterface<GameEffects::IEmergencyInterface>();
    GameEffects::IEmergencyInterface * QueryInterface(xp2::Specialization<"GameEffects::IEmergencyInterface">);
    // XP2 declaration 0x2429290
    // DWARF: GameEffects::ICombatResultsInterface * TryQueryInterface<GameEffects::ICombatResultsInterface>();
    GameEffects::ICombatResultsInterface * TryQueryInterface(xp2::Specialization<"GameEffects::ICombatResultsInterface">);
    // XP2 declaration 0x2429510
    // DWARF: GameEffects::IGovernorInterface * QueryInterface<GameEffects::IGovernorInterface>();
    GameEffects::IGovernorInterface * QueryInterface(xp2::Specialization<"GameEffects::IGovernorInterface">);
    // XP2 declaration 0x24296b0
    // DWARF: GameEffects::ITradeRouteInterface * QueryInterface<GameEffects::ITradeRouteInterface>();
    GameEffects::ITradeRouteInterface * QueryInterface(xp2::Specialization<"GameEffects::ITradeRouteInterface">);
    // XP2 declaration 0x242acf0
    // DWARF: GameEffects::IEmergencyInterface * TryQueryInterface<GameEffects::IEmergencyInterface>();
    GameEffects::IEmergencyInterface * TryQueryInterface(xp2::Specialization<"GameEffects::IEmergencyInterface">);
    // XP2 declaration 0x2439e10
    // XP2 declaration 0x2439e20
    virtual ~IModifierObject();
    // XP2 declaration 0x2be2280
    // DWARF: GameEffects::IAllianceInterface * TryQueryInterface<GameEffects::IAllianceInterface>();
    GameEffects::IAllianceInterface * TryQueryInterface(xp2::Specialization<"GameEffects::IAllianceInterface">);
};

} // namespace xp2::GameEffects
