#pragma once

#include "GameCore/Definition/References.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/ParentPtr.hpp"
#include <EASTL/vector.h>

#include "XP2/Types.hpp"
#include "Types/Vector.hpp"

#include "GameCore/Game/Components.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Random.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <list>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <span>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

namespace GameCore::Player { struct Stats; }
namespace Simulation::World { struct Congress; }
namespace GameCore::Player { struct Culture; }
namespace GameCore::Game::Climate { struct Manager; }
namespace Simulation::Policies { struct PlayerPolicies; }
namespace Simulation::Tourism { struct Player; }
namespace GameCore::Trade { struct Manager; }
namespace GameCore::Emergency { struct Manager; }
namespace GameCore::Game { struct DiplomaticRelations; }
namespace Simulation::Influence { struct EnvoyPlayer; }
namespace Simulation::TradeOperations { struct BonusFavor; }

namespace Simulation::Congress {

using Int = std::int32_t;
using Hash = std::uint32_t;
using Slots = std::array<Int, 64>;
}

namespace GameCore::Congress { struct Manager; }

namespace Simulation::Congress {

struct Penalty {
    Int divisor = 1, minimum = 0, maximum = 0;
};

struct Rules {
    Economic economic{100};
    Int baseline = 0, suzerain = 0, grievances_start = 0, owned_capital = 0;
    Penalty grievances{}, co2{};
    Int emergency_cost = 0, minimum_special_interval = 0, alliance = 0;

    [[nodiscard]] Int GetFavorCostOfVotes(Int votes) const;
    [[nodiscard]] Int GetMaxVoteswithFavor(Int favor) const;
};

enum class Source {
    baseline, extra, suzerain, tourism, policies, buildings, co2, grievances,
    capitals, government, trade, alliances, delegation, embassy
};

struct Favor {
    Int value_q8 = 0;
    std::vector<std::pair<Source, Int>> steps_q8;
};

using Refund = GameCore::Player::ResolutionEffectRefund;
struct City { bool original_capital; Int original_owner; bool original_major; };
struct Minor { Int suzerain, bonus; };

// Envoy and route orders own two of the per-bonus tables in this model.
struct BonusTables {
    Influence::EnvoyPlayer& envoys;
    TradeOperations::BonusFavor& routes;
    Hash minor_bonus_count, government_slot_count;
};

}

namespace GameCore::Player {

struct ResolutionEffectRefund {
    ResolutionTypes eResolution;
    int iWhichEffect;
    int iRefundPercent;
};

struct Congress : Component::IInstance {
    static Congress* Create();
    Congress();
    explicit Congress(Simulation::ArchiveSync*);
    ~Congress() override;

    using FavorTable = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
    ParentPtr<Instance> m_pPlayer;
    FAutoArchiveClassContainer<Congress> m_syncArchive;
    FAutoVariable<int, Congress> m_iPlayerFavor{"m_iPlayerFavor", m_syncArchive, 0};
    FAutoVariable<int, Congress> m_iLifetimeFavor{"m_iLifetimeFavor", m_syncArchive, 0};
    FAutoVariable<int, Congress> m_iPlayerFavorEnteringCongress{"m_iPlayerFavorEnteringCongress", m_syncArchive, 0};
    FAutoVariable<int, Congress> m_iExtraFavorPerTurn{"m_iExtraFavorPerTurn", m_syncArchive, 0};
    FAutoVariable<int, Congress> m_iSuzerainFavorMultiplier{"m_iSuzerainFavorMultiplier", m_syncArchive, 0};
    FAutoVariable<int, Congress> m_iAllianceFavorMultiplier{"m_iAllianceFavorMultiplier", m_syncArchive, 0};
    FAutoVariable<FavorTable, Congress> m_aiSuzerainFavorByType{"m_aiSuzerainFavorByType", m_syncArchive};
    FAutoVariable<FavorTable, Congress> m_aiInfluenceTokenFavorByType{"m_aiInfluenceTokenFavorByType", m_syncArchive};
    FAutoVariable<FavorTable, Congress> m_aiTradeRouteFavorByType{"m_aiTradeRouteFavorByType", m_syncArchive};
    FAutoVariable<FavorTable, Congress> m_iFavorFromGovernmentSlots{"m_iFavorFromGovernmentSlots", m_syncArchive};
    FAutoVariable<FavorTable, Congress> m_aiTradeRouteByTypeModifier{"m_aiTradeRouteByTypeModifier", m_syncArchive};
    FAutoVariable<int, Congress> m_iEmergencyTargetFavorModifier{"m_iEmergencyTargetFavorModifier", m_syncArchive, 0};
    FAutoVariable<int, Congress> m_iEmergencyMemberFavorModifier{"m_iEmergencyMemberFavorModifier", m_syncArchive, 0};
    FAutoVariable<int, Congress> m_iGreatPersonFavorModifier{"m_iGreatPersonFavorModifier", m_syncArchive, 0};
    FAutoVariable<int, Congress> m_iBidCostModifier{"m_iBidCostModifier", m_syncArchive, 0};
    FAutoVariable<eastl::vector<ResolutionEffectRefund>, Congress> m_vResolutionEffectRefunds{"m_vResolutionEffectRefunds", m_syncArchive};
    FAutoVariable<bool, Congress> m_bWantsCongresstoMeet{"m_bWantsCongresstoMeet", m_syncArchive};
    FAutoVariable<int, Congress> m_iDiploVPLastTurn{"m_iDiploVPLastTurn", m_syncArchive};
    int m_iLastTurnConsideredCongress = -1;
    int m_iCongressStageCompleted = -1;

