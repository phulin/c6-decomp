#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::Unit
namespace GameCore::Exports {
class Unit : public GameCore::Interfaces::IUnit1, public GameCore::Interfaces::IUnit2 {
public:
    // XP2 declaration 0x2c93690
    Unit(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2c936e0
    Unit(const GameCore::Cache::Unit::Instance * pkUnit);
    // XP2 declaration 0x2c93730
    // XP2 declaration 0x2c93760
    virtual ~Unit();  // virtual slot 0
    // XP2 declaration 0x2c93790
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c93840
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2c93860
    virtual GameCore::Player::UnitID GetComponentID() const;  // virtual slot 5
    // XP2 declaration 0x2c93890
    virtual GameCore::UnitTypes GetType() const;  // virtual slot 6
    // XP2 declaration 0x2c938b0
    virtual GameCore::PlayerTypes GetOwner() const;  // virtual slot 7
    // XP2 declaration 0x2c938d0
    virtual GameCore::PlotCoord GetLocation() const;  // virtual slot 8
    // XP2 declaration 0x2c93900
    virtual GameCore::GenderTypes GetGender() const;  // virtual slot 9
    // XP2 declaration 0x2c93910
    virtual GameCore::CultureTypes GetCulture() const;  // virtual slot 10
    // XP2 declaration 0x2c93920
    virtual GameCore::GreatPersonIndividualTypes GetGreatPersonIndividualType() const;  // virtual slot 11
    // XP2 declaration 0x2c93950
    virtual int GetDamage() const;  // virtual slot 12
    // XP2 declaration 0x2c93970
    virtual int GetCombat() const;  // virtual slot 13
    // XP2 declaration 0x2c93990
    virtual bool IsCombat() const;  // virtual slot 14
    // XP2 declaration 0x2c939b0
    virtual bool IsDead() const;  // virtual slot 15
    // XP2 declaration 0x2c939d0
    virtual bool IsDelayedDeath() const;  // virtual slot 16
    // XP2 declaration 0x2c939f0
    virtual bool IsReadyToSelect() const;  // virtual slot 17
    // XP2 declaration 0x2c93a10
    virtual bool IsEmbarked() const;  // virtual slot 18
    // XP2 declaration 0x2c93b20
    virtual int GetFormationUnitCount() const;  // virtual slot 20
    // XP2 declaration 0x2c93bc0
    virtual int GetFuelStrengthReductionModifier() const;  // virtual slot 21
    // XP2 declaration 0x2c93be0
    virtual GameCore::Unit::Operations::Types::TypeHash GetOperationType() const;  // virtual slot 22
    // XP2 declaration 0x2c93c40
    virtual void GetOperationParams(Data::TypedVariantMap & kParams) const;  // virtual slot 23
    // XP2 declaration 0x2c93c90
    virtual void FillCache(GameCore::Unit::Reflection::Constants1 * pkData) const;  // virtual slot 24
    // XP2 declaration 0x2c93ca0
    virtual void FillCache(GameCore::Unit::Reflection::Variants1 * pkData, bool bOnlyChanged) const;  // virtual slot 25
    // XP2 declaration 0x2c93a30
    virtual GameCore::Interfaces::IUnitExperience1 * GetExperience();  // virtual slot 19
    // XP2 declaration 0x2c93cb0
    virtual void Push(lua_State * L) const;  // virtual slot 26
    // XP2 declaration 0x2c93b40
    virtual void GetAbilities(Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1, 0> > & aAbilities) const;  // virtual slot 27
    // XP2 declaration 0x2c93a90
    virtual void GetPromotions(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1, 0> > & aPromotions) const;  // virtual slot 28
protected:
    GameCore::Unit::Instance * m_pkUnit;  // offset 0x10
    const GameCore::Cache::Unit::Instance * m_pkCacheUnit;  // offset 0x18
    // XP2 declaration 0x2c93820
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x20
protected:
    // XP2 declaration 0x2c93d20
    unsigned int IncrementReference();
    // XP2 declaration 0x2c93d50
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c93670
    static void operator delete(void * p);
    // XP2 declaration 0x2c93680
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
