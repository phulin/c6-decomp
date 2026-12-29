#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Interfaces { class IUnitExperience1; }
namespace GameCore::Player { class UnitID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit::Reflection { struct Constants1; }
namespace GameCore::Unit::Reflection { struct Variants1; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"

#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Interfaces {

class IUnit2 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c93d30
    static ::Types::GUID GetInterfaceId();
    // XP2 declaration 0x2c93dc0
    // XP2 declaration 0x2c93dd0
    virtual ~IUnit2() = default;
    virtual void GetAbilities(::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0> > &) const = 0;
    virtual void GetPromotions(::Types::Vector<GameCore::UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0> > &) const = 0;
};

inline ::Types::GUID IUnit1::GetInterfaceId() {
    static const ::Types::GUID id = {0x2ae7465d, 0x80c6, 0x48f9,
            {0x97, 0xc9, 0xc5, 0x43, 0x85, 0x90, 0x32, 0x93}};
    return id;
}
}

namespace GameCore::Interfaces {
inline ::Types::GUID IUnit2::GetInterfaceId() {
    static const ::Types::GUID id = {0xa6101af7, 0x7d08, 0x406b,
            {0xbf, 0x30, 0x81, 0xc9, 0xbc, 0x73, 0x3b, 0x38}};
    return id;
}
}
