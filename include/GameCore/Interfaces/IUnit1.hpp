#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/api.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IUnit1 : public GameCore::Interfaces::ICvUnknown {
public:
    IUnit1();
    static ::Types::GUID GetInterfaceId();
    virtual ~IUnit1();

    virtual unsigned int GetID() const = 0;
    virtual GameCore::Player::UnitID GetComponentID() const = 0;
    virtual GameCore::UnitTypes GetType() const = 0;
    virtual GameCore::PlayerTypes GetOwner() const = 0;
    virtual GameCore::PlotCoord GetLocation() const = 0;
    virtual GameCore::GenderTypes GetGender() const = 0;
    virtual GameCore::CultureTypes GetCulture() const = 0;
    virtual GameCore::GreatPersonIndividualTypes GetGreatPersonIndividualType() const = 0;
    virtual int GetDamage() const = 0;
    virtual int GetCombat() const = 0;
    virtual bool IsCombat() const = 0;
    virtual bool IsDead() const = 0;
    virtual bool IsDelayedDeath() const = 0;
    virtual bool IsReadyToSelect() const = 0;
    virtual bool IsEmbarked() const = 0;
    virtual GameCore::Interfaces::IUnitExperience1 * GetExperience() = 0;
    virtual int GetFormationUnitCount() const = 0;
    virtual int GetFuelStrengthReductionModifier() const = 0;
    virtual GameCore::Unit::Operations::Types::TypeHash GetOperationType() const = 0;
    virtual void GetOperationParams(::Data::TypedVariantMap & kParams) const = 0;
    virtual void FillCache(GameCore::Unit::Reflection::Constants1 * pkData) const = 0;
    virtual void FillCache(GameCore::Unit::Reflection::Variants1 * pkData, bool bOnlyChanged) const = 0;
    virtual void Push(lua_State * L) const = 0;
};

} // namespace GameCore::Interfaces
