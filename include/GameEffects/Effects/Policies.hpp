#pragma once

#include "GameCore/Player/Culture/Policies.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431dc0
struct AdjustGovernmentSlotType {
    Simulation::Policies::SlotType type = Simulation::Policies::none;
    bool Initialize(const Simulation::Policies::SlotArguments&);
    bool Apply(const Simulation::Policies::SlotTarget&) const;
    bool Remove(const Simulation::Policies::SlotTarget&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248dae0
    static void Construct();
};

// Linux XP2 RVA 0x2436e30
struct ReplaceGovernmentSlotType {
    Simulation::Policies::SlotReplacement change{Simulation::Policies::none, Simulation::Policies::none, false};
    bool Initialize(const Simulation::Policies::SlotArguments&);
    bool Apply(const Simulation::Policies::SlotTarget&) const;
    bool Remove(const Simulation::Policies::SlotTarget&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25a2a30
    static void Construct();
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
