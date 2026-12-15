#pragma once

#include "GameCore/Player/Culture/Policies.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431dc0
struct AdjustGovernmentSlotType : PlayerEffect {
    AdjustGovernmentSlotType();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::GovernmentSlotTypes m_GovernmentSlotType;
};

// Linux XP2 RVA 0x2436e30
struct ReplaceGovernmentSlotType : PlayerEffect {
    ReplaceGovernmentSlotType();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::GovernmentSlotTypes m_eReplacedGovernmentSlotType;
    GameCore::GovernmentSlotTypes m_eAddedGovernmentSlotType;
    bool m_bReplacesAll;
};

// Linux XP2 RVA 0x2437990 0x24379c0
struct AdjustGovernmentSlots : PlayerEffect {
    AdjustGovernmentSlots();
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::GovernmentTypes m_GovernmentType;
    Types::Vector<GameCore::GovernmentSlotTypes, Types::LinearAlloc::Default<1, 0>> m_GovernmentSlotTypes;
    Types::Vector<int, Types::LinearAlloc::Default<1, 0>> m_Amounts;
};

} // namespace GameEffects::Effects
