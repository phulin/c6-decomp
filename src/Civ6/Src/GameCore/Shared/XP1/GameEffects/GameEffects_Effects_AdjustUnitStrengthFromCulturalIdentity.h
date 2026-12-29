#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AdjustUnitStrengthFromCulturalIdentity final : public GameEffects::Effects::BaseEffect {
    GameEffects::Instance * m_pGameEffects;
    GameEffects::ModifierId m_ModifierId;
    GameEffects::ModifierObjectReference m_Owner;
    int m_iMaxAmount;
    int m_iThresholdPercent;
    int m_iCalculatedAmount;
public:
    // XP2 declaration 0x25968e0
    AdjustUnitStrengthFromCulturalIdentity() = default;
    AdjustUnitStrengthFromCulturalIdentity(const GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity &);
    AdjustUnitStrengthFromCulturalIdentity(GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity &&);
    GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity & operator=(const GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity &);
    GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity & operator=(GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity &&);
    // XP2 declaration 0x2436610
    // XP2 declaration 0x2436640
    virtual ~AdjustUnitStrengthFromCulturalIdentity() = default;
    // XP2 declaration 0x23a98f0
    static const char * GetTypeName();
    // XP2 declaration 0x23a9900
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a9910
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a9a60
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23a9b80
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23a9ca0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
};

} // namespace GameEffects::Effects