    // Existing simulation and stream views borrow the registered values.
    int& favor = m_iPlayerFavor.m_value;
    int& favor_earned = m_iLifetimeFavor.m_value;
    int& entering_favor = m_iPlayerFavorEnteringCongress.m_value;
    int& extra_favor = m_iExtraFavorPerTurn.m_value;
    int& suzerain_multiplier = m_iSuzerainFavorMultiplier.m_value;
    int& alliance_multiplier = m_iAllianceFavorMultiplier.m_value;
    FavorTable& bonus_percent = m_aiSuzerainFavorByType.m_value;
    FavorTable& influence_favor = m_aiInfluenceTokenFavorByType.m_value;
    FavorTable& route_favor = m_aiTradeRouteFavorByType.m_value;
    FavorTable& slot_favor = m_iFavorFromGovernmentSlots.m_value;
    FavorTable& trade_route_modifier = m_aiTradeRouteByTypeModifier.m_value;
    int& emergency_target = m_iEmergencyTargetFavorModifier.m_value;
    int& emergency_member = m_iEmergencyMemberFavorModifier.m_value;
    int& great_person_favor = m_iGreatPersonFavorModifier.m_value;
    int& bid_cost_modifier = m_iBidCostModifier.m_value;
    eastl::vector<ResolutionEffectRefund>& refunds = m_vResolutionEffectRefunds.m_value;
    bool& wants_meeting = m_bWantsCongresstoMeet.m_value;
    int& reported_points = m_iDiploVPLastTurn.m_value;
    int& last_considered = m_iLastTurnConsideredCongress;
    int& completed_turn = m_iCongressStageCompleted;
    Simulation::Congress::Int id = -1, victory_points_q8 = 0;

    // Outputs of other player components, in whole units.
    Simulation::Congress::Int tourism = 0, policies = 0, buildings = 0;
    Simulation::Congress::Int trade = 0, alliances = 0, delegation = 0, embassy = 0;
    Simulation::Congress::Int government = -1, government_favor = 0;
    bool anarchy = false;
    std::map<Simulation::Congress::Int, Simulation::Congress::Int> slot_counts, grievances_from;
    std::set<Simulation::Congress::Int> met;
    std::vector<Simulation::Congress::City> cities;
    Simulation::Congress::Int this_co2 = 0, last_co2 = 0;
    std::function<void(Simulation::Congress::Int player, Simulation::Congress::Int delta)> notify_points;
    std::function<void(Simulation::Congress::Int player, Simulation::Congress::Int delta, Simulation::Congress::Int reason)> favor_changed;

    // When bound, these components supply the current value at each favor query.
    const Culture* culture = nullptr;
    const Simulation::Tourism::Player* visitor_stats = nullptr;
    const Simulation::Policies::PlayerPolicies* current_policies = nullptr;
    Simulation::Congress::Int building_count = 0;

    const std::uint64_t& archive_id = m_syncArchive.header.m_id;
    std::function<void(Simulation::Congress::Hash)> report{};

    Stats* statistics = nullptr; // Borrowed, backed by this player.

    static void Register(Simulation::Components::PlayerManager&, const char*, Simulation::Components::Factory);
    static const Congress* Get(const Simulation::Components::PlayerManager&, const Player::IInstance&);
    static Congress* Edit(Simulation::Components::PlayerManager&, Player::IInstance&);
    static const Congress* Get(const Simulation::Components::PlayerManager&, Simulation::Congress::Int);
    static const Congress* Get(const Simulation::Components::PlayerManager&, const Player::IInstance*);
    static Congress* Edit(Simulation::Components::PlayerManager&, Simulation::Congress::Int);
    static Congress* Edit(Simulation::Components::PlayerManager&, Player::IInstance*);
    void Initialize(Simulation::Congress::Int owner, bool participant, Simulation::Congress::BonusTables);
    void Initialize(Instance&);
    void Uninitialize() override;
    void Reset();
    void ResetPlayer() override { Reset(); }
    void Reset(Simulation::Congress::BonusTables);
    void ResetTables(unsigned bonuses, unsigned slots);
    void ChangeWantsCongressToMeet(bool value);
    void SetLastTurnConsideredCongress(Simulation::Congress::Int turn);
    [[nodiscard]] Simulation::Congress::Int GetLastTurnConsideredCongress() const;
    void SetCongressCompletedTurn(Simulation::Congress::Int turn);
    [[nodiscard]] Simulation::Congress::Int GetCongressCompletedTurn() const;
    [[nodiscard]] Simulation::Congress::Int GetDiplomaticFavorEnteringCongress() const;
    void ChangeBidCostModifier(Simulation::Congress::Int amount);
    void ChangeExtraFavorPerTurn(Simulation::Congress::Int amount);
    [[nodiscard]] Simulation::Congress::Int GetExtraFavorPerTurn() const;
    void ChangeAllianceFavorMultiplier(Simulation::Congress::Int amount);
    [[nodiscard]] Simulation::Congress::Int GetAllianceFavorMultiplier() const;
    void ChangeSuzerainFavorMultiplier(Simulation::Congress::Int amount);
    [[nodiscard]] Simulation::Congress::Int GetSuzerainFavorMultiplier() const;
    void ChangeSuzerainFavorByBonusType(Simulation::Congress::Int bonus, Simulation::Congress::Int amount);
    [[nodiscard]] Simulation::Congress::Int GetSuzerainFavorByBonusType(Simulation::Congress::Int bonus) const;
    void ChangeSendTradeRouteByBonusTypeModifier(Simulation::Congress::Int bonus, Simulation::Congress::Int amount);
    [[nodiscard]] Simulation::Congress::Int GetSendTradeRouteByBonusTypeModifier(Simulation::Congress::Int bonus) const;
    void ChangeFavorFromGovernmentSlots(Simulation::Congress::Int amount, Simulation::Congress::Int slot);
    [[nodiscard]] Simulation::Congress::Int GetFavorFromGovernmentSlots(Simulation::Congress::Int slot) const;
    void ChangeEmergencyMemberFavorModifier(Simulation::Congress::Int amount);
    [[nodiscard]] Simulation::Congress::Int GetEmergencyMemberFavorModifier() const;
    void ChangeEmergencyTargetFavorModifier(Simulation::Congress::Int amount);
    [[nodiscard]] Simulation::Congress::Int GetEmergencyTargetFavorModifier() const;
    void DoTurn() override;
    [[nodiscard]] Simulation::Congress::Favor GetDiplomaticFavorPerTurn(const GameCore::Congress::Manager&, bool detailed) const;
    void ChangeDiplomaticFavor(Simulation::Congress::Int amount, Simulation::Congress::Int reason);
    void StoreDiplomaticFavorEnteringCongress();
    [[nodiscard]] Simulation::Congress::Int GetResolutionEffectRefundPercent(Simulation::Congress::Int resolution, Simulation::Congress::Int option) const;
    void ChangeResolutionEffectRefundPercent(Simulation::Congress::Int resolution, Simulation::Congress::Int option, Simulation::Congress::Int amount);

public:
    // XP2 declaration 0x2a66f70
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace Simulation::Congress {

// The roster slot borrows the state used for ballots and favor accounting.
struct PlayerBinding final : GameCore::Player::Component::IInstance {
    GameCore::Congress::Manager& session;
    GameCore::Player::Congress* state = nullptr;
    explicit PlayerBinding(GameCore::Congress::Manager& manager) : session(manager) {}
    void InitializePlayer(Int id) override;
    void Uninitialize() override { state = nullptr; }
};

struct ResolutionEffect { Int option; std::string modifier; };

// Definition target-kind hashes used by InitializeTarget.
enum class TargetKind : Hash {
    player = 0x971e421c, religion = 0x2999974a, resource = 0x855d97a5,
    promotion_class = 0x3fb57bdb, district = 0x080d3734, policy = 0xff7a3d6f,
    government = 0x5f149060, project = 0xef09d10b, great_work_object = 0x9ecbb9d8,
    great_person_class = 0xa0ac91ec, minor_civ_bonus = 0x12739664, governor = 0xa886d6d0,
    yield = 0xb1ee7844, building = 0xd8a30267, feature = 0xdf6d7483,
    unit_operation = 0x9bccf485, unspecified = 0xffffffff
};

struct TargetDefinition {
    Hash hash;
    std::string type;
};

}

namespace GameCore::Definition {

struct Resolution {
    Simulation::Congress::Int id;
    Simulation::Congress::Hash hash;
    bool injection = false;
    std::optional<Simulation::Congress::Int> earliest{}, latest{}; // Resolved chronology indices.
    std::optional<std::string> validator{};
    Simulation::Congress::TargetKind kind = Simulation::Congress::TargetKind::player;
    std::vector<Simulation::Congress::ResolutionEffect> effects{};
    std::string type{};
    std::optional<std::string> earliest_name{}, latest_name{};
    Simulation::Congress::Hash earliest_hash = UINT32_MAX, latest_hash = UINT32_MAX;

