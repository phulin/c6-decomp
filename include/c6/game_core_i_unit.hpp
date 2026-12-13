#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IUnit1
namespace GameCore::Interfaces {
class IUnit1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c93cc0
    IUnit1();
    // XP2 declaration 0x2c93d00
    static Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c93da0
    // XP2 declaration 0x2c93db0
    virtual ~IUnit1();  // virtual slot 0
    // No separate body
    virtual uint GetID() const = 0;  // virtual slot 4
    // No separate body
    virtual GameCore::Player::UnitID GetComponentID() const = 0;  // virtual slot 5
    // No separate body
    virtual GameCore::UnitTypes GetType() const = 0;  // virtual slot 6
    // No separate body
    virtual GameCore::PlayerTypes GetOwner() const = 0;  // virtual slot 7
    // No separate body
    virtual GameCore::PlotCoord GetLocation() const = 0;  // virtual slot 8
    // No separate body
    virtual GameCore::GenderTypes GetGender() const = 0;  // virtual slot 9
    // No separate body
    virtual GameCore::CultureTypes GetCulture() const = 0;  // virtual slot 10
    // No separate body
    virtual GameCore::GreatPersonIndividualTypes GetGreatPersonIndividualType() const = 0;  // virtual slot 11
    // No separate body
    virtual int GetDamage() const = 0;  // virtual slot 12
    // No separate body
    virtual int GetCombat() const = 0;  // virtual slot 13
    // No separate body
    virtual bool IsCombat() const = 0;  // virtual slot 14
    // No separate body
    virtual bool IsDead() const = 0;  // virtual slot 15
    // No separate body
    virtual bool IsDelayedDeath() const = 0;  // virtual slot 16
    // No separate body
    virtual bool IsReadyToSelect() const = 0;  // virtual slot 17
    // No separate body
    virtual bool IsEmbarked() const = 0;  // virtual slot 18
    // No separate body
    virtual GameCore::Interfaces::IUnitExperience1 * GetExperience() = 0;  // virtual slot 19
    // No separate body
    virtual int GetFormationUnitCount() const = 0;  // virtual slot 20
    // No separate body
    virtual int GetFuelStrengthReductionModifier() const = 0;  // virtual slot 21
    // No separate body
    virtual GameCore::Unit::Operations::Types::TypeHash GetOperationType() const = 0;  // virtual slot 22
    // No separate body
    virtual void GetOperationParams(Data::TypedVariantMap &) const = 0;  // virtual slot 23
    // No separate body
    virtual void FillCache(GameCore::Unit::Reflection::Constants1 *) const = 0;  // virtual slot 24
    // No separate body
    virtual void FillCache(GameCore::Unit::Reflection::Variants1 *, bool) const = 0;  // virtual slot 25
    // No separate body
    virtual void Push(lua_State *) const = 0;  // virtual slot 26
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Interfaces::IUnit2
namespace GameCore::Interfaces {
class IUnit2 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c93ce0
    IUnit2();
    // XP2 declaration 0x2c93d30
    static Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c93dc0
    // XP2 declaration 0x2c93dd0
    virtual ~IUnit2();  // virtual slot 0
    // No separate body
    virtual void GetAbilities(Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1, 0> > &) const = 0;  // virtual slot 4
    // No separate body
    virtual void GetPromotions(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1, 0> > &) const = 0;  // virtual slot 5
};
}
#endif // XP2 scaffold
