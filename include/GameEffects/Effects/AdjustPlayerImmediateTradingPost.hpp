#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustPlayerImmediateTradingPost : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustPlayerImmediateTradingPost(c6::modifiers::WorldBindings& bindings);
    ~AdjustPlayerImmediateTradingPost() override;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player& object) override;
    bool Remove(const Player& object) override;
private:
    int m_iImmediateTradingPost;  // 0x8
};

} // namespace GameEffects::Effects