    [[nodiscard]] Simulation::Congress::Hash GetTypeHash() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] const char* GetResolutionType() const;
    [[nodiscard]] const char* GetEarliestEra() const;
    [[nodiscard]] Simulation::Congress::Hash GetEarliestEraHash() const;
    [[nodiscard]] const char* GetLatestEra() const;
    [[nodiscard]] Simulation::Congress::Hash GetLatestEraHash() const;
    [[nodiscard]] bool IsInjectionOnly() const;
    [[nodiscard]] const char* GetValidationLua() const;
    [[nodiscard]] const std::vector<Simulation::Congress::ResolutionEffect>& GetEffects() const;

    [[nodiscard]] Simulation::Congress::Hash GetTargetKindHash() const;
    [[nodiscard]] Simulation::Congress::Int GetCollectionIndex() const;

public:
    std::uint32_t GetAITargetChooserHash() const;
    std::int32_t GetDatabaseRowId() const;
    void SetAILuaTargetChooser(const char* value);
    void SetAITargetChooser(const char* value);
    void SetEarliestEra(const char* value);
    void SetEffect1Description(const char* value);
    void SetEffect2Description(const char* value);
    void SetLatestEra(const char* value);
    void SetName(const char* value);
    void SetResolutionType(const char* value);
    void SetTargetKind(const char* value);
    void SetValidationLua(const char* value);
    // XP2 declaration 0x226b060
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetIsInjectionOnly(bool value);
    // XP2 declaration 0x227f9e0
    // XP2 declaration 0x227fa80
    void Destruct();
    void SetCollectionIndex(std::uint32_t value);
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    GameCore::Definition::CongressAiChangeReferenceCollection ai_change_collection_reference{};
    void SetAiChangeCollectionReference(GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
    void SetEffects(GameCore::Definition::ResolutionEffectReferenceCollection && effects);
    std::uint32_t GetResolutionTypeHash() const;
    const char* GetEffect1Description() const;
    const char* GetEffect2Description() const;
    const char* GetName() const;

    std::int32_t database_row_id{};
    std::optional<std::string> ai_lua_target_chooser{};
    std::optional<std::string> ai_target_chooser{};
    std::uint32_t ai_target_chooser_hash{};
    std::optional<std::string> effect1_description{};
    std::optional<std::string> effect2_description{};
    std::string name{};
    std::string target_kind{};
};

} // namespace GameCore::Definition

namespace Simulation::Congress {

[[nodiscard]] Hash GetTargetTypeHash(std::span<const TargetDefinition>, Hash value);
[[nodiscard]] Int GetResolutionTypeIndex(std::span<const GameCore::Definition::Resolution>, Hash value);

}

namespace GameCore::Congress {

struct ResolutionTarget {
    template<class T>
    using Options = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;
    using Indices = std::array<std::uint32_t, 64>;

    // Linux XP2 RVA 0x2c61860
    ResolutionTarget() = default;
    virtual const char* GetResolutionTypeString() const = 0;
    virtual std::string GetTargetTypeString(const Manager&) const = 0;
    virtual String::Basic GetTargetStringForUI() const = 0;
    virtual void FindResolutionOptions(const Manager&) = 0;
    virtual void GetPossibleResolutionTargetStrings(PlayerTypes, std::vector<std::string>&) const = 0;
    virtual void GetPossibleResolutionTargetStringsForUI(PlayerTypes, std::vector<std::string>&) const = 0;

