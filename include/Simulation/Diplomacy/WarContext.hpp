#pragma once

#include "Simulation/Diplomacy/Types.hpp"

#include <array>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <utility>
#include <vector>

namespace Simulation::CityRangeAttack { struct Manager; }
namespace GameCore::Diplomacy { struct Manager; }
namespace GameCore::Map { struct IInstance; }
namespace Simulation::Deals { struct Context; struct Treaties; }
namespace Simulation::Contact { struct Manager; }
namespace Simulation::Diplomacy { struct WarContext; struct Fields; struct ActionValue; }

namespace Simulation::Influence { struct EnvoyOrders; }
namespace GameCore::Player { struct Governors; }
namespace GameCore::Game { struct Eras; }

namespace Simulation::Diplomacy {

namespace War {
inline constexpr Id surprise = 0x4396d725, formal = 0x73b8c966, holy = 0x09e5f2ae;
inline constexpr Id reconquest = 0x75729ccc, liberation = 0xfff75c0e, protectorate = 0x114b1c94;
inline constexpr Id colonial = 0x21d37fe8, territorial = 0x4599ae3f, golden = 0xd75800ed;
inline constexpr Id emergency = 0x01f4de45, retribution = 0x38eb3cec, ideological = 0xab59e8ec;
inline constexpr Id joint = 0x1d3fe969, suzerain = 0x5064ce64, pact = 0xfb189687;
inline constexpr Id peace = UINT32_MAX;
} // namespace War

struct WarFailure {
    enum class Reason { earliest, friendly, denounce, delay, pact, cause, peace };
    Reason reason;
    Id action;
    Int turns = 0, remaining = 0;
};

struct WarRule {
    Int index = -1, denouncement_turns = -1, lead = 0, duration = 0, warmonger_percent = 0;
    // Base action and optional expansion columns, references resolved to collection indices.
    Int cost = 0;
    Int initiator_civic = -1, target_civic = -1, obsolete_civic = -1;
    Int initiator_tech = -1, target_tech = -1;
    bool no_delegation = false, no_embassy = false, no_open_borders = false;
    bool no_denunciation = false, no_friendship = false, no_research = false, no_pact = false;
    bool requires_alliance = false, alliance_ending = false, same_team = false;
    bool converted_city = false, occupied_city = false, occupied_friendly_city = false;
    bool war_on_allied_city_state = false, adjacent_empires = false;
    Int alliance_type = -1, golden_commemoration = -1;
    std::optional<Int> favor_cost{};
    std::optional<Id> required_promise{};
    Int capture_percent = 0, raze_percent = 0;
};

struct WarPlayer {
    // Resolved civilization collection index and era chronology index.
    Int civilization = -1, chronology = 0;
    bool free_cities = false;
    Id government = UINT32_MAX;
    std::vector<Int> banned{};
    std::vector<std::pair<Int, Int>> banned_for{}; // Action and civilization collection indices.
    void ChangeBannedDiploActions(Int action, Int delta);
    void AddBannedDiploActionsSpecificCivilizations(Int action, Int civilization);
    void RemoveBannedDiploActionsSpecificCivilizations(Int action, Int civilization);
    std::array<bool, 64> converted_by{};
    GameCore::Player::Governors* governors = nullptr; // Sites in city roster order per owner.
    std::optional<Int> capital_plot{};

    [[nodiscard]] bool HasCityConvertedBy(Int other) const;
    [[nodiscard]] bool GetBannedDiploActions(Id action, const WarContext&) const;
    [[nodiscard]] bool GetBannedDiploActionsSpecificCivilizations(Id action, Int civilization,
                                                                  const WarContext&) const;
    [[nodiscard]] Int GetEraLeadOver(const WarPlayer&) const;
};

struct WarContext {
    // game.treaties holds the shared relations, speed, and living players.
    Deals::Context& game;
    std::array<WarPlayer, 64> players{};
    std::map<Id, WarRule> rules{}; // Diplomatic action hash to loaded definition.
    Int earliest_major_turn = 0, denounce_delay = 5, peace_minimum = 10;
    Int minor_action_index = -1;
    Int adjacent_range = 10, adjacent_cities = 2;
    const GameCore::Map::IInstance* map = nullptr;
    std::vector<Int> alive_minors{};
    std::set<Id> tier_three{};
    std::optional<Int> golden_commemoration{}; // Resolved XP1 reference.
    const GameCore::Game::Eras* eras = nullptr;
    Contact::Manager* contacts = nullptr;
    Influence::EnvoyOrders* envoys = nullptr;

    std::function<void(Int owner, Int other, bool value)> delegation{}, embassy{};
    std::function<void(Int target, Int sender)> block_influence{};
    std::function<void(Int actor, Int other, Id war, bool joint)> declared{};
    std::function<void(Id type, Int recipient, Int actor, Int other)> notify{};
    std::function<void(Id event, const Fields&)> report_statement{};
    std::function<Int(const Simulation::Diplomacy::ActionValue&, Int sender)> peace_response{};
    std::function<void(const Simulation::Diplomacy::ActionValue&, Int other, Int result)> peace_result{};

    std::function<void(Id notice, Int recipient, Int other, Id promise)> promise_notice{};
    std::function<void(Int owner, Int other, Id promise)> promise_broken{}, promise_kept{};
    std::function<void(Int owner, Int other, Id promise, bool first)> log_broken{};
    std::function<void(Int owner, Int other, Id promise)> log_kept{};
    std::function<void(Id notice, Int recipient, Int other, Id war)> casus_notice{};

    Int reduction_denounced = 0, reduction_at_war = 0;
    // IsDiplomaticActionValid, with a hash or collection index and native flags.
    std::function<bool(Int player, Int action, Int target, bool, bool, bool, Fields*, bool)> action_valid{};
    void BindCombat(CityRangeAttack::Manager&) const;
    Deals::Treaties& treaties() const;
    void Bind(GameCore::Diplomacy::Manager&);
    [[nodiscard]] bool IsOccupyingOriginalFriendCity(Int occupier, Int actor) const;
    [[nodiscard]] bool AreAdjacentEmpires(Int actor, Int other) const;
    [[nodiscard]] bool HasGoldenAgeWithCommemorationType(Int player, Int choice) const;
};

[[nodiscard]] bool WarTypeNeedsDenouncement(Id);
[[nodiscard]] Id DeclarationForAction(Id action);

}
