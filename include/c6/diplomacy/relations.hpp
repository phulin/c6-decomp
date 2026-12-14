#pragma once

#include "c6/diplomacy/diplomacy.hpp"
#include "c6/eras/eras.hpp"
#include "c6/components/game_components.hpp"
#include "c6/growth.hpp"
#include "c6/movement/movement.hpp"
#include "c6/research/research.hpp"

#include <set>

namespace c6::city_transfer { struct Diplomacy; }
namespace c6::found_city { struct Player; }
namespace c6::governors { struct Governors; }
namespace c6::tourism { struct Player; }
namespace c6::trade { struct Manager; }
namespace c6::visibility { struct Manager; }

namespace c6::diplomacy {

struct DiplomacyRules final : components::Component {
    DiplomacyRules();
    static DiplomacyRules* Get(const components::RuleManager&);
    Id last_read_version;
    std::function<bool(Id)> game_value{};
    Int max_time_between_meetings = 0, min_time_between_special_sessions = 0;
    eras::Speed speed{};

    void Initialize() override;
    void InitializePostLoad() override;
    [[nodiscard]] bool AlliesShareVisibility() const;
    [[nodiscard]] Int GetWorldCongressTurnsBetweenSessions() const;
    [[nodiscard]] Int GetWorldCongressTurnsBetweenSpecialSessions() const;

};

// The alliance type is stored in movement::Relations for shared lookups.
template<class Turn>
struct DiplomaticRelationship {
    Turn alliance_turn;
    // Linux XP2 RVA 0x2987dd0
    DiplomaticRelationship() : alliance_turn(-1) {}
};
using AllianceRelationship = DiplomaticRelationship<Int>;

struct Relationship : AllianceRelationship {
    bool friendship = false, defensive_pact = false;
    Int met_turn = -1, friendship_turn = -1, permanent_turn = -1, pact_turn = -1;
    Int grievance = 0, holder = -1, grievance_turn = -1;
    Int tension = 0, tension_turn = -1;
    Int research_tech = -1, research_turn = -1;
    Int modifier_type = -1, modifier_amount = 0;
    Int joint_target = -1, joint_turn = -1;
    Int war_turn = -1, aggressor = -1, aggressor_turn = -1;
    bool shares_suzerain = false;
    Int shared_turn = -1;
};

// Argument values have passed through the effect parameter processor.
struct AdjustPlayerEnforceBorders {
    bool enable = true;
    bool Initialize(bool value = true);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

};

struct AdjustBlockEntryUnitType {
    Int unit_type = -1;
    bool Initialize(Int unit = -1);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerOtherGovernmentIntolerance {
    Int multiplier = 1, flat_bonus = 0;
    bool Initialize(Int multiplier_q8 = 256, Int flat_bonus_q8 = 0);
    bool Apply(civics::PlayerCulture&) const;
    bool Remove(civics::PlayerCulture&) const;

};

struct AdjustPlayerWarmongerMultiplier {
    AdjustPlayerWarmongerMultiplier();
    Int amount_q8;
    bool Initialize(Int value_q8 = 256);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct PlayerAdjustFavorFromDelegations {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

};

struct PlayerAdjustFavorFromEmbassies {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

};

struct AdjustPlayerAlliedWarWarmongerDiscount {
    Int discount = 0;
    bool Initialize(Int discount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

};

struct AdjustPlayerJointWarExperience {
    Int range = 0;
    bool Initialize(Int range_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

};

struct AdjustPlayerJointWarPlunder {
    Int multiplier = 0;
    bool Initialize(Int multiplier_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

};

struct AdjustPlayerMaxWarmongerPercent {
    Int max_percent = 0;
    bool Initialize(Int max_percent_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

};

struct AdjustWarWeariness {
    Int amount = 0;
    bool enemy = false, domestic = false, overall = false;
    bool Initialize(Int amount_q8 = 0, bool vs_enemy = false, bool at_home = false, bool everywhere = false);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

};

struct AdjustPlayerAlliancePointsForCommonEnemyModifier {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

};

struct AdjustPlayerAlliancePointsForModifier {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

};

struct AdjustPlayerAlliancePointsForTradeModifier {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

};

struct AdjustGrievanceDecay {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustGrievanceGeneration {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct DisableGrievanceDecay {
    bool disable = true;
    bool Initialize(bool value = true);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AlliancePlayerCultureSharingWithAlly {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

};

struct AlliancePlayerEnvoyPointsPerAllyTributary {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

};

struct AlliancePlayerReligiousPressure {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

};

struct AlliancePlayerResearchAgreement {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(const eras::Speed& speed, Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

};

struct AlliancePlayerScienceForAllyTechs {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

};

struct AlliancePlayerTourismSharingWithAlly {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(tourism::Player& first, tourism::Player& second) const;
    bool Remove(tourism::Player& first, tourism::Player& second) const;

};

struct AlliancePlayerFaithIncomeFromAllyReligion {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

};

struct RelationSources {
    const found_city::Player* cities = nullptr;
    const initialization::Player* roster = nullptr; // Live city iteration order.
    const city_transfer::Diplomacy* occupation = nullptr;
    const governors::Governors* governors = nullptr;
    research::PlayerTechs* techs = nullptr;
    research::ResearchEffects research_effects{};
    std::function<Int(Id city)> culture_yield_q8{};
    [[nodiscard]] bool IsOccupyingOriginalCapital(Int other) const;
};

struct WearinessDistribution {
    CityWarWeariness losses{};
    Economic economic{100};
    Int points_per_loss = 0, extra_at_war = 0, extra_nonfounded = 0, extra_founded = 0;