    // Each concrete target overrides just its own pair. The other overloads
    // retain the base hash conversion and the per-type static empty vector.
    // Linux XP2 RVA 0x2c61480
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const PlayerTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::player, value);
    }
    // Linux XP2 RVA 0x2c610a0
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const ReligionTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::religion, value);
    }
    // Linux XP2 RVA 0x2c610d0
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const ResourceTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::resource, value);
    }
    // Linux XP2 RVA 0x2c61100
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const UnitPromotionClassTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::promotion_class, value);
    }
    // Linux XP2 RVA 0x2c61130
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const DistrictTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::district, value);
    }
    // Linux XP2 RVA 0x2c61160
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const PolicyTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::policy, value);
    }
    // Linux XP2 RVA 0x2c61190
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const GovernmentTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::government, value);
    }
    // Linux XP2 RVA 0x2c611c0
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const ProjectTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::project, value);
    }
    // Linux XP2 RVA 0x2c611f0
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const GreatWorkObjectTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::great_work_object, value);
    }
    // Linux XP2 RVA 0x2c61220
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const GreatPersonClassTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::great_person_class, value);
    }
    // Linux XP2 RVA 0x2c61250
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const MinorCivBonusTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::minor_civ_bonus, value);
    }
    // Linux XP2 RVA 0x2c61280
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const GovernorTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::governor, value);
    }
    // Linux XP2 RVA 0x2c612b0
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const YieldTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::yield, value);
    }
    // Linux XP2 RVA 0x2c612e0
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const BuildingTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::building, value);
    }
    // Linux XP2 RVA 0x2c61310
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const FeatureTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::feature, value);
    }
    // Linux XP2 RVA 0x2c61340
    virtual void SubmitTarget(const Manager& m, PlayerTypes p, const UnitOperationTypes& value) {
        SubmitTargetFallback(m, p, Simulation::Congress::TargetKind::unit_operation, value);
    }

    virtual void SetFinalTarget(std::uint32_t index) = 0;
    virtual void SetPlayerChoiceToDefault(PlayerTypes player) = 0;

    // Linux XP2 RVA 0x2c614b0
    virtual const Options<PlayerTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, PlayerTypes) {
        return EmptyTargets<PlayerTypes>();
    }
    // Linux XP2 RVA 0x2c61380
    virtual const Options<ReligionTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, ReligionTypes) {
        return EmptyTargets<ReligionTypes>();
    }
    // Linux XP2 RVA 0x2c61390
    virtual const Options<ResourceTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, ResourceTypes) {
        return EmptyTargets<ResourceTypes>();
    }
    // Linux XP2 RVA 0x2c613a0
    virtual const Options<UnitPromotionClassTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, UnitPromotionClassTypes) {
        return EmptyTargets<UnitPromotionClassTypes>();
    }
    // Linux XP2 RVA 0x2c613b0
    virtual const Options<DistrictTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, DistrictTypes) {
        return EmptyTargets<DistrictTypes>();
    }
    // Linux XP2 RVA 0x2c613c0
    virtual const Options<PolicyTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, PolicyTypes) {
        return EmptyTargets<PolicyTypes>();
    }
    // Linux XP2 RVA 0x2c613d0
    virtual const Options<GovernmentTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, GovernmentTypes) {
        return EmptyTargets<GovernmentTypes>();
    }
    // Linux XP2 RVA 0x2c613e0
    virtual const Options<ProjectTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, ProjectTypes) {
        return EmptyTargets<ProjectTypes>();
    }
    // Linux XP2 RVA 0x2c613f0
    virtual const Options<GreatWorkObjectTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, GreatWorkObjectTypes) {
        return EmptyTargets<GreatWorkObjectTypes>();
    }
    // Linux XP2 RVA 0x2c61400
    virtual const Options<GreatPersonClassTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, GreatPersonClassTypes) {
        return EmptyTargets<GreatPersonClassTypes>();
    }
    // Linux XP2 RVA 0x2c61410
    virtual const Options<MinorCivBonusTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, MinorCivBonusTypes) {
        return EmptyTargets<MinorCivBonusTypes>();
    }
    // Linux XP2 RVA 0x2c61420
    virtual const Options<GovernorTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, GovernorTypes) {
        return EmptyTargets<GovernorTypes>();
    }
    // Linux XP2 RVA 0x2c61430
    virtual const Options<YieldTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, YieldTypes) {
        return EmptyTargets<YieldTypes>();
    }
    // Linux XP2 RVA 0x2c61440
    virtual const Options<BuildingTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, BuildingTypes) {
        return EmptyTargets<BuildingTypes>();
    }
    // Linux XP2 RVA 0x2c61450
    virtual const Options<FeatureTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, FeatureTypes) {
        return EmptyTargets<FeatureTypes>();
    }
    // Linux XP2 RVA 0x2c61460
    virtual const Options<UnitOperationTypes>& GetPossibleResolutionTargetsFor(PlayerTypes, UnitOperationTypes) {
        return EmptyTargets<UnitOperationTypes>();
    }

    virtual void GetPossibleResolutionTargetHashesFor(const Manager&, PlayerTypes, std::vector<std::uint32_t>&) = 0;
    virtual void SetPossibleResolutionTargetsByHashFor(const Manager&, PlayerTypes, std::span<const std::uint32_t>) = 0;
    virtual void GetChosenTargetNames(std::array<std::string, 64>&) const = 0;
    virtual int GetChosenTargetIndices(Indices&, const Manager* = nullptr) const = 0;
    virtual std::uint32_t GetFinalTargetIndex() const = 0;

protected:
    virtual Serialization::OStream& Write(Serialization::OStream&) const = 0;
    virtual Serialization::IStream& Read(Serialization::IStream&) = 0;

    // Native shared_ptr owns the concrete type, never a raw base.
    ~ResolutionTarget() = default;

private:
    template<class T>
    void SubmitTargetFallback(const Manager&, PlayerTypes, Simulation::Congress::TargetKind, T);

    // Linux XP2 RVA 0x2c626f0
    // Linux XP2 RVA 0x2c61f60
    // Linux XP2 RVA 0x2c61fe0
    // Linux XP2 RVA 0x2c62060
    // Linux XP2 RVA 0x2c620e0
    // Linux XP2 RVA 0x2c62160
    // Linux XP2 RVA 0x2c621e0
    // Linux XP2 RVA 0x2c62260
    // Linux XP2 RVA 0x2c622e0
    // Linux XP2 RVA 0x2c62360
    // Linux XP2 RVA 0x2c623e0
    // Linux XP2 RVA 0x2c62460
    // Linux XP2 RVA 0x2c624e0
    // Linux XP2 RVA 0x2c62560
    // Linux XP2 RVA 0x2c625e0
    // Linux XP2 RVA 0x2c62660
    template<class T>
    static const Options<T>& EmptyTargets() {
        static const Options<T> empty{};
        return empty;
    }
};

} // namespace GameCore::Congress

