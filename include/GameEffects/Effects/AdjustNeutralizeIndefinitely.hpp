#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustNeutralizeIndefinitely final : public c6::modifiers::PlayerEffect {
public:
    explicit AdjustNeutralizeIndefinitely(c6::modifiers::WorldBindings& data);
    ~AdjustNeutralizeIndefinitely() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo& info);
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    bool m_bNeutralizedIndefinitely = false;
};

} // namespace GameEffects::Effects
