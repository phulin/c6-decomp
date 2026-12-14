#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustPlayerNoOccupationPenalties : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    ~AdjustPlayerNoOccupationPenalties() override;
    explicit AdjustPlayerNoOccupationPenalties(c6::modifiers::WorldBindings&);
private:
    bool m_bNoPenalties;  // 0x8
};

} // namespace GameEffects::Effects
