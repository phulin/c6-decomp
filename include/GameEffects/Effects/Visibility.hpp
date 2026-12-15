#pragma once
#include "GameEffects/Effects/PlayerEffect.hpp"

#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24366b0 0x24366e0
struct AllianceGrantSharedVis {
    GameCore::Map::Player::Visibility::Manager& manager;
    Simulation::Requirements::Object owner{};

    bool Initialize(const Simulation::Requirements::Object& modifier_owner);
    bool Apply(Simulation::Visibility::Id first, Simulation::Visibility::Id second, const GameCore::Game::DiplomaticRelations&);
    bool Remove(Simulation::Visibility::Id first, Simulation::Visibility::Id second, const GameCore::Game::DiplomaticRelations&);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2597910
    static void Construct();
};

// Linux XP2 RVA 0x2435f70 0x2585ab0
struct AdjustPlayerAllAlliancesProvideSharedVis : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_bNoPenalties;
};

} // namespace GameEffects::Effects
