#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class ActivateVolcanoes : public GameEffects::Effects::GameEffect {
public:
    ActivateVolcanoes();
    ~ActivateVolcanoes() override;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GameEffect::Apply;
    using GameEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GameReference) override;
    bool Remove(GameReference) override;

private:
    int m_Percentage;  // 0x8
};

} // namespace GameEffects::Effects
