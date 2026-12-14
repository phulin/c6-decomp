#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustPlayerScienceVP : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    ~AdjustPlayerScienceVP() override;
    explicit AdjustPlayerScienceVP(c6::modifiers::WorldBindings&);
private:
    std::int32_t amount_q8 = 0;
};

} // namespace GameEffects::Effects
