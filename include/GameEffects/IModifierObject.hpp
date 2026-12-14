#pragma once

#include "XP2/Types.hpp"

namespace GameEffects {

class IModifierObject : public std::enable_shared_from_this<IModifierObject> {
public:
    IModifierObject();
    virtual ~IModifierObject();
    virtual int GetInstanceId() const = 0;

    template<class Interface>
    Interface* TryQueryInterface();

    template<class Interface>
    Interface* QueryInterface();
};

// XP2 declaration 0x241ee30
template<> ICityInterface* IModifierObject::TryQueryInterface<ICityInterface>();

// XP2 declaration 0x241ee70
template<> IDistrictInterface* IModifierObject::TryQueryInterface<IDistrictInterface>();

// XP2 declaration 0x241eeb0
template<> IPlayerInterface* IModifierObject::TryQueryInterface<IPlayerInterface>();

// XP2 declaration 0x241eef0
template<> IUnitInterface* IModifierObject::TryQueryInterface<IUnitInterface>();

// XP2 declaration 0x2424af0
template<> IProposedCombatInterface* IModifierObject::TryQueryInterface<IProposedCombatInterface>();

// XP2 declaration 0x2424c50
template<> IReligionInterface* IModifierObject::TryQueryInterface<IReligionInterface>();

// XP2 declaration 0x2426cc0
template<> IPlotInterface* IModifierObject::TryQueryInterface<IPlotInterface>();

// XP2 declaration 0x2426d20
template<> IPlotYieldsInterface* IModifierObject::TryQueryInterface<IPlotYieldsInterface>();

// XP2 declaration 0x2427810
template<> IUnitDeathInterface* IModifierObject::TryQueryInterface<IUnitDeathInterface>();

// XP2 declaration 0x2429290
template<> ICombatResultsInterface* IModifierObject::TryQueryInterface<ICombatResultsInterface>();

// XP2 declaration 0x242acf0
template<> IEmergencyInterface* IModifierObject::TryQueryInterface<IEmergencyInterface>();

// XP2 declaration 0x2be2280
template<> IAllianceInterface* IModifierObject::TryQueryInterface<IAllianceInterface>();

// XP2 declaration 0x241f180
template<> ICityInterface* IModifierObject::QueryInterface<ICityInterface>();

// XP2 declaration 0x241f270
template<> ITeamInterface* IModifierObject::QueryInterface<ITeamInterface>();

// XP2 declaration 0x241f3a0
template<> IPlayerInterface* IModifierObject::QueryInterface<IPlayerInterface>();

// XP2 declaration 0x241f420
template<> IUnitInterface* IModifierObject::QueryInterface<IUnitInterface>();

// XP2 declaration 0x241f4a0
template<> IProposedCombatInterface* IModifierObject::QueryInterface<IProposedCombatInterface>();

// XP2 declaration 0x241f640
template<> IPlotInterface* IModifierObject::QueryInterface<IPlotInterface>();

// XP2 declaration 0x241f680
template<> IPlotYieldsInterface* IModifierObject::QueryInterface<IPlotYieldsInterface>();

// XP2 declaration 0x2421a20
template<> IGameInterface* IModifierObject::QueryInterface<IGameInterface>();

// XP2 declaration 0x2423440
template<> IBeliefInterface* IModifierObject::QueryInterface<IBeliefInterface>();

// XP2 declaration 0x2423a20
template<> IDistrictInterface* IModifierObject::QueryInterface<IDistrictInterface>();

// XP2 declaration 0x2424fb0
template<> ICombatResultsInterface* IModifierObject::QueryInterface<ICombatResultsInterface>();

// XP2 declaration 0x2426330
template<> IReligionInterface* IModifierObject::QueryInterface<IReligionInterface>();

// XP2 declaration 0x2427380
template<> IRandomInterface* IModifierObject::QueryInterface<IRandomInterface>();

// XP2 declaration 0x2427880
template<> IUnitDeathInterface* IModifierObject::QueryInterface<IUnitDeathInterface>();

// XP2 declaration 0x2427cf0
template<> IAllianceInterface* IModifierObject::QueryInterface<IAllianceInterface>();

// XP2 declaration 0x2427ef0
template<> IEmergencyInterface* IModifierObject::QueryInterface<IEmergencyInterface>();

// XP2 declaration 0x2429510
template<> IGovernorInterface* IModifierObject::QueryInterface<IGovernorInterface>();

// XP2 declaration 0x24296b0
template<> ITradeRouteInterface* IModifierObject::QueryInterface<ITradeRouteInterface>();

} // namespace GameEffects
