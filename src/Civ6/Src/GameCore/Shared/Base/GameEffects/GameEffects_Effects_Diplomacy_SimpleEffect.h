#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameEffects::Effects {

class DiplomacySimpleEffect : public GameEffects::Effects::DiplomacyBaseEffect {
protected:
    static const int MESSAGE_SENT_TURN;
private:
    bool m_HasMessage;
    ::String::Basic m_DiplomacyKey;
    int m_MessageThrottleTurns;
    int m_MessageThreshold;
    uint m_modifierHash;
    bool m_HasStatement;
    bool m_HiddenAgenda;
    ::String::Basic m_StatementKey;
    ::String::Basic m_SimpleModifierDescription;
public:
    // XP2 declaration 0x2367cd0
    DiplomacySimpleEffect();
    // XP2 declaration 0x2433e90
    // XP2 declaration 0x2434220
    virtual ~DiplomacySimpleEffect() = default;
    // XP2 declaration 0x2367d70
    static const char * GetTypeName();
    // XP2 declaration 0x2367d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2368040
    virtual void AttachModifier(int modifierId);
    // XP2 declaration 0x2368050
    virtual void DetachModifier(int modifierId);
    // XP2 declaration 0x235f5c0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x235fda0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2368150
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x235f870
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2368030
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2434150
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
    // XP2 declaration 0x2368060
    virtual bool CanSendStatement(GameCore::PlayerTypes otherPlayer, int modifierId);
    // XP2 declaration 0x24237f0
    int GetMessageThrottleTurns() const;
private:
    // XP2 declaration 0x2367d90
    virtual bool DiplomacyBaseEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {
inline int DiplomacySimpleEffect::GetMessageThrottleTurns() const {
    return m_MessageThrottleTurns;
}
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434150
inline const char * DiplomacySimpleEffect::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    return m_SimpleModifierDescription.c_str();
}

} // namespace GameEffects::Effects
