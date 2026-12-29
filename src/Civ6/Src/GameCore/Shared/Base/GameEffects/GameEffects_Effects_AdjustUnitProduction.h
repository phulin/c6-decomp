#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameEffects::Effects {

class AdjustUnitProduction final : public GameEffects::IModifierEffect {
    ::Types::Vector<GameCore::UnitTypes, ::Types::LinearAlloc::Default<1, 0> > m_Units;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_ProductionModifiers;
public:
    // XP2 declaration 0x24c59c0
    AdjustUnitProduction() = default;
    AdjustUnitProduction(const GameEffects::Effects::AdjustUnitProduction &);
    AdjustUnitProduction(GameEffects::Effects::AdjustUnitProduction &&);
    GameEffects::Effects::AdjustUnitProduction & operator=(const GameEffects::Effects::AdjustUnitProduction &);
    GameEffects::Effects::AdjustUnitProduction & operator=(GameEffects::Effects::AdjustUnitProduction &&);
    // XP2 declaration 0x2433520
    // XP2 declaration 0x2433550
    virtual ~AdjustUnitProduction() = default;
    // XP2 declaration 0x235a210
    static const char * GetTypeName();
    // XP2 declaration 0x235a220
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235a230
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235a390
    virtual void AttachModifier(int modifierId);
    // XP2 declaration 0x235a3a0
    virtual void DetachModifier(int modifierId);
    // XP2 declaration 0x24334f0
    virtual void BeforeUpdate(int modifierId);
    // XP2 declaration 0x2433500
    virtual void AfterUpdate(int modifierId);
    // XP2 declaration 0x235a3b0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x235a5d0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x235a420
    bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x235a640
    bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x235a500
    bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x235a730
    bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2433510
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x235a810
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x235a820
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x235a830
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
};

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x24334f0
inline void GameEffects::Effects::AdjustUnitProduction::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2433500
inline void GameEffects::Effects::AdjustUnitProduction::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2433510
inline bool GameEffects::Effects::AdjustUnitProduction::SupportsRemove() const {
    return true;
}
