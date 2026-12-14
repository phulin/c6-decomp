#pragma once

#include "xp2/types.hpp"

#include "c6/diplomacy/diplomacy.hpp"
#include "c6/eras/eras.hpp"
#include "c6/components/game_components.hpp"
#include "c6/growth.hpp"
#include "c6/movement/movement.hpp"
#include "c6/research/research.hpp"

#include <optional>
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

public:
    // XP2 declaration 0x2be2680
    bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be26a0
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be26e0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2be26f0
    void Write(Serialization::OStream & stream);
    using c6::components::Component::Uninitialize;
    // XP2 declaration 0x2be2720
    void Uninitialize(::xp2::NativeCall);
    // XP2 declaration 0x2be2b60
    void Destruct();
    // XP2 declaration 0x2be2b80
    unsigned int GetID() const;
};

// The alliance type is stored in movement::Relations for shared lookups.
template<class Value>
struct DiplomaticRelationship {
    // The native constructor stamps the turn only. The manager supplies the value.
    std::optional<Value> value;
    Int alliance_turn;
    // Linux XP2 RVA 0x2987dd0
    // Linux XP2 template DiplomaticRelationship.DiplomaticRelationship
    DiplomaticRelationship() : alliance_turn(-1) {}
};
using AllianceRelationship = DiplomaticRelationship<GameCore::AllianceTypes>;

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

public:
    // XP2 declaration 0x234e5b0
    static const char * GetTypeName();
    // XP2 declaration 0x234e5c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432040
    void Destruct();
    // XP2 declaration 0x24946e0
    static void Construct();
};

struct AdjustBlockEntryUnitType {
    Int unit_type = -1;
    bool Initialize(Int unit = -1);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x23ce080
    static const char * GetTypeName();
    // XP2 declaration 0x23ce090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24374f0
    void Destruct();
    // XP2 declaration 0x25e7480
    static void Construct();
};

struct AdjustPlayerOtherGovernmentIntolerance {
    Int multiplier = 1, flat_bonus = 0;
    bool Initialize(Int multiplier_q8 = 256, Int flat_bonus_q8 = 0);
    bool Apply(civics::PlayerCulture&) const;
    bool Remove(civics::PlayerCulture&) const;

public:
    // XP2 declaration 0x234f670
    static const char * GetTypeName();
    // XP2 declaration 0x234f680
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432250
    void Destruct();
    // XP2 declaration 0x2499860
    static void Construct();
};

struct AdjustPlayerWarmongerMultiplier {
    AdjustPlayerWarmongerMultiplier();
    Int amount_q8;
    bool Initialize(Int value_q8 = 256);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x23a83c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a83d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24363b0
    void Destruct();
};

struct PlayerAdjustFavorFromDelegations {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

public:
    // XP2 declaration 0x23dd4e0
    static const char * GetTypeName();
    // XP2 declaration 0x23dd4f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438c00
    void Destruct();
    // XP2 declaration 0x26206c0
    static void Construct();
};

struct PlayerAdjustFavorFromEmbassies {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

public:
    // XP2 declaration 0x23dd5c0
    static const char * GetTypeName();
    // XP2 declaration 0x23dd5d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438c20
    void Destruct();
    // XP2 declaration 0x2620c20
    static void Construct();
};

