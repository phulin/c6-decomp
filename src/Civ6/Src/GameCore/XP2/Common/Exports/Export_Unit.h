#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Cache::Unit { class Instance; }
namespace GameCore::Interfaces { class IUnitExperience1; }
namespace GameCore::Player { class UnitID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Reflection { struct Constants1; }
namespace GameCore::Unit::Reflection { struct Variants1; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class Unit : public GameCore::Interfaces::IUnit1, public GameCore::Interfaces::IUnit2 {
protected:
    GameCore::Unit::Instance * m_pkUnit;
    const GameCore::Cache::Unit::Instance * m_pkCacheUnit;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c93690
    Unit(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2c936e0
    Unit(const GameCore::Cache::Unit::Instance * pkUnit);
    // XP2 declaration 0x2c93730
    // XP2 declaration 0x2c93760
    virtual ~Unit();
    // XP2 declaration 0x2c93790
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c93840
    virtual uint GetID() const;
    // XP2 declaration 0x2c93860
    virtual GameCore::Player::UnitID GetComponentID() const;
    // XP2 declaration 0x2c93890
    virtual GameCore::UnitTypes GetType() const;
    // XP2 declaration 0x2c938b0
    virtual GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2c938d0
    virtual GameCore::PlotCoord GetLocation() const;
    // XP2 declaration 0x2c93900
    virtual GameCore::GenderTypes GetGender() const;
    // XP2 declaration 0x2c93910
    virtual GameCore::CultureTypes GetCulture() const;
    // XP2 declaration 0x2c93920
    virtual GameCore::GreatPersonIndividualTypes GetGreatPersonIndividualType() const;
    // XP2 declaration 0x2c93950
    virtual int GetDamage() const;
    // XP2 declaration 0x2c93970
    virtual int GetCombat() const;
    // XP2 declaration 0x2c93990
    virtual bool IsCombat() const;
    // XP2 declaration 0x2c939b0
    virtual bool IsDead() const;
    // XP2 declaration 0x2c939d0
    virtual bool IsDelayedDeath() const;
    // XP2 declaration 0x2c939f0
    virtual bool IsReadyToSelect() const;
    // XP2 declaration 0x2c93a10
    virtual bool IsEmbarked() const;
    // XP2 declaration 0x2c93b20
    virtual int GetFormationUnitCount() const;
    // XP2 declaration 0x2c93bc0
    virtual int GetFuelStrengthReductionModifier() const;
    // XP2 declaration 0x2c93be0
    virtual GameCore::Unit::Operations::Types::TypeHash GetOperationType() const;
    // XP2 declaration 0x2c93c40
    virtual void GetOperationParams(::Data::TypedVariantMap & kParams) const;
    // XP2 declaration 0x2c93c90
    virtual void FillCache(GameCore::Unit::Reflection::Constants1 * pkData) const;
    // XP2 declaration 0x2c93ca0
    virtual void FillCache(GameCore::Unit::Reflection::Variants1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x2c93a30
    virtual GameCore::Interfaces::IUnitExperience1 * GetExperience();
    // XP2 declaration 0x2c93cb0
    virtual void Push(lua_State * L) const;
    // XP2 declaration 0x2c93b40
    virtual void GetAbilities(::Types::Vector<GameCore::UnitAbilityTypes, ::Types::LinearAlloc::Default<1, 0> > & aAbilities) const;
    // XP2 declaration 0x2c93a90
    virtual void GetPromotions(::Types::Vector<GameCore::UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0> > & aPromotions) const;
protected:
    // XP2 declaration 0x2c93820
    virtual void Destroy();
    // XP2 declaration 0x2c93d20
    unsigned int IncrementReference();
    // XP2 declaration 0x2c93d50
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c93670
    static void operator delete(void * p);
    // XP2 declaration 0x2c93680
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