namespace Simulation::Congress {

// Inputs to the optional stock expansion script processors. Hash sets represent
// matching database rows. Dynamic availability and policy checks run per voter.
struct StockValidation {
    bool diplomatic_victory = false;
    struct Resource {
        bool luxury;
        Int frequency, sea_frequency, map_count;
        Int power_provided = 0;
    };
    std::map<Hash, Resource> resources;
    std::vector<Hash> consumption_resources;
    std::set<Hash> trait_governors, wildcard_governments, space_projects, wmd_projects;
    std::map<Hash, Int> district_civic_era, district_tech_era;
    std::map<Hash, Int> offensive_spy_probabilities;
    std::function<bool(Int player, Hash policy)> unlocked, obsolete;
    std::function<bool(Int index)> available_class;

    [[nodiscard]] std::vector<Hash> CanUseResolutions(const GameCore::Congress::Manager&, std::span<const Hash>) const;
    [[nodiscard]] std::optional<std::vector<Hash>> Validate(
        const GameCore::Congress::Manager&, const GameCore::Definition::Resolution&, Int player, const std::vector<Hash>&) const;
private:
    mutable std::map<std::string, std::vector<Hash>> cache;
};

}

namespace GameCore::Congress {

struct Resolution {
    Simulation::Congress::Int type;
    Simulation::Congress::Slots options{}, votes{};
    Simulation::Congress::Int winner = -1;
    std::shared_ptr<ResolutionTarget> target;
    Simulation::Congress::TargetKind definition_kind = Simulation::Congress::TargetKind::unspecified;

    Resolution();
    Resolution(const Resolution&);
    Resolution(Resolution&&) noexcept;
    // Linux XP2 RVA 0x2c50ec0
    Resolution& operator=(const Resolution&) = default;
    // Linux XP2 RVA 0x2c542a0
    Resolution& operator=(Resolution&&) noexcept = default;
    // Linux XP2 RVA 0x2c4f4c0
    ~Resolution() = default;
    explicit Resolution(Simulation::Congress::Int type, Simulation::Congress::TargetKind = Simulation::Congress::TargetKind::player);
    void InitializeTarget(Simulation::Congress::TargetKind kind = Simulation::Congress::TargetKind::unspecified);
    [[nodiscard]] Simulation::Congress::Int GetResolutionType() const;
    [[nodiscard]] bool MatchesType(Simulation::Congress::Int index) const;
    void GetResolutionTargets(Simulation::Congress::Int player, Simulation::Congress::TargetKind, std::vector<Simulation::Congress::Int>& result) const;
    void SubmitTargetAndOption(const Manager&, Simulation::Congress::Int player, Simulation::Congress::TargetKind, Simulation::Congress::Int value, Simulation::Congress::Int option);
    [[nodiscard]] Simulation::Congress::Int GetWinningPlayer() const;
    [[nodiscard]] const char* GetResolutionTypeString() const;
    [[nodiscard]] std::string GetTargetTypeString(const Manager&) const;
    [[nodiscard]] bool IsBiddingAllowed(Simulation::Congress::Hash segment) const;
    void Copy(const Resolution&);
    void Reset(bool inactive);
    [[nodiscard]] bool IsVotingAllowed(Simulation::Congress::Hash segment) const;
    [[nodiscard]] Simulation::Congress::Int GetPlayerVotes(Simulation::Congress::Int player) const;
    bool SetPlayerVotes(Simulation::Congress::Int player, Simulation::Congress::Int amount);
    [[nodiscard]] Simulation::Congress::Int GetTotalVotes() const;
    [[nodiscard]] Simulation::Congress::Int GetSelectedOption() const;
    [[nodiscard]] Simulation::Congress::Int GetSelectedOption(Simulation::Congress::Int player) const;
    [[nodiscard]] bool DidPlayerChooseWinningTarget(Simulation::Congress::Int player) const;
    void FindResolutionOptions(const Manager&, const GameCore::Definition::Resolution&);
    Simulation::Congress::Int CalculateWinningPlayer(const Manager&);

public:
    // XP2 declaration 0x280cdc0
    String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c56780
    void LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes);
    // XP2 declaration 0x2c56820
    void LogBids(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes);
    // XP2 declaration 0x2c568c0
    void LogOptionsChosen(GameCore::PlayerTypes player, int option, int target);
    template<class T>
    using PossibleResolutionVector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;

    template<class T>
    void GetResolutionTargets(GameCore::PlayerTypes player, PossibleResolutionVector<T>& output) const;
    // XP2 declaration 0x2c58440
    // DWARF: void GetResolutionTargetsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetResolutionTargetsForUI(GameCore::PlayerTypes player, std::vector<std::string> & output) const;
    // XP2 declaration 0x2c58460
    // DWARF: void GetChosenTargetsForUI(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    void GetChosenTargetsForUI(std::array<std::string, 64> & output) const;
};

// XP2 declaration 0x2c58420
// DWARF: void GetResolutionTargets<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::PlayerTypes player, GameCore::Congress::Resolution::PossibleResolutionVector<String::BasicT<String::BasicStringAlloc, ASCII> > & output) const;
template<> void Resolution::GetResolutionTargets<String::Basic>(GameCore::PlayerTypes player, PossibleResolutionVector<String::Basic>& output) const;

struct Policy {
    Simulation::Congress::Int target = -1, applied_turn = -1, passed = -1;
    Simulation::Congress::Slots votes{};

