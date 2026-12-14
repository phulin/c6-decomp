#pragma once

#include "xp2/types.hpp"
#include "c6/combat/combat_effects.hpp"

namespace GameEffects::Effects {

class AdjustUnitStrengthFromCulturalIdentity : public c6::combat::ProposalEffect {
public:
    using ProposalEffect::ProposalEffect;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    // XP2 declaration 0x23a9ca0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2436610
    // XP2 declaration 0x2436640
    void Destruct();
    // XP2 declaration 0x25968e0
    static void Construct();
private:
    bool Adjust(const Object&, bool removing) const;
    std::string m_ModifierId;
    Id m_iMaxAmount = 0, m_iThresholdPercent = 100, m_iCalculatedAmount = 0;
};

} // namespace GameEffects::Effects
