#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"

#include "GameCore/Diplomacy/Manager.hpp"

#include <set>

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

namespace GameCore::Diplomacy::Statement {

struct DeclareWar : Instance {
    explicit DeclareWar(Types::Type);
    ~DeclareWar() override;
    static void Register(Simulation::Diplomacy::StatementRegistry&);
    [[nodiscard]] static bool Registered(Simulation::Diplomacy::Id type);
    [[nodiscard]] static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    [[nodiscard]] static Instance Create(Simulation::Diplomacy::Id type, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    [[nodiscard]] static Simulation::Diplomacy::Id GetActionType();
    [[nodiscard]] static bool ActionRequiresResponse();
    [[nodiscard]] static bool IsValid();
    static void Process(const Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::WarContext&);

public:
    // XP2 declaration 0x2919040
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
};

// Sessions store statement values. The native subclasses add no state beyond
// the two action slots used here, so dispatch keeps the stored value as owner.
struct ProposeAction : Instance {
    explicit ProposeAction(Simulation::Diplomacy::Id);
    ProposeAction(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    [[nodiscard]] static Simulation::Diplomacy::Id GetActionType(const Instance&);
    [[nodiscard]] static bool ActionRequiresResponse(const Instance&);
    [[nodiscard]] static bool IsValid(const Instance&, const GameCore::Diplomacy::Manager&);
    static void ToVariants(const Instance&, Simulation::Diplomacy::Fields&, const GameCore::Diplomacy::Session::Instance* = nullptr);
    static void FromVariants(Instance&, const Simulation::Diplomacy::Fields&, std::span<const Simulation::Diplomacy::Id> wars = {});
    static void Process(Instance&, const GameCore::Diplomacy::Session::Instance*, GameCore::Diplomacy::Manager&, const Simulation::Diplomacy::WarContext&);

public:
    // XP2 declaration 0x291b980
    // XP2 declaration 0x291b9c0
    void Destruct();
};

struct MakePeace : ProposeAction {
    ~MakePeace() override;
    void ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id> wars) override {
        FromVariants(*this, fields, wars);
    }
    static constexpr Simulation::Diplomacy::Id statement_type = 0x19a71b70;
    using Registration = std::pair<Simulation::Diplomacy::Id, Simulation::Diplomacy::StatementFactory>;
    explicit MakePeace(Simulation::Diplomacy::Id);
    MakePeace(Simulation::Diplomacy::Id, Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    [[nodiscard]] static std::unique_ptr<Instance> Create(Simulation::Diplomacy::Id);
    [[nodiscard]] static Instance Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to);
    [[nodiscard]] static Registration Register();
    static void FromVariants(Instance&, const Simulation::Diplomacy::Fields&, std::span<const Simulation::Diplomacy::Id> wars = {});

public:
    // XP2 declaration 0x291b510
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
};

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Action {

struct SetWarState : Instance {
    GameCore::WarTypes m_eWarType = static_cast<GameCore::WarTypes>(-1);
    bool m_bIsJointWar = false;

    explicit SetWarState(Types::Type);
    ~SetWarState() override;
    Simulation::Diplomacy::ActionValue Snapshot() const override;
    static constexpr Simulation::Diplomacy::Id type = 0x44001a67;
    [[nodiscard]] static std::unique_ptr<Instance> Create(Types::Type);
    [[nodiscard]] static Simulation::Diplomacy::ActionValue Create(Simulation::Diplomacy::Int from, Simulation::Diplomacy::Int to, Simulation::Diplomacy::Id war, bool joint);
    [[nodiscard]] static bool IsValid();
    [[nodiscard]] static bool ShowUI(const Simulation::Diplomacy::ActionValue&);
    [[nodiscard]] static bool TestProcess(const Simulation::Diplomacy::ActionValue&, std::vector<Simulation::Diplomacy::Id>* report_keys);
    static void Process(const Simulation::Diplomacy::ActionValue&, GameCore::Diplomacy::Manager&, Simulation::Diplomacy::WarContext&);
};

} // namespace GameCore::Diplomacy::Action
