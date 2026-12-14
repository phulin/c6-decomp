#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AddBelief : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    bool SupportsRemove() const override;
    ~AddBelief() override;
    explicit AddBelief(c6::modifiers::WorldBindings&);
private:
    int m_iAmount;  // 0x8
};

} // namespace GameEffects::Effects
