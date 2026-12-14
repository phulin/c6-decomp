#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class ActivateVolcanoes : public GameEffects::Effects::GameEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(Game&) override;
    bool Remove(Game&) override;
    virtual ~ActivateVolcanoes();
    explicit ActivateVolcanoes(c6::modifiers::WorldBindings&);
    using GameEffect::Apply;
    using GameEffect::Remove;
private:
    int m_Percentage;  // 0x8
};

} // namespace GameEffects::Effects