    static bool HigherEnemyWeariness(const PlayerDiplomacy&, Int a, Int b);
    static bool HigherPeacefulWeariness(const PlayerDiplomacy&, Int a, Int b);
    static bool LargerEnemyCity(const RelationSources&, Id a, Id b);
    static bool LargerPeacefulCity(const RelationSources&, Id a, Id b);
    static bool LargerForeignCity(const RelationSources&, Id a, Id b);
    static bool LargerFoundedCity(const RelationSources&, Id a, Id b);
    void ApplyWarWeariness(const PlayerDiplomacy&, const RelationSources&);
};

enum class RelationSignal {
    friendship, pact, alliance_started, alliance_ended, alliance_level, borders, research_started, research_ended, peace
};

struct GrievanceLogItem {
    GrievanceLogItem();
    GrievanceLogItem(const GrievanceLogItem&);
    GrievanceLogItem(GrievanceLogItem&&) noexcept;
    GrievanceLogItem& operator=(const GrievanceLogItem&) = default;
    GrievanceLogItem(Int target, Int initiator, Int stamp, Int delta, std::string description, std::string argument)
        : player(target), other(initiator), turn(stamp), amount(delta),
          reason(std::move(description)), detail(std::move(argument)) {}

    Int player, other, turn, amount;
    std::string reason, detail;
};

struct RelationEffects {
    // Signals and reports run synchronously, after the corresponding write.
    std::function<void(RelationSignal, Int first, Int second, Int value)> signal{};
    std::function<void(Id event, Int first, Int second, Int value)> report{};
    std::function<void(Id type, Int recipient, Int other)> notify{};
    std::function<void(Int first, Int second, bool add)> visibility{};
    std::function<void(Int owner, Int other)> expel{}, recheck_visibility{};
    std::function<void(WorkerCityID city, Int other)> displace_spies{};
    std::function<Int(Int first, Int second)> same_society{}; // -1 if none.
    visibility::Manager* sight = nullptr;
    requirements::Signal<Int, Int, Int> alliance_declared{}, alliance_ended{}, alliance_leveled{};
};

struct DiplomaticRelations : movement::Relations, components::Component {
    struct Uninitialized {};
    explicit DiplomaticRelations(Uninitialized);
    explicit DiplomaticRelations(Int slots = 64);
    static const DiplomaticRelations* Get(const components::Game&);
    static DiplomaticRelations* Edit(components::Game&);
    static void RegisterComponent(components::Game&, const char*, components::Factory);
    static std::unique_ptr<DiplomaticRelations> CreateComponent();
    std::uint64_t archive_id = UINT32_MAX;
    std::array<PlayerDiplomacy*, 64> players{};
    std::array<RelationSources, 64> sources{};
    std::vector<Int> ever_alive_majors{};
    std::vector<Relationship> pairs{}; // Same reverse triangular order as movement.
    std::vector<GrievanceLogItem> grievance_log{};
    RelationEffects effects{};
    eras::Speed speed{};
    Int friendship_limit = 0, alliance_limit = 0;
    Int level_two = 0, level_three = 0;
    Int points_multiplier = 0, points_trade = 0, points_society = 0;
    Int grievance_decay_rate = 0, possess_capital = 0, possess_city = 0;
    bool allies_share_vis_flag = true;
    bool allies_share_visibility = false; // Resolved option when no rule component is bound.
    const DiplomacyRules* rules = nullptr;
    const trade::Manager* trade = nullptr;
    std::optional<Int> research_alliance{}; // Collection index of hash 0xd22c5d65.
    const research::GameTechs* technologies = nullptr;
    std::set<Int> critical_techs{};

