#pragma once

#include "c6/diplomacy.hpp"
#include "c6/eras.hpp"
#include "c6/game_components.hpp"
#include "c6/growth.hpp"
#include "c6/movement.hpp"
#include "c6/research.hpp"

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
    Id last_read_version;
    std::function<bool(Id)> game_value{};
    Int max_time_between_meetings = 0, min_time_between_special_sessions = 0;
    eras::Speed speed{};

    void Initialize() override;
    void InitializePostLoad() override;
    [[nodiscard]] bool AlliesShareVisibility() const;
    [[nodiscard]] Int GetWorldCongressTurnsBetweenSessions() const;
    [[nodiscard]] Int GetWorldCongressTurnsBetweenSpecialSessions() const;

#if 0 // XP2 scaffold
// GameCore::Rules::Diplomacy::Instance
public:
    // XP2 declaration 0x2be2b60
    virtual ~DiplomacyRules();  // virtual slot 0
    // XP2 declaration 0x2be2680
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2be26a0
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2be2b80
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2be2720
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2be26e0
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2be26f0
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
#endif // XP2 scaffold
};

// The alliance type is stored in movement::Relations for shared lookups.
struct AllianceRelationship {
    Int alliance_turn;
    AllianceRelationship();
};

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEnforceBorders
public:
    // XP2 declaration 0x2432040
    virtual ~AdjustPlayerEnforceBorders();  // virtual slot 0
    // XP2 declaration 0x24946e0
    AdjustPlayerEnforceBorders();
    // XP2 declaration 0x234e5b0
    static const char * GetTypeName();
    // XP2 declaration 0x234e5c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustBlockEntryUnitType {
    Int unit_type = -1;
    bool Initialize(Int unit = -1);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBlockEntryUnitType
