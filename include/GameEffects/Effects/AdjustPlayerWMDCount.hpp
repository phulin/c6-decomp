#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24326a0
class AdjustPlayerWMDCount : public PlayerEffect {
public:
    AdjustPlayerWMDCount();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::WMDTypes m_eType;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace GameEffects::Effects
