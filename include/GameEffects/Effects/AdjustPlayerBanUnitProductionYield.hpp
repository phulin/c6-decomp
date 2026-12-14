#pragma once

#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustPlayerBanUnitProductionYield : public GameEffects::Effects::PlayerEffect {
public:
    explicit AdjustPlayerBanUnitProductionYield(c6::modifiers::WorldBindings&);
    ~AdjustPlayerBanUnitProductionYield() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    bool SupportsRemove() const override;
private:
    GameCore::YieldTypes m_eProductionYield;
};

} // namespace GameEffects::Effects
