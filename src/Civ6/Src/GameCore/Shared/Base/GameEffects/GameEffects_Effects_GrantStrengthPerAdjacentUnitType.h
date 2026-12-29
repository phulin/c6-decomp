#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class GrantStrengthPerAdjacentUnitType final : public GameEffects::IModifierEffect {
    GameEffects::Instance * m_pGameEffects;
    GameEffects::ModifierId m_ModifierId;
    GameEffects::ModifierObjectReference m_Owner;
    int m_iAmountPerType;
    int m_iCalculatedAmount;
    GameCore::UnitTypes m_eUnitType;
public:
    // XP2 declaration 0x24ef4c0
    GrantStrengthPerAdjacentUnitType() = default;
    GrantStrengthPerAdjacentUnitType(const GameEffects::Effects::GrantStrengthPerAdjacentUnitType &);
    GrantStrengthPerAdjacentUnitType(GameEffects::Effects::GrantStrengthPerAdjacentUnitType &&);
    GameEffects::Effects::GrantStrengthPerAdjacentUnitType & operator=(const GameEffects::Effects::GrantStrengthPerAdjacentUnitType &);
    GameEffects::Effects::GrantStrengthPerAdjacentUnitType & operator=(GameEffects::Effects::GrantStrengthPerAdjacentUnitType &&);
    // XP2 declaration 0x24348b0
    // XP2 declaration 0x24348e0
    virtual ~GrantStrengthPerAdjacentUnitType() = default;
    // XP2 declaration 0x236d290
    static const char * GetTypeName();
    // XP2 declaration 0x236d2a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236d2b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236d3e0
    virtual void AttachModifier(int modifierId);
    // XP2 declaration 0x236d3f0
    virtual void DetachModifier(int modifierId);
    // XP2 declaration 0x236d400
    virtual void BeforeUpdate(int modifierId);
    // XP2 declaration 0x236d410
    virtual void AfterUpdate(int modifierId);
    // XP2 declaration 0x236d420
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x236d6a0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x24348a0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x236d6b0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x236d6e0
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x236d6f0
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
};

} // namespace GameEffects::Effects
