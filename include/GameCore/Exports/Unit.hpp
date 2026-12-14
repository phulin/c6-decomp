#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Interfaces/IUnit1.hpp"
#include "GameCore/Interfaces/IUnit2.hpp"
#include <vector>

namespace GameCore::Exports {

class Unit : public GameCore::Interfaces::IUnit1, public GameCore::Interfaces::IUnit2 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    Unit(GameCore::Unit::Instance * pkUnit);
    Unit(const GameCore::Cache::Unit::Instance * pkUnit);
    ~Unit() override;
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c93840
    unsigned int GetID() const override;
    // XP2 declaration 0x2c93860
    GameCore::Player::UnitID GetComponentID() const override;
    // XP2 declaration 0x2c93890
    GameCore::UnitTypes GetType() const override;
    // XP2 declaration 0x2c938b0
    GameCore::PlayerTypes GetOwner() const override;
    // XP2 declaration 0x2c938d0
    GameCore::PlotCoord GetLocation() const override;
    // XP2 declaration 0x2c93900
    GameCore::GenderTypes GetGender() const override;
    // XP2 declaration 0x2c93910
    GameCore::CultureTypes GetCulture() const override;
    // XP2 declaration 0x2c93920
    GameCore::GreatPersonIndividualTypes GetGreatPersonIndividualType() const override;
    // XP2 declaration 0x2c93950
    int GetDamage() const override;
    // XP2 declaration 0x2c93970
    int GetCombat() const override;
    // XP2 declaration 0x2c93990
    bool IsCombat() const override;
    // XP2 declaration 0x2c939b0
    bool IsDead() const override;
    // XP2 declaration 0x2c939d0
    bool IsDelayedDeath() const override;
    // XP2 declaration 0x2c939f0
    bool IsReadyToSelect() const override;
    // XP2 declaration 0x2c93a10
    bool IsEmbarked() const override;
    // XP2 declaration 0x2c93a30
    GameCore::Interfaces::IUnitExperience1 * GetExperience() override;
    // XP2 declaration 0x2c93b20
    int GetFormationUnitCount() const override;
    // XP2 declaration 0x2c93b40
    // DWARF: virtual void GetAbilities(Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1, 0> > & aAbilities) const;
    void GetAbilities(std::vector<GameCore::UnitAbilityTypes> & aAbilities) const override;
    // XP2 declaration 0x2c93a90
    // DWARF: virtual void GetPromotions(Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1, 0> > & aPromotions) const;
    void GetPromotions(std::vector<GameCore::UnitPromotionTypes> & aPromotions) const override;
    // XP2 declaration 0x2c93bc0
    int GetFuelStrengthReductionModifier() const override;
    // XP2 declaration 0x2c93be0
    GameCore::Unit::Operations::Types::TypeHash GetOperationType() const override;
    // XP2 declaration 0x2c93c40
    // DWARF: virtual void GetOperationParams(Data::TypedVariantMap & kParams) const;
    void GetOperationParams(::Data::TypedVariantMap & kParams) const override;
    // XP2 declaration 0x2c93c90
    void FillCache(GameCore::Unit::Reflection::Constants1 * pkData) const override;
    // XP2 declaration 0x2c93ca0
    void FillCache(GameCore::Unit::Reflection::Variants1 * pkData, bool bOnlyChanged) const override;
    // XP2 declaration 0x2c93cb0
    // DWARF: virtual void Push(lua_State * L) const;
    void Push(lua_State * L) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Unit::Instance * m_pkUnit;  // 0x10
    const GameCore::Cache::Unit::Instance * m_pkCacheUnit;  // 0x18
    unsigned int m_uiRefCount;  // 0x20
};

} // namespace GameCore::Exports