public:
    // XP2 declaration 0x24374f0
    virtual ~AdjustBlockEntryUnitType();  // virtual slot 0
    // XP2 declaration 0x25e7480
    AdjustBlockEntryUnitType();
    // XP2 declaration 0x23ce080
    static const char * GetTypeName();
    // XP2 declaration 0x23ce090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerOtherGovernmentIntolerance {
    Int multiplier = 1, flat_bonus = 0;
    bool Initialize(Int multiplier_q8 = 256, Int flat_bonus_q8 = 0);
    bool Apply(civics::PlayerCulture&) const;
    bool Remove(civics::PlayerCulture&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance
public:
    // XP2 declaration 0x2432250
    virtual ~AdjustPlayerOtherGovernmentIntolerance();  // virtual slot 0
    // XP2 declaration 0x2499860
    AdjustPlayerOtherGovernmentIntolerance();
    // XP2 declaration 0x234f670
    static const char * GetTypeName();
    // XP2 declaration 0x234f680
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerWarmongerMultiplier {
    AdjustPlayerWarmongerMultiplier();
    Int amount_q8;
    bool Initialize(Int value_q8 = 256);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerWarmongerMultiplier
public:
    // XP2 declaration 0x24363b0
    virtual ~AdjustPlayerWarmongerMultiplier();  // virtual slot 0
    // XP2 declaration 0x23a83c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a83d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerAdjustFavorFromDelegations {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustFavorFromDelegations
public:
    // XP2 declaration 0x2438c00
    virtual ~PlayerAdjustFavorFromDelegations();  // virtual slot 0
    // XP2 declaration 0x26206c0
    PlayerAdjustFavorFromDelegations();
    // XP2 declaration 0x23dd4e0
    static const char * GetTypeName();
    // XP2 declaration 0x23dd4f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerAdjustFavorFromEmbassies {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustFavorFromEmbassies
public:
    // XP2 declaration 0x2438c20
    virtual ~PlayerAdjustFavorFromEmbassies();  // virtual slot 0
    // XP2 declaration 0x2620c20
    PlayerAdjustFavorFromEmbassies();
    // XP2 declaration 0x23dd5c0
    static const char * GetTypeName();
    // XP2 declaration 0x23dd5d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerAlliedWarWarmongerDiscount {
    Int discount = 0;
    bool Initialize(Int discount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount
public:
    // XP2 declaration 0x2431f80
    virtual ~AdjustPlayerAlliedWarWarmongerDiscount();  // virtual slot 0
    // XP2 declaration 0x24926a0
    AdjustPlayerAlliedWarWarmongerDiscount();
    // XP2 declaration 0x234dfc0
    static const char * GetTypeName();
    // XP2 declaration 0x234dfd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerJointWarExperience {
    Int range = 0;
    bool Initialize(Int range_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerJointWarExperience
public:
    // XP2 declaration 0x2432190
    virtual ~AdjustPlayerJointWarExperience();  // virtual slot 0
    // XP2 declaration 0x2497820
    AdjustPlayerJointWarExperience();
    // XP2 declaration 0x234f180
    static const char * GetTypeName();
    // XP2 declaration 0x234f190
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerJointWarPlunder {
    Int multiplier = 0;
    bool Initialize(Int multiplier_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerJointWarPlunder
public:
    // XP2 declaration 0x24321b0
    virtual ~AdjustPlayerJointWarPlunder();  // virtual slot 0
    // XP2 declaration 0x2497d80
    AdjustPlayerJointWarPlunder();
    // XP2 declaration 0x234f260
    static const char * GetTypeName();
    // XP2 declaration 0x234f270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerMaxWarmongerPercent {
    Int max_percent = 0;
    bool Initialize(Int max_percent_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerMaxWarmongerPercent
public:
    // XP2 declaration 0x24321f0
    virtual ~AdjustPlayerMaxWarmongerPercent();  // virtual slot 0
    // XP2 declaration 0x2498840
    AdjustPlayerMaxWarmongerPercent();
    // XP2 declaration 0x234f420
    static const char * GetTypeName();
    // XP2 declaration 0x234f430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustWarWeariness {
    Int amount = 0;
    bool enemy = false, domestic = false, overall = false;
    bool Initialize(Int amount_q8 = 0, bool vs_enemy = false, bool at_home = false, bool everywhere = false);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWarWeariness
public:
    // XP2 declaration 0x2433880
    virtual ~AdjustWarWeariness();  // virtual slot 0
    // XP2 declaration 0x24ccba0
    AdjustWarWeariness();
    // XP2 declaration 0x235c440
    static const char * GetTypeName();
    // XP2 declaration 0x235c450
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerAlliancePointsForCommonEnemyModifier {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier
public:
    // XP2 declaration 0x2435f10
    virtual ~AdjustPlayerAlliancePointsForCommonEnemyModifier();  // virtual slot 0
    // XP2 declaration 0x2584a90
    AdjustPlayerAlliancePointsForCommonEnemyModifier();
    // XP2 declaration 0x23a5700
    static const char * GetTypeName();
    // XP2 declaration 0x23a5710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerAlliancePointsForModifier {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliancePointsForModifier
public:
    // XP2 declaration 0x2435f30
    virtual ~AdjustPlayerAlliancePointsForModifier();  // virtual slot 0
    // XP2 declaration 0x2584ff0
    AdjustPlayerAlliancePointsForModifier();
    // XP2 declaration 0x23a57e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a57f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerAlliancePointsForTradeModifier {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAlliancePointsForTradeModifier
public:
    // XP2 declaration 0x2435f50
    virtual ~AdjustPlayerAlliancePointsForTradeModifier();  // virtual slot 0
    // XP2 declaration 0x2585550
    AdjustPlayerAlliancePointsForTradeModifier();
    // XP2 declaration 0x23a58c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a58d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustGrievanceDecay {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGrievanceDecay
public:
    // XP2 declaration 0x2437a80
    virtual ~AdjustGrievanceDecay();  // virtual slot 0
    // XP2 declaration 0x25f5dd0
    AdjustGrievanceDecay();
    // XP2 declaration 0x23d14d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d14e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustGrievanceGeneration {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGrievanceGeneration
public:
    // XP2 declaration 0x2437aa0
    virtual ~AdjustGrievanceGeneration();  // virtual slot 0
    // XP2 declaration 0x25f6330
    AdjustGrievanceGeneration();
    // XP2 declaration 0x23d15e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d15f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct DisableGrievanceDecay {
    bool disable = true;
    bool Initialize(bool value = true);
    bool Apply(PlayerDiplomacy&) const;
    bool Remove(PlayerDiplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::DisableGrievanceDecay
public:
    // XP2 declaration 0x2438ae0
    virtual ~DisableGrievanceDecay();  // virtual slot 0
    // XP2 declaration 0x261d500
    DisableGrievanceDecay();
    // XP2 declaration 0x23dc710
    static const char * GetTypeName();
    // XP2 declaration 0x23dc720
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AlliancePlayerCultureSharingWithAlly {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerCultureSharingWithAlly
public:
    // XP2 declaration 0x2436700
    // XP2 declaration 0x2436730
    virtual ~AlliancePlayerCultureSharingWithAlly();  // virtual slot 0
    // XP2 declaration 0x2597e90
    AlliancePlayerCultureSharingWithAlly();
    // XP2 declaration 0x23aa1d0
    static const char * GetTypeName();
    // XP2 declaration 0x23aa1e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AlliancePlayerEnvoyPointsPerAllyTributary {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary
public:
    // XP2 declaration 0x2436750
    // XP2 declaration 0x2436780
    virtual ~AlliancePlayerEnvoyPointsPerAllyTributary();  // virtual slot 0
    // XP2 declaration 0x25983f0
    AlliancePlayerEnvoyPointsPerAllyTributary();
    // XP2 declaration 0x23aa340
    static const char * GetTypeName();
    // XP2 declaration 0x23aa350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AlliancePlayerReligiousPressure {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerReligiousPressure
public:
    // XP2 declaration 0x24367a0
    // XP2 declaration 0x24367d0
    virtual ~AlliancePlayerReligiousPressure();  // virtual slot 0
    // XP2 declaration 0x2598950
    AlliancePlayerReligiousPressure();
    // XP2 declaration 0x23aa4b0
    static const char * GetTypeName();
    // XP2 declaration 0x23aa4c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AlliancePlayerResearchAgreement {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(const eras::Speed& speed, Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerResearchAgreement
public:
    // XP2 declaration 0x24367f0
    // XP2 declaration 0x2436820
    virtual ~AlliancePlayerResearchAgreement();  // virtual slot 0
    // XP2 declaration 0x2598eb0
    AlliancePlayerResearchAgreement();
    // XP2 declaration 0x23aa620
    static const char * GetTypeName();
    // XP2 declaration 0x23aa630
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AlliancePlayerScienceForAllyTechs {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerScienceForAllyTechs
public:
    // XP2 declaration 0x2436840
    // XP2 declaration 0x2436870
    virtual ~AlliancePlayerScienceForAllyTechs();  // virtual slot 0
    // XP2 declaration 0x2599410
    AlliancePlayerScienceForAllyTechs();
    // XP2 declaration 0x23aa7a0
    static const char * GetTypeName();
    // XP2 declaration 0x23aa7b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AlliancePlayerTourismSharingWithAlly {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(tourism::Player& first, tourism::Player& second) const;
    bool Remove(tourism::Player& first, tourism::Player& second) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerTourismSharingWithAlly
public:
    // XP2 declaration 0x2436890
    // XP2 declaration 0x24368c0
    virtual ~AlliancePlayerTourismSharingWithAlly();  // virtual slot 0
    // XP2 declaration 0x2599970
    AlliancePlayerTourismSharingWithAlly();
    // XP2 declaration 0x23aa910
    static const char * GetTypeName();
    // XP2 declaration 0x23aa920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AlliancePlayerFaithIncomeFromAllyReligion {
    std::shared_ptr<const void> owner{};
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(PlayerDiplomacy& first, PlayerDiplomacy& second) const;
    bool Remove(PlayerDiplomacy& first, PlayerDiplomacy& second) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion
public:
    // XP2 declaration 0x24368e0
    // XP2 declaration 0x2436910
    virtual ~AlliancePlayerFaithIncomeFromAllyReligion();  // virtual slot 0
    // XP2 declaration 0x2599ed0
    AlliancePlayerFaithIncomeFromAllyReligion();
    // XP2 declaration 0x23aaa80
    static const char * GetTypeName();
    // XP2 declaration 0x23aaa90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Game::DiplomaticRelations
public:
    // XP2 declaration 0x2981860
    // XP2 declaration 0x29819b0
    virtual ~DiplomaticRelations();  // virtual slot 0
    // XP2 declaration 0x29820f0
    void LogAllianceMade(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, uint alliance);
    // XP2 declaration 0x2982190
    void LogAllianceEnded(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, uint alliance);
    // XP2 declaration 0x2985c70
    void LogGaveInfluence(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2, int iNumTokens);
    // XP2 declaration 0x2982250
    void LogDeal(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::Diplomacy::Deal::ProposalAction status, const GameCore::Diplomacy::Deal::Instance & deal);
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
    // XP2 declaration 0x2985c20
    String::Basic GetGrievanceChangeTooltip(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator);
    // XP2 declaration 0x2986500
    void GetAllianceTypeLevelEffectText(String::Basic & sText, GameCore::AllianceTypes eAllianceType, int iAllianceLevel, bool bIncludePrevious) const;
private:
    // XP2 declaration 0x2983d30
    void LogDiplomaticEvent(GameCore::PlayerTypes eInitiator, GameCore::PlayerTypes eRecipient, String::Basic szEvent, String::Basic szDetails);
    // XP2 declaration 0x2984c20
    String::Basic GetWarTypeString(GameCore::WarTypes war) const;
    // XP2 declaration 0x2988140
    const bool GetSymmetricDealValue<bool>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    // XP2 declaration 0x2988430
    const GameCore::AllianceTypes GetSymmetricDealValue<GameCore::AllianceTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    // XP2 declaration 0x2988530
    const GameCore::TechTypes GetSymmetricDealValue<GameCore::TechTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    // XP2 declaration 0x29885d0
    const GameCore::WarTypes GetSymmetricDealValue<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    // XP2 declaration 0x2988610
    const GameCore::PlayerTypes GetSymmetricDealValue<GameCore::PlayerTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    // XP2 declaration 0x2988810
    const int GetSymmetricDealValue<int>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    // XP2 declaration 0x2988180
    int GetSymmetricDealGameTurn<bool>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    // XP2 declaration 0x2988470
    int GetSymmetricDealGameTurn<GameCore::AllianceTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    // XP2 declaration 0x2988650
    int GetSymmetricDealGameTurn<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    // XP2 declaration 0x2988850
    int GetSymmetricDealGameTurn<int>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> > & vector) const;
    // XP2 declaration 0x29886e0
    int & EditSymmetricDealGameTurn<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector);
    // XP2 declaration 0x2988110
    GameCore::Game::DiplomaticRelationship<bool> & GetSymmetricDeal<bool>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> > & vector);
    // XP2 declaration 0x2988350
    GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes> & GetSymmetricDeal<GameCore::AllianceTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> > & vector);
    // XP2 declaration 0x2988500
    GameCore::Game::DiplomaticRelationship<GameCore::TechTypes> & GetSymmetricDeal<GameCore::TechTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > & vector);
    // XP2 declaration 0x2988570
    GameCore::Game::DiplomaticRelationship<GameCore::WarTypes> & GetSymmetricDeal<GameCore::WarTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> > & vector);
    // XP2 declaration 0x29885a0
    GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes> & GetSymmetricDeal<GameCore::PlayerTypes>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> > & vector);
    // XP2 declaration 0x29887e0
    GameCore::Game::DiplomaticRelationship<int> & GetSymmetricDeal<int>(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> > & vector);
#endif // XP2 scaffold
};

[[nodiscard]] Int CountOutgoingRoutesTo(const trade::Manager&, Int owner, Int other);

} // namespace c6::diplomacy

#if 0 // XP2 scaffold
// Free functions and template instantiations
    // XP2 declaration 0x2be2670  stock game-access
    // DWARF Rules_Diplomacy.cpp:38
    GameCore::Rules::Diplomacy::Instance & GameCore::Rules::Diplomacy::Get();
#endif // XP2 scaffold
