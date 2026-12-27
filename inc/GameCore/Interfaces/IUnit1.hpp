#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Interfaces { class IUnitExperience1; }
namespace GameCore::Player { class UnitID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit::Reflection { struct Constants1; }
namespace GameCore::Unit::Reflection { struct Variants1; }
struct lua_State;

#include "GameCore/CultureTypes.hpp"
#include "GameCore/GenderTypes.hpp"
#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Interfaces {

class IUnit1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c93d00
    static ::Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c93da0
    // XP2 declaration 0x2c93db0
    virtual ~IUnit1() = default;
    virtual uint GetID() const = 0;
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
    virtual void GetOperationParams(::Data::TypedVariantMap &) const = 0;
    virtual void FillCache(GameCore::Unit::Reflection::Constants1 *) const = 0;
    virtual void FillCache(GameCore::Unit::Reflection::Variants1 *, bool) const = 0;
    virtual void Push(lua_State *) const = 0;
};

} // namespace GameCore::Interfaces
