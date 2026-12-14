#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Diplomacy/Statement/Instance.hpp"

namespace GameCore::Player { struct Culture; }
namespace GameCore::Game { struct Culture; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2435750
struct AddDiploActionOverride {
    Simulation::Diplomacy::Int action = 0, civic = -1, tech = -1;
    bool Initialize(Simulation::Diplomacy::Int action_index = 0, Simulation::Diplomacy::Int civic_index = -1, Simulation::Diplomacy::Int tech_index = -1);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2571c00
    static void Construct();
};

// Linux XP2 RVA 0x24374b0
struct AdjustBannedDiplomaticActions {
    Simulation::Diplomacy::Int action = -1;
    bool banned = false;
    bool Initialize(Simulation::Diplomacy::Int action_index = -1, bool value = false);
    bool Apply(Simulation::Diplomacy::WarPlayer&) const;
    bool Remove(Simulation::Diplomacy::WarPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e69b0
    static void Construct();
};

// Linux XP2 RVA 0x24374d0
struct AdjustBannedDiplomaticActionsSpecificCivilization {
    Simulation::Diplomacy::Int action = -1, civilization = -1;
    bool Initialize(Simulation::Diplomacy::Int action_index = -1, Simulation::Diplomacy::Int civilization_index = -1);
    bool Apply(Simulation::Diplomacy::WarPlayer&) const;
    bool Remove(Simulation::Diplomacy::WarPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e6f10
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Diplomacy {

struct StateAction {
    Int index;
    bool team_only = false;
};

struct DiplomaticActions {
    GameCore::Diplomacy::Manager& sessions;
    ProposalEffects& proposals;
    bool paused = false;
    Int purchase_divisor = 5;
    const GameCore::Game::Culture* civics = nullptr;
    std::array<const GameCore::Player::Culture*, 64> culture{};
    // The host supplies the current diplomatic state for each directed pair.
    std::function<Int(Int actor, Int target)> state{};
    std::map<Int, std::vector<StateAction>> valid_actions{};

    void Bind();
    [[nodiscard]] Int GetIndex(Id action) const;
    [[nodiscard]] Int GetDiplomaticActionCost(Id hash) const;
};

} // namespace Simulation::Diplomacy