    Policy();
    virtual ~Policy() = default;
    [[nodiscard]] Simulation::Congress::Int GetTarget() const;
    [[nodiscard]] virtual Simulation::Congress::Int GetPolicyType() const;
    [[nodiscard]] virtual bool IsVotingAllowed(Simulation::Congress::Hash segment) const;
    [[nodiscard]] bool IsNew(Simulation::Congress::Int turn) const;
    [[nodiscard]] bool HasPlayerInteractedWith(Simulation::Congress::Int player, Simulation::Congress::Hash segment) const;
    [[nodiscard]] Simulation::Congress::Int GetPlayerVotes(Simulation::Congress::Int player) const;
    bool SetPlayerVotes(Simulation::Congress::Int player, Simulation::Congress::Int amount);

public:
    // XP2 declaration 0x2c4ff30
    static void Construct(const GameCore::Congress::Policy &);
    // XP2 declaration 0x2c50a50
    static void Construct(GameCore::Congress::Policy &&);
};

struct Discussion : Policy {
    Simulation::Congress::Int proposer = -1, type = -1;
    std::vector<Simulation::Congress::Int> choices{};

    Discussion();
    Discussion(const Discussion&);
    Discussion(Discussion&&) noexcept;
    Discussion& operator=(const Discussion&) = default;
    Discussion& operator=(Discussion&&) noexcept = default;
    Discussion(Simulation::Congress::Int target, Simulation::Congress::Int proposer);
    // Convenience for fixtures with a prepopulated ballot.
    Discussion(Simulation::Congress::Int target, Simulation::Congress::Int proposer, Simulation::Congress::Int type, std::vector<Simulation::Congress::Int> options = {},
               Simulation::Congress::Int applied = -1, Simulation::Congress::Int passed = -1);
    [[nodiscard]] Simulation::Congress::Int GetPolicyType() const override;
    [[nodiscard]] bool IsVotingAllowed(Simulation::Congress::Hash segment) const override;
    [[nodiscard]] Simulation::Congress::Int GetDiscussionType() const;
    [[nodiscard]] Simulation::Congress::Int GetRequestingPlayer() const;
    [[nodiscard]] bool IsDiscussionAvailable(Simulation::Congress::Int type) const;

public:
    // XP2 declaration 0x2c4e4d0
    void LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes);
    // XP2 declaration 0x2c4f630
    void Destruct();
    // XP2 declaration 0x2c4fec0
    void LogOptionsChosen(GameCore::Interfaces::ILogFile1 *, GameCore::PlayerTypes, int, int);
};

} // namespace GameCore::Congress

namespace Simulation::Congress {

struct DiscussionDefinition {
    Int id;
    Hash hash;
    Int emergency = -1;
};

}

namespace GameCore::Emergency {

struct Instance {
    Simulation::Congress::Int target = -1, type = -1;
    Simulation::Congress::Int start = -1, end = -1;
    bool complete = false, expired = false;
    std::vector<Simulation::Congress::Int> members{};
    std::optional<Simulation::Congress::Int> adjusted_duration{};
    std::optional<bool> hostile{};
    bool failed = false;
    std::vector<bool> examined{}, goals{};
    Simulation::Congress::Int data_type = -1;
    std::vector<Simulation::Congress::Hash> data{};
    Simulation::Congress::Slots scores{};
    std::vector<std::string> strings{};

    Instance();
    Instance(const Instance&);
    Instance& operator=(const Instance&) = default;
    Instance(Simulation::Congress::Int target, Simulation::Congress::Int type, Simulation::Congress::Int start = -1, Simulation::Congress::Int end = -1, bool complete = false,
              bool expired = false, std::vector<Simulation::Congress::Int> members = {}, std::optional<Simulation::Congress::Int> duration = {});
    [[nodiscard]] Simulation::Congress::Hash GetNumGoals() const;
    [[nodiscard]] std::span<const Simulation::Congress::Hash>::iterator GetDataEnd() const;
    [[nodiscard]] Simulation::Congress::Int GetTarget() const;
    [[nodiscard]] bool IsComplete() const;
    [[nodiscard]] Simulation::Congress::Int GetType() const;
    [[nodiscard]] std::vector<Simulation::Congress::Int>::const_iterator GetMemberPlayersEnd() const;
    [[nodiscard]] std::string GetStringData(Simulation::Congress::Hash index) const;
    [[nodiscard]] std::vector<Simulation::Congress::Int>::const_iterator GetMemberPlayers() const;
    [[nodiscard]] Simulation::Congress::Int GetStartingTurn() const;
    [[nodiscard]] bool IsExpired() const;
    [[nodiscard]] Simulation::Congress::Int GetEndingTurn() const;
    using ScoreEntry = std::pair<Simulation::Congress::Int, Simulation::Congress::Int>;
    [[nodiscard]] static bool HigherTopScore(ScoreEntry a, ScoreEntry b);
    [[nodiscard]] static bool HigherBottomScore(ScoreEntry a, ScoreEntry b);
    [[nodiscard]] std::span<const Simulation::Congress::Hash> GetData(Simulation::Congress::Int kind) const;
    [[nodiscard]] Simulation::Congress::Hash GetNumMembers() const;
    [[nodiscard]] bool ContainsPlayerID(Simulation::Congress::Int player) const;
    [[nodiscard]] bool HasPlayerExamined(Simulation::Congress::Int player) const;
    void SetPlayerExamined(Simulation::Congress::Int player, bool value);
    [[nodiscard]] bool IsGoalCompleted() const;
    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] Simulation::Congress::Int GetTurnsRemaining(Simulation::Congress::Int turn) const;
    [[nodiscard]] Simulation::Congress::Int GetPlayerScore(Simulation::Congress::Int player) const;
    [[nodiscard]] bool IsPlayerInFirstPlace(Simulation::Congress::Int player) const;
    [[nodiscard]] bool IsPlayerInTopScoreBracket(Simulation::Congress::Int player) const;
    [[nodiscard]] bool IsPlayerInBottomScoreBracket(Simulation::Congress::Int player) const;
    [[nodiscard]] Simulation::Congress::Int GetPlayerTier(Simulation::Congress::Int player) const;

public:
    std::vector<Simulation::Congress::Int>::const_iterator begin() const;
    std::vector<Simulation::Congress::Int>::const_iterator End() const;
    // XP2 declaration 0x272ecf0
    bool GetStatus(unsigned int uIndex) const;
    // XP2 declaration 0x2938ee0
    void Destruct();
    // XP2 declaration 0x2939c50
    GameCore::Emergency::Instance & Assign(const GameCore::Emergency::Instance &);
};

} // namespace GameCore::Emergency

