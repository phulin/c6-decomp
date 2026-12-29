#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AdjustPlayerStrengthModifier final : public GameEffects::IModifierEffect {
    GameEffects::Instance * m_pGameEffects;
    GameEffects::ModifierId m_ModifierId;
    GameEffects::ModifierObjectReference m_Owner;
    int m_Amount;
    int m_StackPercent;
    int m_Max;
    uint32_t m_Key;
    GameCore::FixedPoint m_Scalar;
    int m_AdvanceStartMultiplier;
    bool m_bInversePlayerScaling;
    int m_AmountApplied;
public:
    // XP2 declaration 0x249cfe0
    AdjustPlayerStrengthModifier() = default;
    AdjustPlayerStrengthModifier(const GameEffects::Effects::AdjustPlayerStrengthModifier &);
    AdjustPlayerStrengthModifier(GameEffects::Effects::AdjustPlayerStrengthModifier &&);
    GameEffects::Effects::AdjustPlayerStrengthModifier & operator=(const GameEffects::Effects::AdjustPlayerStrengthModifier &);
    GameEffects::Effects::AdjustPlayerStrengthModifier & operator=(GameEffects::Effects::AdjustPlayerStrengthModifier &&);
    // XP2 declaration 0x24323a0
    // XP2 declaration 0x24323d0
    virtual ~AdjustPlayerStrengthModifier() = default;
    // XP2 declaration 0x2350280
    static const char * GetTypeName();
    // XP2 declaration 0x2350290
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23502a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23505b0
    virtual void AttachModifier(int modifierId);
    // XP2 declaration 0x23505c0
    virtual void DetachModifier(int modifierId);
    // XP2 declaration 0x23505d0
    virtual void BeforeUpdate(int modifierId);
    // XP2 declaration 0x23505e0
    virtual void AfterUpdate(int modifierId);
    // XP2 declaration 0x23505f0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23508d0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2432390
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2350940
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2350970
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x2350980
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
};

} // namespace GameEffects::Effects
