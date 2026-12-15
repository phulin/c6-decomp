#pragma once

#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <optional>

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

// Linux XP2 RVA 0x2435f70
struct AdjustPlayerAllAlliancesProvideSharedVis {
    bool share = false;

    bool Initialize(std::optional<bool> share_vis);
    bool Apply(GameCore::Player::Diplomacy& player);
    bool Remove(GameCore::Player::Diplomacy& player);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2585ab0
    static void Construct();
};

} // namespace GameEffects::Effects
