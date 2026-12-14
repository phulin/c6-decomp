#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Components.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Unit/Movement.hpp"
#include "GameCore/Player/Techs.hpp"

#include <optional>
#include <set>

namespace GameCore::AI { struct Diplomatic; }
namespace Simulation::FoundCity { struct Player; }
namespace GameCore::Player { struct Governors; }
namespace Simulation::PlotYield { struct Players; }
namespace Simulation::Tourism { struct Player; }
namespace GameCore::Trade { struct Manager; }
namespace GameCore::Map::Player::Visibility { struct Manager; }

namespace GameCore::Rules::Diplomacy {

struct Instance final : Simulation::Components::Component {
    Instance();
    static Instance* Get(const GameCore::Rules::Manager&);
    Simulation::Diplomacy::Id last_read_version;
    std::function<bool(Simulation::Diplomacy::Id)> game_value{};
    Simulation::Diplomacy::Int max_time_between_meetings = 0, min_time_between_special_sessions = 0;
    Simulation::Eras::Speed speed{};

    void Initialize() override;
    void InitializePostLoad() override;
    [[nodiscard]] bool AlliesShareVisibility() const;
    [[nodiscard]] Simulation::Diplomacy::Int GetWorldCongressTurnsBetweenSessions() const;
    [[nodiscard]] Simulation::Diplomacy::Int GetWorldCongressTurnsBetweenSpecialSessions() const;

public:
    // XP2 declaration 0x2be2680
    bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be26a0
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2be26e0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2be26f0
    void Write(Serialization::OStream & stream);
    using Simulation::Components::Component::Uninitialize;
    // XP2 declaration 0x2be2720
    void Uninitialize(::xp2::NativeCall);
    // XP2 declaration 0x2be2b60
    void Destruct();
    // XP2 declaration 0x2be2b80
    unsigned int GetID() const;
};

} // namespace GameCore::Rules::Diplomacy

namespace Simulation::Diplomacy {

// The alliance type is stored in movement::Relations for shared lookups.
template<class Value>
struct DiplomaticRelationship {
    // The native constructor stamps the turn only. The manager supplies the value.
    std::optional<Value> value;
    Int game_turn;
    // Linux XP2 RVA 0x2987dd0
    // Linux XP2 template DiplomaticRelationship.DiplomaticRelationship
    DiplomaticRelationship() : game_turn(-1) {}
};
using AllianceRelationship = DiplomaticRelationship<GameCore::AllianceTypes>;

struct Relationship : AllianceRelationship {
    bool defensive_pact = false;
    Int met_turn = -1, permanent_turn = -1, pact_turn = -1;
    Int grievance = 0, holder = -1, grievance_turn = -1;
    Int research_tech = -1, research_turn = -1;
    Int modifier_type = -1, modifier_amount = 0;
    Int joint_target = -1, joint_turn = -1;
    Int war_turn = -1, aggressor = -1, aggressor_turn = -1;
    bool shares_suzerain = false;
    Int shared_turn = -1;
};

}

