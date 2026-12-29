#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AdjustTechnologyBoost final : public GameEffects::IModifierEffect {
    GameEffects::ModifierObjectReference m_Owner;
    int m_Amount;
public:
    // XP2 declaration 0x24acf60
    AdjustTechnologyBoost() = default;
    AdjustTechnologyBoost(const GameEffects::Effects::AdjustTechnologyBoost &);
    AdjustTechnologyBoost(GameEffects::Effects::AdjustTechnologyBoost &&);
    GameEffects::Effects::AdjustTechnologyBoost & operator=(const GameEffects::Effects::AdjustTechnologyBoost &);
    GameEffects::Effects::AdjustTechnologyBoost & operator=(GameEffects::Effects::AdjustTechnologyBoost &&);
    // XP2 declaration 0x2432a30
    // XP2 declaration 0x2432a50
    virtual ~AdjustTechnologyBoost() = default;
    // XP2 declaration 0x23545e0
    static const char * GetTypeName();
    // XP2 declaration 0x23545f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2354600
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23546e0
    virtual void AttachModifier(int modifierId);
    // XP2 declaration 0x23546f0
    virtual void DetachModifier(int modifierId);
    // XP2 declaration 0x2354700
    virtual void BeforeUpdate(int modifierId);
    // XP2 declaration 0x2354710
    virtual void AfterUpdate(int modifierId);
    // XP2 declaration 0x2354720
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2354760
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2432a20
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23547a0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x23547b0
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x23547c0
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
};

} // namespace GameEffects::Effects
