#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Combat.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2436610 0x2436640
class AdjustUnitStrengthFromCulturalIdentity : public Simulation::Combat::ProposalEffect {
public:
    explicit AdjustUnitStrengthFromCulturalIdentity(const Simulation::Combat::ProposalBindings& bindings,
                                                    const Object& owner = {})
        : ProposalEffect(bindings), m_Owner(owner) {}
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    // XP2 declaration 0x23a9ca0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x25968e0
    static void Construct();
private:
    bool Adjust(const Object&, bool removing) const;
    std::string m_ModifierId;
    Object m_Owner;
    Id m_iMaxAmount = 0, m_iThresholdPercent = 100, m_iCalculatedAmount = 0;
};

} // namespace GameEffects::Effects