namespace Simulation::Congress {

// Shared with the emergency manager. Expired entries retain their history
// when a new emergency starts for the same target and type.
struct EmergencyStore {
    std::list<GameCore::Emergency::Instance> entries{}, evaluating{};

    using Key = std::tuple<Int, Int, Int>;
    [[nodiscard]] const GameCore::Emergency::Instance* GetEmergency(Int target, Int type) const;
    [[nodiscard]] const GameCore::Emergency::Instance* GetEmergency(Int target, Int type, Int start) const;
    [[nodiscard]] const GameCore::Emergency::Instance* GetEmergency(Key key) const;
    GameCore::Emergency::Instance* EditEmergency(Int target, Int type);
    GameCore::Emergency::Instance* EditEmergency(Int target, Int type, Int start);
    GameCore::Emergency::Instance* EditEmergency(Key key);
    void EditPlayersEmergencies(std::vector<GameCore::Emergency::Instance*>& result, Int player);
    void GetPlayersEmergencies(std::vector<const GameCore::Emergency::Instance*>& result, Int player) const;
    [[nodiscard]] std::vector<const GameCore::Emergency::Instance*> GetPlayersEmergencies(Int player, Int type) const;
    [[nodiscard]] std::vector<const GameCore::Emergency::Instance*> GetPlayersCompletedEmergencies(Int player, Int type) const;
    void GetCurrentEmergencies(std::vector<const GameCore::Emergency::Instance*>& result, Int turn) const;
    void GetPendingEmergencies(std::vector<const GameCore::Emergency::Instance*>& result, Int turn) const;
    GameCore::Emergency::Instance& operator[](std::pair<Int, Int> key);
};

enum class Signal { regular_start, regular_ready, special_start, special_ready, special_event,
                    closed, notify_results, remove_effects, resolved, apply_resolution };

}

namespace GameCore::Congress {

struct Manager {
    Manager();
    static const Manager* Get(const Simulation::Components::Game&);
    [[nodiscard]] const GameCore::Definition::Resolution* At(Simulation::Congress::Hash index) const;
    [[nodiscard]] Simulation::Congress::Hash size() const;
    [[nodiscard]] Simulation::Congress::Hash GetCount() const;

    std::uint64_t archive_id = 0x55ffff;
    Simulation::Congress::Int accumulate_start_votes = 0, established_turns = 0;
    Simulation::Congress::Rules rules{};
    bool has_player_manager = true;
    std::map<Simulation::Congress::Int, GameCore::Player::Congress> players;
    std::vector<Simulation::Congress::Int> alive_majors;
    std::vector<Simulation::Congress::Minor> alive_influence;
    Simulation::Congress::Int average_last_co2 = 0;
    const GameCore::Game::Climate::Manager* climate = nullptr;
    const GameCore::Trade::Manager* routes = nullptr;
    const GameCore::Game::DiplomaticRelations* relations = nullptr;
    Simulation::Congress::Int favor_per_partner = 0;
    Simulation::Congress::Hash segment = 0;
    Simulation::Congress::Int current_turn = 0, chronology = 0, last_regular = -1, last_special = -1;
    std::vector<GameCore::Definition::Resolution> definitions;
    // Dense collection indices are positions in each ordered definition vector.
    std::map<Simulation::Congress::TargetKind, std::vector<Simulation::Congress::TargetDefinition>> target_definitions;
    std::vector<Simulation::Congress::Int> religions; // Live religion indices, in founding order.
    std::vector<Resolution> resolutions;
    std::vector<Resolution> resolutions_for_injection;
    std::map<Simulation::Congress::Int, Resolution> history;
    std::vector<Simulation::Congress::DiscussionDefinition> discussion_definitions;
    std::vector<Discussion> discussions;
    Simulation::Congress::EmergencyStore emergencies{};
    GameCore::Emergency::Manager* emergency_manager = nullptr; // Borrowed while the manager is attached.

    std::optional<Simulation::Congress::StockValidation> stock_validation{};
    // nullopt models a failed processor call. A successful empty result removes every entry.
    std::function<std::optional<std::vector<Simulation::Congress::Hash>>(const std::vector<Simulation::Congress::Hash>&)> validate_resolutions;
    std::function<std::optional<std::vector<Simulation::Congress::Hash>>(const GameCore::Definition::Resolution&, Simulation::Congress::Int player,
                                                  const std::vector<Simulation::Congress::Hash>&)> validate_targets;
    std::function<void(Simulation::Congress::Signal, Simulation::Congress::Int)> signal;
    std::function<void(Simulation::Congress::Int target, Simulation::Congress::Int type)> prepare_emergency;
    std::function<void(Simulation::Congress::Int player, Simulation::Congress::Int target, Simulation::Congress::Int type)> reject_emergency;
    std::function<void(const std::string& modifier, const char* key, const std::string& value,
                       bool)> attach_modifier;
    std::function<void()> destroy_congress_object;

    std::function<void(Simulation::Congress::Int player, Simulation::Congress::Hash event)> report{};
    std::function<void(Simulation::Congress::Int player, Simulation::Congress::Hash notification)> notify{};