struct AdjustPlayerAlliedWarWarmongerDiscount {
    Int discount = 0;
    bool Initialize(Int discount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

public:
    // XP2 declaration 0x234dfc0
    static const char * GetTypeName();
    // XP2 declaration 0x234dfd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431f80
    void Destruct();
    // XP2 declaration 0x24926a0
    static void Construct();
};

struct AdjustPlayerJointWarExperience {
    Int range = 0;
    bool Initialize(Int range_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

public:
    // XP2 declaration 0x234f180
    static const char * GetTypeName();
    // XP2 declaration 0x234f190
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432190
    void Destruct();
    // XP2 declaration 0x2497820
    static void Construct();
};

struct AdjustPlayerJointWarPlunder {
    Int multiplier = 0;
    bool Initialize(Int multiplier_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

public:
    // XP2 declaration 0x234f260
    static const char * GetTypeName();
    // XP2 declaration 0x234f270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24321b0
    void Destruct();
    // XP2 declaration 0x2497d80
    static void Construct();
};

struct AdjustPlayerMaxWarmongerPercent {
    Int max_percent = 0;
    bool Initialize(Int max_percent_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

public:
    // XP2 declaration 0x234f420
    static const char * GetTypeName();
    // XP2 declaration 0x234f430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24321f0
    void Destruct();
    // XP2 declaration 0x2498840
    static void Construct();
};

struct AdjustWarWeariness {
    Int amount = 0;
    bool enemy = false, domestic = false, overall = false;
    bool Initialize(Int amount_q8 = 0, bool vs_enemy = false, bool at_home = false, bool everywhere = false);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

public:
    // XP2 declaration 0x235c440
    static const char * GetTypeName();
    // XP2 declaration 0x235c450
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433880
    void Destruct();
    // XP2 declaration 0x24ccba0
    static void Construct();
};

struct AdjustPlayerAlliancePointsForCommonEnemyModifier {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

public:
    // XP2 declaration 0x23a5700
    static const char * GetTypeName();
    // XP2 declaration 0x23a5710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435f10
    void Destruct();
    // XP2 declaration 0x2584a90
    static void Construct();
};

struct AdjustPlayerAlliancePointsForModifier {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

public:
    // XP2 declaration 0x23a57e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a57f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435f30
    void Destruct();
    // XP2 declaration 0x2584ff0
    static void Construct();
};

struct AdjustPlayerAlliancePointsForTradeModifier {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

public:
    // XP2 declaration 0x23a58c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a58d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435f50
    void Destruct();
    // XP2 declaration 0x2585550
    static void Construct();
};

struct AdjustGrievanceDecay {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x23d14d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d14e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437a80
    void Destruct();
    // XP2 declaration 0x25f5dd0
    static void Construct();
};

struct AdjustGrievanceGeneration {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x23d15e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d15f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437aa0
    void Destruct();
    // XP2 declaration 0x25f6330
    static void Construct();
};

struct DisableGrievanceDecay {
    bool disable = true;
    bool Initialize(bool value = true);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x23dc710
    static const char * GetTypeName();
    // XP2 declaration 0x23dc720
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438ae0
    void Destruct();
    // XP2 declaration 0x261d500
    static void Construct();
};

struct AlliancePlayerCultureSharingWithAlly {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

public:
    // XP2 declaration 0x23aa1d0
    static const char * GetTypeName();
    // XP2 declaration 0x23aa1e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436700
    // XP2 declaration 0x2436730
    void Destruct();
    // XP2 declaration 0x2597e90
    static void Construct();
};

struct AlliancePlayerEnvoyPointsPerAllyTributary {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

public:
    // XP2 declaration 0x23aa340
    static const char * GetTypeName();
    // XP2 declaration 0x23aa350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436750
    // XP2 declaration 0x2436780
    void Destruct();
    // XP2 declaration 0x25983f0
    static void Construct();
};

struct AlliancePlayerReligiousPressure {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

public:
    // XP2 declaration 0x23aa4b0
    static const char * GetTypeName();
    // XP2 declaration 0x23aa4c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24367a0
    // XP2 declaration 0x24367d0
    void Destruct();
    // XP2 declaration 0x2598950
    static void Construct();
};

struct AlliancePlayerResearchAgreement {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(const eras::Speed& speed, Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

public:
    // XP2 declaration 0x23aa620
    static const char * GetTypeName();
    // XP2 declaration 0x23aa630
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24367f0
    // XP2 declaration 0x2436820
    void Destruct();
    // XP2 declaration 0x2598eb0
    static void Construct();
};

struct AlliancePlayerScienceForAllyTechs {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

public:
    // XP2 declaration 0x23aa7a0
    static const char * GetTypeName();
    // XP2 declaration 0x23aa7b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436840
    // XP2 declaration 0x2436870
    void Destruct();
    // XP2 declaration 0x2599410
    static void Construct();
};

struct AlliancePlayerTourismSharingWithAlly {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(tourism::Player& first, tourism::Player& second) const;
    bool Remove(tourism::Player& first, tourism::Player& second) const;

public:
    // XP2 declaration 0x23aa910
    static const char * GetTypeName();
    // XP2 declaration 0x23aa920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436890
    // XP2 declaration 0x24368c0
    void Destruct();
    // XP2 declaration 0x2599970
    static void Construct();
};

struct AlliancePlayerFaithIncomeFromAllyReligion {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

public:
    // XP2 declaration 0x23aaa80
    static const char * GetTypeName();
    // XP2 declaration 0x23aaa90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24368e0
    // XP2 declaration 0x2436910
    void Destruct();
    // XP2 declaration 0x2599ed0
    static void Construct();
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

public:
    // XP2 declaration 0x2988a30
    // DWARF: AutoVariableString toString() const;
    ::xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x298a660
    void Destruct();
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

public:
    // XP2 declaration 0x2981860
    // XP2 declaration 0x29819b0
    void Destruct();
    // XP2 declaration 0x29820f0
    void LogAllianceMade(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, unsigned int alliance);
    // XP2 declaration 0x2982190
    void LogAllianceEnded(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, unsigned int alliance);
    // XP2 declaration 0x2982250
    void LogDeal(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::Diplomacy::Deal::ProposalAction status, const GameCore::Diplomacy::Deal::Instance & deal);
    // XP2 declaration 0x2983d30
    void LogDiplomaticEvent(GameCore::PlayerTypes eInitiator, GameCore::PlayerTypes eRecipient, String::Basic szEvent, String::Basic szDetails);
    // XP2 declaration 0x2984c20
    String::Basic GetWarTypeString(GameCore::WarTypes war) const;
    // XP2 declaration 0x2985c20
    String::Basic GetGrievanceChangeTooltip(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator);
    // XP2 declaration 0x2985c70
    void LogGaveInfluence(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2, int iNumTokens);
    // XP2 declaration 0x2985d10
    void LogDenouncement(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2);
    // XP2 declaration 0x2985db0
    void LogCityConquered(GameCore::PlayerTypes ePrevOwner, const GameCore::City::Instance * pkNewCity);
    // XP2 declaration 0x2985e40
    void LogDelegation(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2);
    // XP2 declaration 0x2985ee0
    void LogEmbassy(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2);
    // XP2 declaration 0x2985f80
    void LogPromiseMade(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise);
    // XP2 declaration 0x2986070
    void LogPromiseRefused(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise);
    // XP2 declaration 0x2986160
    void LogPromiseKept(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise);
    // XP2 declaration 0x2986250
    void LogPromiseBroken(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise, bool bPromiseMade);
    // XP2 declaration 0x29863a0
    void LogTeamWarDeclaration(const GameCore::Player::Instance * initiator, GameCore::TeamTypes eTargetTeam, GameCore::WarTypes warType, bool start) const;
    // XP2 declaration 0x2986500
    void GetAllianceTypeLevelEffectText(String::Basic & sText, GameCore::AllianceTypes eAllianceType, int iAllianceLevel, bool bIncludePrevious) const;
    // XP2 declaration 0x2988110
    // DWARF: GameCore::Game::DiplomaticRelationship<bool> & GetSymmetricDeal<bool>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> > & vector);
    ::xp2::Type<"GameCore::Game::DiplomaticRelationship<bool>"> & GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"bool">);
    // XP2 declaration 0x2988140
    // DWARF: const bool GetSymmetricDealValue<bool>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    const bool GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"bool">) const;
    // XP2 declaration 0x2988180
    // DWARF: int GetSymmetricDealGameTurn<bool>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    int GetSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"bool">) const;
    // XP2 declaration 0x2988350
    // DWARF: GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes> & GetSymmetricDeal<GameCore::AllianceTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> > & vector);
    ::xp2::Type<"GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>"> & GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"GameCore::AllianceTypes">);
    // XP2 declaration 0x2988430
    // DWARF: const GameCore::AllianceTypes GetSymmetricDealValue<GameCore::AllianceTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    const GameCore::AllianceTypes GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"GameCore::AllianceTypes">) const;
    // XP2 declaration 0x2988470
    // DWARF: int GetSymmetricDealGameTurn<GameCore::AllianceTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    int GetSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"GameCore::AllianceTypes">) const;
    // XP2 declaration 0x2988500
    // DWARF: GameCore::Game::DiplomaticRelationship<GameCore::TechTypes> & GetSymmetricDeal<GameCore::TechTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & vector);
    ::xp2::Type<"GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>"> & GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"GameCore::TechTypes">);
    // XP2 declaration 0x2988530
    // DWARF: const GameCore::TechTypes GetSymmetricDealValue<GameCore::TechTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    const GameCore::TechTypes GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"GameCore::TechTypes">) const;
    // XP2 declaration 0x2988570
    // DWARF: GameCore::Game::DiplomaticRelationship<GameCore::WarTypes> & GetSymmetricDeal<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector);
    ::xp2::Type<"GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>"> & GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"GameCore::WarTypes">);
    // XP2 declaration 0x29885a0
    // DWARF: GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes> & GetSymmetricDeal<GameCore::PlayerTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> > & vector);
    ::xp2::Type<"GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>"> & GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"GameCore::PlayerTypes">);
    // XP2 declaration 0x29885d0
    // DWARF: const GameCore::WarTypes GetSymmetricDealValue<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    const GameCore::WarTypes GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"GameCore::WarTypes">) const;
    // XP2 declaration 0x2988610
    // DWARF: const GameCore::PlayerTypes GetSymmetricDealValue<GameCore::PlayerTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    const GameCore::PlayerTypes GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"GameCore::PlayerTypes">) const;
    // XP2 declaration 0x2988650
    // DWARF: int GetSymmetricDealGameTurn<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    int GetSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"GameCore::WarTypes">) const;
    // XP2 declaration 0x29886e0
    // DWARF: int & EditSymmetricDealGameTurn<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector);
    int & EditSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"GameCore::WarTypes">);
    // XP2 declaration 0x29887e0
    // DWARF: GameCore::Game::DiplomaticRelationship<int> & GetSymmetricDeal<int>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> > & vector);
    ::xp2::Type<"GameCore::Game::DiplomaticRelationship<int>"> & GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"int">);
    // XP2 declaration 0x2988810
    // DWARF: const int GetSymmetricDealValue<int>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    const int GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"int">) const;
    // XP2 declaration 0x2988850
    // DWARF: int GetSymmetricDealGameTurn<int>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    int GetSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const ::xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> >"> & vector, ::xp2::Specialization<"int">) const;
};

[[nodiscard]] Int CountOutgoingRoutesTo(const trade::Manager&, Int owner, Int other);

} // namespace c6::diplomacy
