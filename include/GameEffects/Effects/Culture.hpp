#pragma once

#include "GameEffects/Effects/PlayerEffect.hpp"
#include "XP2/Types.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2430e50 0x2468ff0
struct AddCultureBombTrigger : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::BuildingTypes m_eBuilding;
    GameCore::DistrictTypes m_eDistrict;
    GameCore::ImprovementTypes m_eImprovement;
    bool m_bCaptureOwned;
};

// Linux XP2 RVA 0x2438720 0x2616910
struct AllDistrictsCultureBomb : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
};

} // namespace GameEffects::Effects