    // Keep the manager and its world at stable addresses until Uninitialize.
    void Initialize(Simulation::World::Congress*);
    void Uninitialize();
    void Reset();
    [[nodiscard]] const Simulation::World::Congress* GetParent() const;
    [[nodiscard]] Simulation::World::Congress* EditParent();
    void OnPlayerTurnStarted(Simulation::Congress::Int player, const Simulation::World::Congress&);
    [[nodiscard]] Simulation::Congress::Int GetLastSpecialCongressTurn() const;
    [[nodiscard]] Simulation::Congress::Int CalculateSuzerainFavor(Simulation::Congress::Int player) const;
    [[nodiscard]] Simulation::Congress::Int CalculateGrievancesFavor(Simulation::Congress::Int player) const;
    [[nodiscard]] Simulation::Congress::Int CalculateCO2Favor(Simulation::Congress::Int player) const;
    [[nodiscard]] Simulation::Congress::Int CalculateOriginalCapitalFavor(Simulation::Congress::Int player) const;
    void StoreFavorEnteringCongress();
    [[nodiscard]] bool GetWorldCongressHasDiscussions() const;
    [[nodiscard]] bool CanCallSpecialSession(const Simulation::World::Congress&) const;
    [[nodiscard]] Simulation::Congress::Int GetLastCongressTurn() const;
    [[nodiscard]] Simulation::Congress::Int GetTurnsUntilNextNormalSession(const Simulation::World::Congress&) const;
    [[nodiscard]] bool IsInSession() const;
    void OnNewPhaseStarted(Simulation::Congress::Int previous, GameCore::Random& gameplay);
    void OnPhaseEnded();
    void FindDiscussionInjections(GameCore::Random&);
    void FindResolutionOptions();
    [[nodiscard]] Simulation::Congress::Hash GetTargetHash(Simulation::Congress::TargetKind, Simulation::Congress::Int value) const;
    [[nodiscard]] const GameCore::Definition::Resolution* FindResolutionDefinition(Simulation::Congress::Hash value) const;
    [[nodiscard]] Simulation::Congress::Int GetResolutionIndex(Simulation::Congress::Int value) const;
    [[nodiscard]] const Resolution* FindResolution(Simulation::Congress::Int type) const;
    [[nodiscard]] const Resolution* FindOldResolution(Simulation::Congress::Int type) const;
    [[nodiscard]] const char* GetResolutionTypeString(Simulation::Congress::Int type) const;
    bool GetActiveDiscussions(std::vector<const Discussion*>& result) const;
    void GetItemsFromLastSession(std::vector<const Discussion*>&, std::vector<Simulation::Congress::Int>&) const;
    void RemoveEffects();

    bool GetResolutionsToVoteOn(std::vector<Simulation::Congress::Int>& result, Simulation::Congress::Int player) const;
    bool GetResolutionsToDecideOn(std::vector<Simulation::Congress::Int>& result, Simulation::Congress::Int player) const;
    bool GetActiveResolutions(std::vector<Simulation::Congress::Int>& result) const;
    void GetPossibleResolutionTargets(Simulation::Congress::Int player, Simulation::Congress::Int resolution, Simulation::Congress::TargetKind, std::vector<Simulation::Congress::Int>& result) const;
    bool SubmitResolutionDecision(Simulation::Congress::Int player, Simulation::Congress::Int resolution, Simulation::Congress::TargetKind, Simulation::Congress::Int value, Simulation::Congress::Int option);
    bool SubmitResolutionDecisionFromUi(Simulation::Congress::Int player, Simulation::Congress::Int resolution, Simulation::Congress::TargetKind, Simulation::Congress::Int selection, Simulation::Congress::Int option);
    bool SubmitResolutionVotes(Simulation::Congress::Int player, Simulation::Congress::Int resolution, Simulation::Congress::Int votes);
    [[nodiscard]] Policy* EditPolicy(const Policy&);
    bool SubmitVotes(Simulation::Congress::Int player, const Policy&, Simulation::Congress::Int votes);
    bool SubmitDiscussionDecision(Simulation::Congress::Int player, Simulation::Congress::Int target, Simulation::Congress::Int discussion, const Simulation::World::Congress&);
    [[nodiscard]] const Discussion* FindDiscussion(Simulation::Congress::Int player, Simulation::Congress::Int target) const;
    [[nodiscard]] const GameCore::Emergency::Instance* DiscussionToEmergency(const Discussion&) const;
    [[nodiscard]] const GameCore::Emergency::Instance* DiscussionToEmergency(Simulation::Congress::Int type, Simulation::Congress::Int target) const;
    [[nodiscard]] GameCore::Emergency::Instance* EditDiscussionToEmergency(const Discussion&);
    void FilterDiscussionOptions();
    void FindDiscussionOptions(Simulation::Congress::Int player, Simulation::Congress::Int target, std::vector<Simulation::Congress::Hash>& result) const;
    bool GetDiscussionsToDecideOn(std::vector<Simulation::Congress::Hash>& types, std::vector<Simulation::Congress::Int>& targets,
                                  std::vector<Simulation::Congress::Hash>& reasons, Simulation::Congress::Int player, const Simulation::World::Congress&) const;
    bool GetDiscussionsToVoteOn(std::vector<const Discussion*>& result,
                                std::vector<Simulation::Congress::Hash>& reasons, Simulation::Congress::Int player) const;
    void GetDiscussionsToApplyThisTurn(std::vector<Discussion*>& result);
    void ApplyDiscussion(Discussion&);
    void ApplyResolution(const Resolution&);
    void RefundVotes(const Discussion&);
    void RefundVotes(const Resolution&);

private:
    Simulation::World::Congress* parent = nullptr;

public:
    // XP2 declaration 0x2c49d80
    static GameCore::Congress::Manager * CreateComponent();
    // XP2 declaration 0x2c4a260
    // XP2 declaration 0x2c4a310
    void Destruct();
    template<class T>
    void GetPossibleResolutionTargets(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>& output) const;
    template<class T>
    void GetPossibleResolutionTargetsForUI(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>& output) const;
};

// XP2 declaration 0x2c4d580
// DWARF: void GetPossibleResolutionTargets<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
template<> void Manager::GetPossibleResolutionTargets<String::Basic>(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const;
// XP2 declaration 0x2c4d630
// DWARF: void GetPossibleResolutionTargetsForUI<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
template<> void Manager::GetPossibleResolutionTargetsForUI<String::Basic>(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, ::Types::Vector<String::Basic, ::Types::LinearAlloc::Default<1, 0>>& output) const;

} // namespace GameCore::Congress

namespace Simulation::Congress {

Int RemoveAtRandom(std::vector<Int>& pool, GameCore::Random& gameplay);

} // namespace Simulation::Congress
