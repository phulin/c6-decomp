#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustPlayerEraScore : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustPlayerEraScore(c6::modifiers::WorldBindings&);
    ~AdjustPlayerEraScore() override;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    int m_iAmount;  // 0x8
    int m_iMinScore;  // 0xc
};

} // namespace GameEffects::Effects