namespace GameEffects::Effects {

// Argument values have passed through the effect parameter processor.
// Linux XP2 RVA 0x2432040
struct AdjustPlayerEnforceBorders {
    bool enable = true;
    bool Initialize(bool value = true);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24946e0
    static void Construct();
};

// Linux XP2 RVA 0x24374f0
struct AdjustBlockEntryUnitType {
    Simulation::Diplomacy::Int unit_type = -1;
    bool Initialize(Simulation::Diplomacy::Int unit = -1);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e7480
    static void Construct();
};

// Linux XP2 RVA 0x2432250
struct AdjustPlayerOtherGovernmentIntolerance {
    Simulation::Diplomacy::Int multiplier = 1, flat_bonus = 0;
    bool Initialize(Simulation::Diplomacy::Int multiplier_q8 = 256, Simulation::Diplomacy::Int flat_bonus_q8 = 0);
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2499860
    static void Construct();
};

// Linux XP2 RVA 0x24363b0
struct AdjustPlayerWarmongerMultiplier {
    AdjustPlayerWarmongerMultiplier();
    Simulation::Diplomacy::Int amount_q8;
    bool Initialize(Simulation::Diplomacy::Int value_q8 = 256);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2438c00
struct PlayerAdjustFavorFromDelegations {
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26206c0
    static void Construct();
};

// Linux XP2 RVA 0x2438c20
struct PlayerAdjustFavorFromEmbassies {
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2620c20
    static void Construct();
};

// Linux XP2 RVA 0x2431f80
struct AdjustPlayerAlliedWarWarmongerDiscount {
    Simulation::Diplomacy::Int discount = 0;
    bool Initialize(Simulation::Diplomacy::Int discount_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24926a0
    static void Construct();
};

// Linux XP2 RVA 0x2432190
struct AdjustPlayerJointWarExperience {
    Simulation::Diplomacy::Int range = 0;
    bool Initialize(Simulation::Diplomacy::Int range_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2497820
    static void Construct();
};

// Linux XP2 RVA 0x24321b0
struct AdjustPlayerJointWarPlunder {
    Simulation::Diplomacy::Int multiplier = 0;
    bool Initialize(Simulation::Diplomacy::Int multiplier_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2497d80
    static void Construct();
};

// Linux XP2 RVA 0x24321f0
struct AdjustPlayerMaxWarmongerPercent {
    Simulation::Diplomacy::Int max_percent = 0;
    bool Initialize(Simulation::Diplomacy::Int max_percent_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2498840
    static void Construct();
};

// Linux XP2 RVA 0x2433880
struct AdjustWarWeariness {
    Simulation::Diplomacy::Int amount = 0;
    bool enemy = false, domestic = false, overall = false;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0, bool vs_enemy = false, bool at_home = false, bool everywhere = false);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ccba0
    static void Construct();
};

// Linux XP2 RVA 0x2435f10
struct AdjustPlayerAlliancePointsForCommonEnemyModifier {
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2584a90
    static void Construct();
};

// Linux XP2 RVA 0x2435f30
struct AdjustPlayerAlliancePointsForModifier {
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2584ff0
    static void Construct();
};

// Linux XP2 RVA 0x2435f50
struct AdjustPlayerAlliancePointsForTradeModifier {
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2585550
    static void Construct();
};

// Linux XP2 RVA 0x2437a80
struct AdjustGrievanceDecay {
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f5dd0
    static void Construct();
};

// Linux XP2 RVA 0x2437aa0
struct AdjustGrievanceGeneration {
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f6330
    static void Construct();
};

// Linux XP2 RVA 0x2438ae0
struct DisableGrievanceDecay {
    bool disable = true;
    bool Initialize(bool value = true);
    bool Apply(GameCore::Player::Diplomacy&) const;
    bool Remove(GameCore::Player::Diplomacy&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x261d500
    static void Construct();
};

// Linux XP2 RVA 0x2436700 0x2436730
struct AlliancePlayerCultureSharingWithAlly {
    std::shared_ptr<const void> owner{};
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;
    bool Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2597e90
    static void Construct();
};

// Linux XP2 RVA 0x2436750 0x2436780
struct AlliancePlayerEnvoyPointsPerAllyTributary {
    std::shared_ptr<const void> owner{};
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;
    bool Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25983f0
    static void Construct();
};

// Linux XP2 RVA 0x24367a0 0x24367d0
struct AlliancePlayerReligiousPressure {
    std::shared_ptr<const void> owner{};
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;
    bool Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2598950
    static void Construct();
};

// Linux XP2 RVA 0x24367f0 0x2436820
struct AlliancePlayerResearchAgreement {
    std::shared_ptr<const void> owner{};
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(const Simulation::Eras::Speed& speed, Simulation::Diplomacy::Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;
    bool Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2598eb0
    static void Construct();
};

// Linux XP2 RVA 0x2436840 0x2436870
struct AlliancePlayerScienceForAllyTechs {
    std::shared_ptr<const void> owner{};
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;
    bool Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2599410
    static void Construct();
};

// Linux XP2 RVA 0x2436890 0x24368c0
struct AlliancePlayerTourismSharingWithAlly {
    std::shared_ptr<const void> owner{};
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(Simulation::Tourism::Player& first, Simulation::Tourism::Player& second) const;
    bool Remove(Simulation::Tourism::Player& first, Simulation::Tourism::Player& second) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2599970
    static void Construct();
};

// Linux XP2 RVA 0x24368e0 0x2436910
struct AlliancePlayerFaithIncomeFromAllyReligion {
    std::shared_ptr<const void> owner{};
    Simulation::Diplomacy::Int amount = 0;
    bool Initialize(Simulation::Diplomacy::Int amount_q8 = 0, std::shared_ptr<const void> context = {});
    bool Apply(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;
    bool Remove(GameCore::Player::Diplomacy& first, GameCore::Player::Diplomacy& second) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2599ed0
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Diplomacy {

struct RelationSources {
    const FoundCity::Player* cities = nullptr;
    const GameCore::Player::Instance* roster = nullptr; // Live city iteration order.
    const GameCore::AI::Diplomatic* occupation = nullptr;
    const GameCore::Player::Governors* governors = nullptr;
    GameCore::Player::Techs* techs = nullptr;
    Research::ResearchEffects research_effects{};
    std::function<Int(Id city)> culture_yield_q8{};
    [[nodiscard]] bool IsOccupyingOriginalCapital(Int other) const;
};

struct WearinessDistribution {
    CityWarWeariness losses{};
    Economic economic{100};
    Int points_per_loss = 0, extra_at_war = 0, extra_nonfounded = 0, extra_founded = 0;

    static bool HigherEnemyWeariness(const GameCore::Player::Diplomacy&, Int a, Int b);
    static bool HigherPeacefulWeariness(const GameCore::Player::Diplomacy&, Int a, Int b);
    static bool LargerEnemyCity(const RelationSources&, Id a, Id b);
    static bool LargerPeacefulCity(const RelationSources&, Id a, Id b);
    static bool LargerForeignCity(const RelationSources&, Id a, Id b);
    static bool LargerFoundedCity(const RelationSources&, Id a, Id b);
    void ApplyWarWeariness(const GameCore::Player::Diplomacy&, const RelationSources&);
};

enum class RelationSignal {
    friendship, pact, alliance_started, alliance_ended, alliance_level, borders, research_started, research_ended, peace
};

}

namespace GameCore::Game {

struct GrievanceLogItem {
    GrievanceLogItem();
    GrievanceLogItem(const GrievanceLogItem&);
    GrievanceLogItem(GrievanceLogItem&&) noexcept;
    GrievanceLogItem& operator=(const GrievanceLogItem&) = default;
    GrievanceLogItem(Simulation::Diplomacy::Int target, Simulation::Diplomacy::Int initiator, Simulation::Diplomacy::Int stamp, Simulation::Diplomacy::Int delta, std::string description, std::string argument)
        : player(target), other(initiator), turn(stamp), amount(delta),
          reason(std::move(description)), detail(std::move(argument)) {}

    Simulation::Diplomacy::Int player, other, turn, amount;
    std::string reason, detail;

public:
    // XP2 declaration 0x2988a30
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x298a660
    void Destruct();
};

} // namespace GameCore::Game

namespace Simulation::Diplomacy {

struct RelationEffects {
    // Signals and reports run synchronously, after the corresponding write.
    std::function<void(RelationSignal, Int first, Int second, Int value)> signal{};
    std::function<void(Id event, Int first, Int second, Int value)> report{};
    std::function<void(Id type, Int recipient, Int other)> notify{};
    std::function<void(Int first, Int second, bool add)> visibility{};
    std::function<void(Int owner, Int other)> expel{}, recheck_visibility{};
    std::function<void(WorkerCityID city, Int other)> displace_spies{};
    std::function<Int(Int first, Int second)> same_society{}; // -1 if none.
    GameCore::Map::Player::Visibility::Manager* sight = nullptr;
    Requirements::Signal<Int, Int, Int> alliance_declared{}, alliance_ended{}, alliance_leveled{};
};

}

namespace GameCore::Game {

struct DiplomaticRelations : Simulation::Movement::Relations, Simulation::Components::Component {
    struct Uninitialized {};
    explicit DiplomaticRelations(Uninitialized);
    explicit DiplomaticRelations(Simulation::Diplomacy::Int slots = 64);
    static const DiplomaticRelations* Get(const Simulation::Components::Game&);
    static DiplomaticRelations* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, Simulation::Components::Factory);
    static std::unique_ptr<DiplomaticRelations> CreateComponent();
    std::uint64_t archive_id = UINT32_MAX;
    std::array<GameCore::Player::Diplomacy*, 64> players{};
    std::array<Simulation::Diplomacy::RelationSources, 64> sources{};
    std::vector<Simulation::Diplomacy::Int> ever_alive_majors{};
    std::vector<Simulation::Diplomacy::Relationship> pairs{}; // Same reverse triangular order as movement.
    std::vector<GrievanceLogItem> grievance_log{};
    Simulation::Diplomacy::RelationEffects effects{};
    Simulation::Eras::Speed speed{};
    Simulation::Diplomacy::Int friendship_limit = 0, alliance_limit = 0;
    Simulation::Diplomacy::Int level_two = 0, level_three = 0;
    Simulation::Diplomacy::Int points_multiplier = 0, points_trade = 0, points_society = 0;
    Simulation::Diplomacy::Int grievance_decay_rate = 0, possess_capital = 0, possess_city = 0;
    bool allies_share_vis_flag = true;
    bool allies_share_visibility = false; // Resolved option when no rule component is bound.
    const GameCore::Rules::Diplomacy::Instance* rules = nullptr;
    const GameCore::Trade::Manager* trade = nullptr;
    std::optional<Simulation::Diplomacy::Int> research_alliance{}; // Collection index of hash 0xd22c5d65.
    const Techs* technologies = nullptr;
    std::set<Simulation::Diplomacy::Int> critical_techs{};
    const Simulation::PlotYield::Players* player_manager = nullptr;

    template<class T>
    using Deals = std::vector<Simulation::Diplomacy::DiplomaticRelationship<T>>;
    Deals<bool> friendships{};
    Deals<Simulation::Diplomacy::Int> tensions{};

    [[nodiscard]] std::size_t deal_index(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    [[nodiscard]] bool valid_deal_player(GameCore::PlayerTypes id) const;

    // Linux XP2 RVA 0x2988110 0x2988350 0x2988500 0x2988570 0x29885a0 0x29887e0
    template<class T>
    Simulation::Diplomacy::DiplomaticRelationship<T>& GetSymmetricDeal(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                                Deals<T>& deals) {
        return deals.at(deal_index(static_cast<Simulation::Diplomacy::Int>(a), static_cast<Simulation::Diplomacy::Int>(b)));
    }

    // Linux XP2 RVA 0x2988140 0x2988430 0x2988530 0x29885d0 0x2988610 0x2988810
    template<class T>
    [[nodiscard]] const T GetSymmetricDealValue(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                               const Deals<T>& deals) const {
        return deals.at(deal_index(static_cast<Simulation::Diplomacy::Int>(a), static_cast<Simulation::Diplomacy::Int>(b))).value.value();
    }

    // Linux XP2 RVA 0x2988180 0x2988470 0x2988650 0x2988850
    template<class T>
    [[nodiscard]] Simulation::Diplomacy::Int GetSymmetricDealGameTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b,
                                              const Deals<T>& deals) const {
        if (!valid_deal_player(a) || !valid_deal_player(b)) return -1;
        return deals.at(deal_index(static_cast<Simulation::Diplomacy::Int>(a), static_cast<Simulation::Diplomacy::Int>(b))).game_turn;
    }

    // Linux XP2 RVA 0x29886e0
    template<class T>
    Simulation::Diplomacy::Int& EditSymmetricDealGameTurn(GameCore::PlayerTypes a, GameCore::PlayerTypes b, Deals<T>& deals) {
        const auto slot = valid_deal_player(a) && valid_deal_player(b)
            ? deal_index(static_cast<Simulation::Diplomacy::Int>(a), static_cast<Simulation::Diplomacy::Int>(b)) : 0;
        return deals.at(slot).game_turn;
    }

    void Initialize() override;
    void Uninitialize() override;
    void Reset();
    void SetAlliesShareVisFlag(bool enabled);
    [[nodiscard]] bool GetAlliesShareVisFlag() const;
    [[nodiscard]] Simulation::Diplomacy::Int GetLastTurnPlayerWasOfferedDeal(Simulation::Diplomacy::Int target, std::span<const Simulation::Diplomacy::Int> living) const;
    [[nodiscard]] std::size_t index(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    [[nodiscard]] bool valid(Simulation::Diplomacy::Int id) const;
    [[nodiscard]] GameCore::Player::Diplomacy& player(Simulation::Diplomacy::Int id) const;
    [[nodiscard]] bool HasMet(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    void SetHasMet(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, Simulation::Diplomacy::Int turn);
    [[nodiscard]] Simulation::Diplomacy::Int GetMetTurn(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    [[nodiscard]] bool HasDeclaredFriendship(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetDeclaredFriendshipTurn(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    void SetHasDeclaredFriendship(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, bool value, Simulation::Diplomacy::Int turn);
    [[nodiscard]] bool IsInDefensivePact(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    void SetIsInDefensivePact(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, bool value, Simulation::Diplomacy::Int turn);
    void SetResearchAgreementTech(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, Simulation::Diplomacy::Int tech, Simulation::Diplomacy::Int turn);
    [[nodiscard]] Simulation::Diplomacy::Int GetResearchAgreementTech(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    void SetJointWarTarget(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, Simulation::Diplomacy::Int target, Simulation::Diplomacy::Int turn);
    [[nodiscard]] Simulation::Diplomacy::Int GetJointWarTarget(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    [[nodiscard]] bool StartedWarWith(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetWarType(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetWarChangedTurn(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    Simulation::Diplomacy::Int& EditWarChangedTurn(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b);
    void SetSharesSuzerain(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, bool value, Simulation::Diplomacy::Int turn);
    [[nodiscard]] bool SharesSuzerain(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetSharesSuzerainTurn(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetAllianceType(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetDeclaredAllianceTurn(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    void SetIsAllied(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, Simulation::Diplomacy::Int type, Simulation::Diplomacy::Int turn);
    void SetPermanentAlliance(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, Simulation::Diplomacy::Int turn);
    void ResetAllianceDuration(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, Simulation::Diplomacy::Int turn);
    [[nodiscard]] Simulation::Diplomacy::Int GetAlliancePointsPerTurn(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, std::span<const Simulation::Diplomacy::Int> living) const;
    [[nodiscard]] Simulation::Diplomacy::Int FindBestTechtoStealFromPlayer(Simulation::Diplomacy::Int owner, Simulation::Diplomacy::Int other) const;

    void SetAllianceModifierAmount(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, Simulation::Diplomacy::Int type, Simulation::Diplomacy::Int value);
    [[nodiscard]] Simulation::Diplomacy::Int GetAllianceModifierType(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetAllianceModifierAmount(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    void AddGrievanceLogEntry(const GrievanceLogItem&, bool flag);
    [[nodiscard]] Simulation::Diplomacy::Int GetNumGrievanceLogEntries() const;
    [[nodiscard]] const GrievanceLogItem* GetGrievanceLogEntryByIndex(Simulation::Diplomacy::Int index) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetGrievanceChangePerTurn(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, Simulation::Diplomacy::Int turn) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetGrievanceScore(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetTensionScore(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetLastTensionIncreaseTurn(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) const;
    void ChangeGrievanceScore(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, Simulation::Diplomacy::Int delta, Simulation::Diplomacy::Int turn);
    void ChangeTensionScore(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, Simulation::Diplomacy::Int delta, Simulation::Diplomacy::Int turn);
    void ChangeGrievanceAndTension(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, Simulation::Diplomacy::Int delta, Simulation::Diplomacy::Int turn);
    [[nodiscard]] Simulation::Diplomacy::Int ComputeGrievanceChangePerTurn(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, Simulation::Diplomacy::Int turn) const;
    void DecayGrievanceScore(Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b, Simulation::Diplomacy::Int turn);
    using Simulation::Components::Component::DoTurn;
    void DoTurn(Simulation::Diplomacy::Int turn, std::span<const Simulation::Diplomacy::Int> living);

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
};

} // namespace GameCore::Game

namespace Simulation::Diplomacy {

[[nodiscard]] Int CountOutgoingRoutesTo(const GameCore::Trade::Manager&, Int owner, Int other);

} // namespace Simulation::Diplomacy
