#pragma once

#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustGameProperty : public GameEffects::Effects::GameEffect {
public:
    AdjustGameProperty();
    ~AdjustGameProperty() override;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GameEffect::Apply;
    using GameEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GameReference) override;
    bool Remove(GameReference) override;

private:
    std::uint32_t m_Key{};
    std::int32_t m_Amount{};
};

} // namespace GameEffects::Effects
