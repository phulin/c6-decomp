#pragma once

#include "c6/diplomacy.hpp"

#include <set>

namespace c6::influence { struct EnvoyOrders; }
namespace c6::governors { struct Governors; }
namespace c6::eras { struct GameEras; }

namespace c6::diplomacy {

namespace war {
inline constexpr Id surprise = 0x4396d725, formal = 0x73b8c966, holy = 0x09e5f2ae;
inline constexpr Id reconquest = 0x75729ccc, liberation = 0xfff75c0e, protectorate = 0x114b1c94;
inline constexpr Id colonial = 0x21d37fe8, territorial = 0x4599ae3f, golden = 0xd75800ed;
inline constexpr Id emergency = 0x01f4de45, retribution = 0x38eb3cec, ideological = 0xab59e8ec;
inline constexpr Id joint = 0x1d3fe969, suzerain = 0x5064ce64, pact = 0xfb189687;
inline constexpr Id peace = UINT32_MAX;
} // namespace war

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
    governors::Governors* governors = nullptr; // Sites in city roster order per owner.
    std::optional<Int> capital_plot{};

    [[nodiscard]] bool HasCityConvertedBy(Int other) const;
    [[nodiscard]] bool GetBannedDiploActions(Id action, const WarContext&) const;
    [[nodiscard]] bool GetBannedDiploActionsSpecificCivilizations(Id action, Int civilization,
                                                                  const WarContext&) const;
    [[nodiscard]] Int GetEraLeadOver(const WarPlayer&) const;
};

struct WarContext {
    // game.treaties holds the shared relations, speed, and living players.
    deals::Context& game;
    std::array<WarPlayer, 64> players{};
    std::map<Id, WarRule> rules{}; // Diplomatic action hash to loaded definition.
    Int earliest_major_turn = 0, denounce_delay = 5, peace_minimum = 10;
    Int minor_action_index = -1;
    Int adjacent_range = 10, adjacent_cities = 2;
    const Map* map = nullptr;
    std::vector<Int> alive_minors{};
    std::set<Id> tier_three{};
    std::optional<Int> golden_commemoration{}; // Resolved XP1 reference.
    const eras::GameEras* eras = nullptr;
    contact::Manager* contacts = nullptr;
    influence::EnvoyOrders* envoys = nullptr;

    std::function<void(Int owner, Int other, bool value)> delegation{}, embassy{};
    std::function<void(Int target, Int sender)> block_influence{};
    std::function<void(Int actor, Int other, Id war, bool joint)> declared{};
    std::function<void(Id type, Int recipient, Int actor, Int other)> notify{};
    std::function<void(Id event, const Fields&)> report_statement{};
    std::function<Int(const Action&, Int sender)> peace_response{};
    std::function<void(const Action&, Int other, Int result)> peace_result{};

    std::function<void(Id notice, Int recipient, Int other, Id promise)> promise_notice{};
    std::function<void(Int owner, Int other, Id promise)> promise_broken{}, promise_kept{};
    std::function<void(Int owner, Int other, Id promise, bool first)> log_broken{};
    std::function<void(Int owner, Int other, Id promise)> log_kept{};
    std::function<void(Id notice, Int recipient, Int other, Id war)> casus_notice{};

    Int reduction_denounced = 0, reduction_at_war = 0;
    // IsDiplomaticActionValid, with a hash or collection index and native flags.
    std::function<bool(Int player, Int action, Int target, bool, bool, bool, Fields*, bool)> action_valid{};
    void BindCombat(city_range_attack::Manager&) const;
    deals::Treaties& treaties() const;
    void Bind(Manager&);
    [[nodiscard]] bool IsOccupyingOriginalFriendCity(Int occupier, Int actor) const;
    [[nodiscard]] bool AreAdjacentEmpires(Int actor, Int other) const;
    [[nodiscard]] bool HasGoldenAgeWithCommemorationType(Int player, Int choice) const;
};

[[nodiscard]] bool WarTypeNeedsDenouncement(Id);
[[nodiscard]] Id DeclarationForAction(Id action);

struct DeclareWar {
    static void Register(StatementRegistry&);
    [[nodiscard]] static bool Registered(Id type);
    [[nodiscard]] static Statement Create(Id type);
    [[nodiscard]] static Statement Create(Id type, Int from, Int to);
    [[nodiscard]] static Id GetActionType();
    [[nodiscard]] static bool ActionRequiresResponse();
    [[nodiscard]] static bool IsValid();
    static void Process(const Statement&, const Session*, Manager&, const WarContext&);

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::DeclareWar
public:
    // XP2 declaration 0x2919260
    virtual ~DeclareWar();  // virtual slot 0
    // XP2 declaration 0x2919040
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;  // virtual slot 9
protected:
    // XP2 declaration 0x2918e80
    DeclareWar(GameCore::Diplomacy::Statement::Types::Type eType);
#endif // XP2 scaffold
};

// Sessions store statement values. The native subclasses add no state beyond
// the two action slots used here, so dispatch keeps the stored value as owner.
struct ProposeAction : Statement {
    explicit ProposeAction(Id);
    ProposeAction(Id, Int from, Int to);
    [[nodiscard]] static Id GetActionType(const Statement&);
    [[nodiscard]] static bool ActionRequiresResponse(const Statement&);
    [[nodiscard]] static bool IsValid(const Statement&, const Manager&);
    static void ToVariants(const Statement&, Fields&, const Session* = nullptr);
    static void FromVariants(Statement&, const Fields&, std::span<const Id> wars = {});
    static void Process(Statement&, const Session*, Manager&, const WarContext&);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Diplomacy::Statement::ProposeAction
public:
    // XP2 declaration 0x291b980
    // XP2 declaration 0x291b9c0
    virtual ~ProposeAction();  // virtual slot 0
#endif // XP2 scaffold
};

struct MakePeace : ProposeAction {
    static constexpr Id statement_type = 0x19a71b70;
    using Registration = std::pair<Id, Statement (*)(Id)>;
    explicit MakePeace(Id);
    MakePeace(Id, Int from, Int to);
    [[nodiscard]] static Statement Create(Id type);
    [[nodiscard]] static Statement Create(Int from, Int to);
    [[nodiscard]] static Registration Register();
    static void FromVariants(Statement&, const Fields&, std::span<const Id> wars = {});

#if 0 // XP2 scaffold
// GameCore::Diplomacy::Statement::MakePeace
public:
    // XP2 declaration 0x291b6a0
    virtual ~MakePeace();  // virtual slot 0
    // XP2 declaration 0x291b510
    virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;  // virtual slot 9
#endif // XP2 scaffold
};

struct SetWarState {
    static constexpr Id type = 0x44001a67;
    [[nodiscard]] static Action Create(Id type);
    [[nodiscard]] static Action Create(Int from, Int to, Id war, bool joint);
    [[nodiscard]] static bool IsValid();
    [[nodiscard]] static bool ShowUI(const Action&);
    [[nodiscard]] static bool TestProcess(const Action&, std::vector<Id>* report_keys);
    static void Process(const Action&, Manager&, WarContext&);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Diplomacy::Action::SetWarState
public:
    // XP2 declaration 0x2910c00
    virtual ~SetWarState();  // virtual slot 0
    // No separate body
    static GameCore::Diplomacy::Action::SetWarState * Create(Data::TypedVariantMap &);
protected:
    // XP2 declaration 0x29105a0
    SetWarState(GameCore::Diplomacy::Action::Types::Type eType);
#endif // XP2 scaffold
};

} // namespace c6::diplomacy
