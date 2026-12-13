#pragma once

#if 0 // XP2 scaffold
// GameEffects::IModifierObject
namespace GameEffects {
class IModifierObject : public std::__1::enable_shared_from_this<GameEffects::IModifierObject> {
public:
    // XP2 declaration 0x241cd60
    IModifierObject();
    // XP2 declaration 0x2439e10
    // XP2 declaration 0x2439e20
    virtual ~IModifierObject();  // virtual slot 0
    // No separate body
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const = 0;  // virtual slot 2
    // XP2 declaration 0x241f180
    GameEffects::ICityInterface * QueryInterface<GameEffects::ICityInterface>();
    // XP2 declaration 0x241f270
    GameEffects::ITeamInterface * QueryInterface<GameEffects::ITeamInterface>();
    // XP2 declaration 0x241f3a0
    GameEffects::IPlayerInterface * QueryInterface<GameEffects::IPlayerInterface>();
    // XP2 declaration 0x241f420
    GameEffects::IUnitInterface * QueryInterface<GameEffects::IUnitInterface>();
    // XP2 declaration 0x241f4a0
    GameEffects::IProposedCombatInterface * QueryInterface<GameEffects::IProposedCombatInterface>();
    // XP2 declaration 0x241f640
    GameEffects::IPlotInterface * QueryInterface<GameEffects::IPlotInterface>();
    // XP2 declaration 0x241f680
    GameEffects::IPlotYieldsInterface * QueryInterface<GameEffects::IPlotYieldsInterface>();
    // XP2 declaration 0x2421a20
    GameEffects::IGameInterface * QueryInterface<GameEffects::IGameInterface>();
    // XP2 declaration 0x2423440
    GameEffects::IBeliefInterface * QueryInterface<GameEffects::IBeliefInterface>();
    // XP2 declaration 0x2423a20
    GameEffects::IDistrictInterface * QueryInterface<GameEffects::IDistrictInterface>();
    // XP2 declaration 0x2424fb0
    GameEffects::ICombatResultsInterface * QueryInterface<GameEffects::ICombatResultsInterface>();
    // XP2 declaration 0x2426330
    GameEffects::IReligionInterface * QueryInterface<GameEffects::IReligionInterface>();
    // XP2 declaration 0x2427380
    GameEffects::IRandomInterface * QueryInterface<GameEffects::IRandomInterface>();
    // XP2 declaration 0x2427880
    GameEffects::IUnitDeathInterface * QueryInterface<GameEffects::IUnitDeathInterface>();
    // XP2 declaration 0x2427cf0
    GameEffects::IAllianceInterface * QueryInterface<GameEffects::IAllianceInterface>();
    // XP2 declaration 0x2427ef0
    GameEffects::IEmergencyInterface * QueryInterface<GameEffects::IEmergencyInterface>();
    // XP2 declaration 0x2429510
    GameEffects::IGovernorInterface * QueryInterface<GameEffects::IGovernorInterface>();
    // XP2 declaration 0x24296b0
    GameEffects::ITradeRouteInterface * QueryInterface<GameEffects::ITradeRouteInterface>();
    // XP2 declaration 0x241ee30
    GameEffects::ICityInterface * TryQueryInterface<GameEffects::ICityInterface>();
    // XP2 declaration 0x241ee70
    GameEffects::IDistrictInterface * TryQueryInterface<GameEffects::IDistrictInterface>();
    // XP2 declaration 0x241eeb0
    GameEffects::IPlayerInterface * TryQueryInterface<GameEffects::IPlayerInterface>();
    // XP2 declaration 0x241eef0
    GameEffects::IUnitInterface * TryQueryInterface<GameEffects::IUnitInterface>();
    // XP2 declaration 0x2424af0
    GameEffects::IProposedCombatInterface * TryQueryInterface<GameEffects::IProposedCombatInterface>();
    // XP2 declaration 0x2424c50
    GameEffects::IReligionInterface * TryQueryInterface<GameEffects::IReligionInterface>();
    // XP2 declaration 0x2426cc0
    GameEffects::IPlotInterface * TryQueryInterface<GameEffects::IPlotInterface>();
    // XP2 declaration 0x2426d20
    GameEffects::IPlotYieldsInterface * TryQueryInterface<GameEffects::IPlotYieldsInterface>();
    // XP2 declaration 0x2427810
    GameEffects::IUnitDeathInterface * TryQueryInterface<GameEffects::IUnitDeathInterface>();
    // XP2 declaration 0x2429290
    GameEffects::ICombatResultsInterface * TryQueryInterface<GameEffects::ICombatResultsInterface>();
    // XP2 declaration 0x242acf0
    GameEffects::IEmergencyInterface * TryQueryInterface<GameEffects::IEmergencyInterface>();
    // XP2 declaration 0x2be2280
    GameEffects::IAllianceInterface * TryQueryInterface<GameEffects::IAllianceInterface>();
    // No separate body
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectInterfaceTypeId &, bool) = 0;  // virtual slot 3
    // No separate body
    virtual GameEffects::ModifierObjectReference GetPrimaryObject() = 0;  // virtual slot 4
    // No separate body
    virtual int GetInstanceId() const = 0;  // virtual slot 5
    // No separate body
    virtual void SetInstanceId(int) = 0;  // virtual slot 6
    // No separate body
    virtual std::__1::string GetName() const = 0;  // virtual slot 7
    // No separate body
    virtual std::__1::string GetTypeName() const = 0;  // virtual slot 8
    // No separate body
    virtual std::__1::string ToString() const = 0;  // virtual slot 9
    // No separate body
    virtual bool IsTemporary() const = 0;  // virtual slot 10
    // No separate body
    virtual void MarkAsOwner(int) = 0;  // virtual slot 11
    // No separate body
    virtual void ClearOwner(int) = 0;  // virtual slot 12
    // No separate body
    virtual const std::__1::vector<int, std::__1::allocator<int> > & GetOwnedModifiers() const = 0;  // virtual slot 13
    // No separate body
    virtual void MarkAsAffected(const GameEffects::ModifierId &, int) = 0;  // virtual slot 14
    // No separate body
    virtual void ClearAffected(int) = 0;  // virtual slot 15
    // No separate body
    virtual void GetModifiersAffecting(const GameEffects::ModifierId &, std::__1::vector<int, std::__1::allocator<int> > &) const = 0;  // virtual slot 16
    // No separate body
    virtual void GetModifiersAffecting(std::__1::vector<int, std::__1::allocator<int> > &) const = 0;  // virtual slot 17
    // No separate body
    virtual GameEffects::RequirementReference GetRequirement(const GameEffects::RequirementId &, int) const = 0;  // virtual slot 18
    // No separate body
    virtual GameEffects::RequirementSetReference GetRequirementSet(const GameEffects::RequirementSetId &, int) const = 0;  // virtual slot 19
    // No separate body
    virtual void CacheRequirement(GameEffects::RequirementReference) = 0;  // virtual slot 20
    // No separate body
    virtual void CacheRequirementSet(GameEffects::RequirementSetReference) = 0;  // virtual slot 21
    // No separate body
    virtual bool Equals(const GameEffects::IModifierObject &) const = 0;  // virtual slot 22
    // No separate body
    virtual bool operator<(const GameEffects::IModifierObject &) const = 0;  // virtual slot 23
    // No separate body
    virtual bool operator==(const GameEffects::IModifierObject &) const = 0;  // virtual slot 24
    // No separate body
    virtual GameEffects::SignalWithObject & GetOnDestroyed() = 0;  // virtual slot 25
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IModifierObjectInterface
namespace GameEffects {
class IModifierObjectInterface {
};
}
#endif // XP2 scaffold