    void Initialize() override;
    void Uninitialize() override;
    void Reset();
    void SetAlliesShareVisFlag(bool enabled);
    [[nodiscard]] bool GetAlliesShareVisFlag() const;
    [[nodiscard]] Int GetLastTurnPlayerWasOfferedDeal(Int target, std::span<const Int> living) const;
    [[nodiscard]] std::size_t index(Int a, Int b) const;
    [[nodiscard]] bool valid(Int id) const;
    [[nodiscard]] PlayerDiplomacy& player(Int id) const;
    [[nodiscard]] bool HasMet(Int a, Int b) const;
    void SetHasMet(Int a, Int b, Int turn);
    [[nodiscard]] Int GetMetTurn(Int a, Int b) const;
    [[nodiscard]] bool HasDeclaredFriendship(Int a, Int b) const;
    [[nodiscard]] Int GetDeclaredFriendshipTurn(Int a, Int b) const;
    void SetHasDeclaredFriendship(Int a, Int b, bool value, Int turn);
    [[nodiscard]] bool IsInDefensivePact(Int a, Int b) const;
    void SetIsInDefensivePact(Int a, Int b, bool value, Int turn);
    void SetResearchAgreementTech(Int a, Int b, Int tech, Int turn);
    [[nodiscard]] Int GetResearchAgreementTech(Int a, Int b) const;
    void SetJointWarTarget(Int a, Int b, Int target, Int turn);
    [[nodiscard]] Int GetJointWarTarget(Int a, Int b) const;
    [[nodiscard]] bool StartedWarWith(Int a, Int b) const;
    [[nodiscard]] Int GetWarType(Int a, Int b) const;
    [[nodiscard]] Int GetWarChangedTurn(Int a, Int b) const;
    Int& EditWarChangedTurn(Int a, Int b);
    void SetSharesSuzerain(Int a, Int b, bool value, Int turn);
    [[nodiscard]] bool SharesSuzerain(Int a, Int b) const;
    [[nodiscard]] Int GetSharesSuzerainTurn(Int a, Int b) const;
    [[nodiscard]] Int GetAllianceType(Int a, Int b) const;
    [[nodiscard]] Int GetDeclaredAllianceTurn(Int a, Int b) const;
    void SetIsAllied(Int a, Int b, Int type, Int turn);
    void SetPermanentAlliance(Int a, Int b, Int turn);
    void ResetAllianceDuration(Int a, Int b, Int turn);
    [[nodiscard]] Int GetAlliancePointsPerTurn(Int a, Int b, std::span<const Int> living) const;
    [[nodiscard]] Int FindBestTechtoStealFromPlayer(Int owner, Int other) const;

    void SetAllianceModifierAmount(Int a, Int b, Int type, Int value);
    [[nodiscard]] Int GetAllianceModifierType(Int a, Int b) const;
    [[nodiscard]] Int GetAllianceModifierAmount(Int a, Int b) const;
    void AddGrievanceLogEntry(const GrievanceLogItem&, bool flag);
    [[nodiscard]] Int GetNumGrievanceLogEntries() const;
    [[nodiscard]] const GrievanceLogItem* GetGrievanceLogEntryByIndex(Int index) const;
    [[nodiscard]] Int GetGrievanceChangePerTurn(Int a, Int b, Int turn) const;
    [[nodiscard]] Int GetGrievanceScore(Int a, Int b) const;
    [[nodiscard]] Int GetTensionScore(Int a, Int b) const;
    [[nodiscard]] Int GetLastTensionIncreaseTurn(Int a, Int b) const;
    void ChangeGrievanceScore(Int a, Int b, Int delta, Int turn);
    void ChangeTensionScore(Int a, Int b, Int delta, Int turn);
    void ChangeGrievanceAndTension(Int a, Int b, Int delta, Int turn);
    [[nodiscard]] Int ComputeGrievanceChangePerTurn(Int a, Int b, Int turn) const;
    void DecayGrievanceScore(Int a, Int b, Int turn);
    using components::Component::DoTurn;
    void DoTurn(Int turn, std::span<const Int> living);

};

[[nodiscard]] Int CountOutgoingRoutesTo(const trade::Manager&, Int owner, Int other);

} // namespace c6::diplomacy
