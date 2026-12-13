#pragma once

#include "c6/growth.hpp"
#include "c6/random.hpp"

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

namespace c6::stats { struct Stats; }
namespace c6::world { struct Congress; }
namespace c6::civics { struct PlayerCulture; }
namespace c6::climate { struct Manager; }
namespace c6::policies { struct PlayerPolicies; }
namespace c6::tourism { struct Player; }
namespace c6::trade { struct Manager; }
namespace c6::emergency { struct Manager; }
namespace c6::diplomacy { struct DiplomaticRelations; }
namespace c6::influence { struct EnvoyPlayer; }
namespace c6::trade_operations { struct BonusFavor; }

namespace c6::congress {

using Int = std::int32_t;
using Hash = std::uint32_t;
using Slots = std::array<Int, 64>;
struct Manager;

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

struct Refund { Int resolution, option, percent; };
struct City { bool original_capital; Int original_owner; bool original_major; };
struct Minor { Int suzerain, bonus; };

// Envoy and route orders own two of the per-bonus tables in this model.
struct BonusTables {
    influence::EnvoyPlayer& envoys;
    trade_operations::BonusFavor& routes;
    Hash minor_bonus_count, government_slot_count;
};

struct Player {
    Int id = -1;
    Int favor = 0, favor_earned = 0, entering_favor = 0;
    Int victory_points_q8 = 0, reported_points = 0;
    Int extra_favor = 0, suzerain_multiplier = 0;
    std::map<Int, Int> bonus_percent, slot_favor;
    std::vector<Refund> refunds;

    // Outputs of other player components, in whole units.
    Int tourism = 0, policies = 0, buildings = 0;
    Int trade = 0, alliances = 0, delegation = 0, embassy = 0;
    Int government = -1, government_favor = 0;
    bool anarchy = false;
    std::map<Int, Int> slot_counts, grievances_from;
    std::set<Int> met;
    std::vector<City> cities;
    Int this_co2 = 0, last_co2 = 0;
    std::function<void(Int player, Int delta)> notify_points;
    std::function<void(Int player, Int delta, Int reason)> favor_changed;

    // When bound, these components supply the current value at each favor query.
    const civics::PlayerCulture* culture = nullptr;
    const tourism::Player* visitor_stats = nullptr;
    const policies::PlayerPolicies* current_policies = nullptr;
    Int building_count = 0;

    Hash archive_id = UINT32_MAX;
    Int alliance_multiplier = 0, emergency_member = 0, emergency_target = 0, bid_cost_modifier = 0;
    std::vector<Int> trade_route_modifier{};
    bool wants_meeting = false;
    Int last_considered = -1, completed_turn = -1;
    std::function<void(Hash)> report{};

    stats::Stats* statistics = nullptr; // Borrowed, backed by this player.

    void Initialize(Int owner, bool participant, BonusTables);
    void Uninitialize();
    void Reset(BonusTables);
    void ChangeWantsCongressToMeet(bool value);
    void SetLastTurnConsideredCongress(Int turn);
    [[nodiscard]] Int GetLastTurnConsideredCongress() const;
    void SetCongressCompletedTurn(Int turn);
    [[nodiscard]] Int GetCongressCompletedTurn() const;
    [[nodiscard]] Int GetDiplomaticFavorEnteringCongress() const;
    void ChangeBidCostModifier(Int amount);
    void ChangeExtraFavorPerTurn(Int amount);
    [[nodiscard]] Int GetExtraFavorPerTurn() const;
    void ChangeAllianceFavorMultiplier(Int amount);
    [[nodiscard]] Int GetAllianceFavorMultiplier() const;
    void ChangeSuzerainFavorMultiplier(Int amount);
    [[nodiscard]] Int GetSuzerainFavorMultiplier() const;
    void ChangeSuzerainFavorByBonusType(Int bonus, Int amount);
    [[nodiscard]] Int GetSuzerainFavorByBonusType(Int bonus) const;
    void ChangeSendTradeRouteByBonusTypeModifier(Int bonus, Int amount);
    [[nodiscard]] Int GetSendTradeRouteByBonusTypeModifier(Int bonus) const;
    void ChangeFavorFromGovernmentSlots(Int amount, Int slot);
    [[nodiscard]] Int GetFavorFromGovernmentSlots(Int slot) const;
    void ChangeEmergencyMemberFavorModifier(Int amount);
    [[nodiscard]] Int GetEmergencyMemberFavorModifier() const;
    void ChangeEmergencyTargetFavorModifier(Int amount);
    [[nodiscard]] Int GetEmergencyTargetFavorModifier() const;
    void DoTurn();
    [[nodiscard]] Favor GetDiplomaticFavorPerTurn(const Manager&, bool detailed) const;
    void ChangeDiplomaticFavor(Int amount, Int reason);
    void StoreDiplomaticFavorEnteringCongress();
    [[nodiscard]] Int GetResolutionEffectRefundPercent(Int resolution, Int option) const;
    void ChangeResolutionEffectRefundPercent(Int resolution, Int option, Int amount);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::Congress
public:
    // XP2 declaration 0x2a65990  stock game-access
    static const GameCore::Player::Congress & Get(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a659c0  stock game-access
    static const GameCore::Player::Congress & Get(const GameCore::Player::IInstance * pkPlayer);
    // XP2 declaration 0x2a659e0
    static const GameCore::Player::Congress & Get(const GameCore::Player::IInstance & kPlayer);
    // XP2 declaration 0x2a65a00  stock game-access
    static GameCore::Player::Congress & Edit(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a65a30  stock game-access
    static GameCore::Player::Congress & Edit(GameCore::Player::IInstance * pkPlayer);
    // XP2 declaration 0x2a65a50
    static GameCore::Player::Congress & Edit(GameCore::Player::IInstance & kPlayer);
    // XP2 declaration 0x2a65a70
    static void Register(const char * pszComponentID, GameCore::Player::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a65ae0
    static GameCore::Player::Congress * Create();
    // XP2 declaration 0x2a65b50
    Player();
    // XP2 declaration 0x2a66320
    // XP2 declaration 0x2a66430
    virtual ~Player();  // virtual slot 0
    // No separate body
    int GetLifetimeDiplomaticFavor() const;
    // No separate body
    int GetBidCostModifier() const;
    // No separate body
    bool GetWantsCongressToMeet() const;
    // XP2 declaration 0x2a66f70
    AutoVariableString toString() const;
#endif // XP2 scaffold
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

struct ResolutionDefinition {
    Int id;
    Hash hash;
    bool injection = false;
    std::optional<Int> earliest{}, latest{}; // Resolved chronology indices.
    std::string validator{};
    TargetKind kind = TargetKind::player;
    std::vector<ResolutionEffect> effects{};
    std::string type{};

    [[nodiscard]] Hash GetTargetKindHash() const;
    [[nodiscard]] Int GetCollectionIndex() const;

#if 0 // XP2 scaffold
// GameCore::Definition::Resolution
public:
    // XP2 declaration 0x226b060
    ResolutionDefinition();
    // XP2 declaration 0x227f9e0
    // XP2 declaration 0x227fa80
    virtual ~ResolutionDefinition();  // virtual slot 0
    // No separate body
    ResolutionDefinition(const GameCore::Definition::Resolution &);
    // No separate body
    ResolutionDefinition(GameCore::Definition::Resolution &&);
    // No separate body
    GameCore::Definition::Resolution & operator=(const GameCore::Definition::Resolution &);
    // No separate body
    GameCore::Definition::Resolution & operator=(GameCore::Definition::Resolution &&);
    // XP2 declaration 0x210e420
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226b1e0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22fc1a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x203c670  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231dd20  stock catalog-id
    const char * GetTypeName() const;
    // No separate body
    const char * GetAILuaTargetChooser() const;
    // XP2 declaration 0x2214980
    void SetAILuaTargetChooser(const char * aILuaTargetChooser);
    // No separate body
    const char * GetAITargetChooser() const;
    // XP2 declaration 0x2037af0
    uint32 GetAITargetChooserHash() const;
    // XP2 declaration 0x22149e0
    void SetAITargetChooser(const char * aITargetChooser);
    // XP2 declaration 0x2c4f1e0  stock definition
    const char * GetEarliestEra() const;
    // XP2 declaration 0x2c4f210  stock definition
    uint32 GetEarliestEraHash() const;
    // XP2 declaration 0x2214a60
    void SetEarliestEra(const char * earliestEra);
    // XP2 declaration 0x280cd60
    const char * GetEffect1Description() const;
    // XP2 declaration 0x2214ae0
    void SetEffect1Description(const char * effect1Description);
    // XP2 declaration 0x280cd90
    const char * GetEffect2Description() const;
    // XP2 declaration 0x2214b40
    void SetEffect2Description(const char * effect2Description);
    // XP2 declaration 0x2c4f380  stock definition
    bool IsInjectionOnly() const;
    // XP2 declaration 0x226b1f0
    void SetIsInjectionOnly(bool injectionOnly);
    // XP2 declaration 0x2c4f220  stock definition
    const char * GetLatestEra() const;
    // XP2 declaration 0x2c4f250  stock definition
    uint32 GetLatestEraHash() const;
    // XP2 declaration 0x2214bb0
    void SetLatestEra(const char * latestEra);
    // XP2 declaration 0x295e110
    const char * GetName() const;
    // XP2 declaration 0x2214c30
    void SetName(const char * name);
    // XP2 declaration 0x2104310  stock definition
    const char * GetResolutionType() const;
    // XP2 declaration 0x280cd30
    uint32 GetResolutionTypeHash() const;
    // XP2 declaration 0x2214c50
    void SetResolutionType(const char * resolutionType);
    // No separate body
    const char * GetTargetKind() const;
    // XP2 declaration 0x2214c90
    void SetTargetKind(const char * targetKind);
    // XP2 declaration 0x2c5f5f0  stock definition
    const char * GetValidationLua() const;
    // XP2 declaration 0x2214cd0
    void SetValidationLua(const char * validationLua);
    // No separate body
    const GameCore::Definition::CongressAiChangeReferenceCollection & GetAiChangeCollectionReference() const;
    // XP2 declaration 0x231f4e0
    void SetAiChangeCollectionReference(GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
    // XP2 declaration 0x242c460  stock definition
    const GameCore::Definition::ResolutionEffectReferenceCollection & GetEffects() const;
    // XP2 declaration 0x231f7d0
    void SetEffects(GameCore::Definition::ResolutionEffectReferenceCollection && effects);
    // XP2 declaration 0x231dcf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
};

[[nodiscard]] Hash GetTargetTypeHash(std::span<const TargetDefinition>, Hash value);
[[nodiscard]] Int GetResolutionTypeIndex(std::span<const ResolutionDefinition>, Hash value);

// All 16 native implementations have the same per-player storage. The kind
// selects the collection and the modifier argument used by the virtual methods.
struct ResolutionTarget {
    TargetKind kind;
    std::array<std::vector<Int>, 64> possible{};
    Slots chosen{};
    Int final_target = 0;

    void FindResolutionOptions(const Manager&);
    [[nodiscard]] const std::vector<Int>& GetPossibleResolutionTargetsFor(Int player) const;
    void GetPossibleResolutionTargetHashesFor(const Manager&, Int player, std::vector<Hash>&) const;
    void SetPossibleResolutionTargetsByHashFor(const Manager&, Int player, std::span<const Hash>);
    void SubmitTarget(Int player, Int index);
    // The requested overload can differ from the live target's concrete kind.
    void SubmitTarget(const Manager&, Int player, TargetKind requested, Int value);
    [[nodiscard]] const std::vector<Int>& GetPossibleResolutionTargetsFor(
        Int player, TargetKind requested) const;
    void SubmitTargetFallback(Int player, TargetKind, Hash value);
    [[nodiscard]] const std::vector<Int>& EmptyTargets(TargetKind) const;
    void SetPlayerChoiceToDefault(Int player);
    void SetFinalTarget(Hash index);
    [[nodiscard]] Hash GetFinalTargetIndex() const;
    [[nodiscard]] Hash GetChosenTargetIndices(const Manager&, Slots&) const;
    [[nodiscard]] const char* GetResolutionTypeString() const;
    [[nodiscard]] std::string GetTargetTypeString(const Manager&) const;

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionBuildingTarget
public:
    // XP2 declaration 0x2c5f560
    ResolutionTarget();
    // XP2 declaration 0x2c63aa0
    ~ResolutionTarget();
    // XP2 declaration 0x2c5de80
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c5dfe0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c5e0a0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c5e310
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c5e430
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c5e490
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionDistrictTarget
public:
    // XP2 declaration 0x2c5f3b0
    ResolutionTarget();
    // XP2 declaration 0x2c62f60
    ~ResolutionTarget();
    // XP2 declaration 0x2c5a010
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c5a170
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c5a230
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c5a4a0
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c5a5c0
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c5a620
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionFeatureTarget
public:
    // XP2 declaration 0x2c5f590
    ResolutionTarget();
    // XP2 declaration 0x2c63be0
    ~ResolutionTarget();
    // XP2 declaration 0x2c5e570
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c5e6d0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c5e790
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c5ea00
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c5eb20
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c5eb80
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGovernmentTarget
public:
    // XP2 declaration 0x2c5f410
    ResolutionTarget();
    // XP2 declaration 0x2c631e0
    ~ResolutionTarget();
    // XP2 declaration 0x2c5adf0
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c5af50
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c5b010
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c5b280
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c5b3a0
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c5b400
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGovernorTarget
public:
    // XP2 declaration 0x2c5f500
    ResolutionTarget();
    // XP2 declaration 0x2c63820
    ~ResolutionTarget();
    // XP2 declaration 0x2c5d0a0
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c5d200
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c5d2c0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c5d530
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c5d650
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c5d6b0
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGreatPersonClassTarget
public:
    // XP2 declaration 0x2c5f4a0
    ResolutionTarget();
    // XP2 declaration 0x2c635a0
    ~ResolutionTarget();
    // XP2 declaration 0x2c5c2c0
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c5c420
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c5c4e0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c5c750
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c5c870
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c5c8d0
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGreatWorkObjectTarget
public:
    // XP2 declaration 0x2c5f470
    ResolutionTarget();
    // XP2 declaration 0x2c63460
    ~ResolutionTarget();
    // XP2 declaration 0x2c5bbd0
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c5bd30
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c5bdf0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c5c060
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c5c180
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c5c1e0
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionMinorCivBonusTarget
public:
    // XP2 declaration 0x2c5f4d0
    ResolutionTarget();
    // XP2 declaration 0x2c636e0
    ~ResolutionTarget();
    // XP2 declaration 0x2c5c9b0
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c5cb10
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c5cbd0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c5ce40
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c5cf60
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c5cfc0
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionPlayerTarget
public:
    // XP2 declaration 0x2c5f2f0
    ResolutionTarget();
    // XP2 declaration 0x2c62a60
    ~ResolutionTarget();
    // XP2 declaration 0x2c584f0
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c58620
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c586e0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c58910
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c58a60
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c58ac0
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionPolicyTarget
public:
    // XP2 declaration 0x2c5f3e0
    ResolutionTarget();
    // XP2 declaration 0x2c630a0
    ~ResolutionTarget();
    // XP2 declaration 0x2c5a700
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c5a860
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c5a920
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c5ab90
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c5acb0
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c5ad10
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionProjectTarget
public:
    // XP2 declaration 0x2c5f440
    ResolutionTarget();
    // XP2 declaration 0x2c63320
    ~ResolutionTarget();
    // XP2 declaration 0x2c5b4e0
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c5b640
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c5b700
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c5b970
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c5ba90
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c5baf0
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionReligionTarget
public:
    // XP2 declaration 0x2c5f320
    ResolutionTarget();
    // XP2 declaration 0x2c62ba0
    ~ResolutionTarget();
    // XP2 declaration 0x2c58b80
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c58ca0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c58d60
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c58fd0
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c59130
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c59190
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionResourceTarget
public:
    // XP2 declaration 0x2c5f350
    ResolutionTarget();
    // XP2 declaration 0x2c62ce0
    ~ResolutionTarget();
    // XP2 declaration 0x2c59250
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c593b0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c59470
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c596e0
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c59800
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c59860
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionTarget
public:
    // XP2 declaration 0x2c61860
    ResolutionTarget();
    // No separate body
    virtual const char * GetResolutionTypeString() const = 0;  // virtual slot 0
    // No separate body
    virtual String::Basic GetTargetTypeString() const = 0;  // virtual slot 1
    // No separate body
    virtual String::Basic GetTargetStringForUI() const = 0;  // virtual slot 2
    // No separate body
    virtual void FindResolutionOptions() = 0;  // virtual slot 3
    // No separate body
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > &) const = 0;  // virtual slot 4
    // No separate body
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > &) const = 0;  // virtual slot 5
    // No separate body
    virtual void SetFinalTarget(uint) = 0;  // virtual slot 22
    // No separate body
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes) = 0;  // virtual slot 23
    // No separate body
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > &) = 0;  // virtual slot 40
    // No separate body
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes, const Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > &) = 0;  // virtual slot 41
    // No separate body
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> &) const = 0;  // virtual slot 42
    // No separate body
    virtual int GetChosenTargetIndices(Types::StaticArray<unsigned int, 64> &) const = 0;  // virtual slot 43
    // No separate body
    virtual uint GetFinalTargetIndex() const = 0;  // virtual slot 44
protected:
    // No separate body
    virtual Serialization::OStream & Write(Serialization::OStream &) const = 0;  // virtual slot 45
    // No separate body
    virtual Serialization::IStream & Read(Serialization::IStream &) = 0;  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionUnitOperationTarget
public:
    // XP2 declaration 0x2c5f5c0
    ResolutionTarget();
    // XP2 declaration 0x2c63d20
    ~ResolutionTarget();
    // XP2 declaration 0x2c5ec60
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c5edc0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c5ee80
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c5f0f0
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c5f210
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c5f270
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionUnitPromotionTarget
public:
    // XP2 declaration 0x2c5f380
    ResolutionTarget();
    // XP2 declaration 0x2c62e20
    ~ResolutionTarget();
    // XP2 declaration 0x2c59920
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c59a80
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c59b40
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c59db0
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c59ed0
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c59f30
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionYieldTarget
public:
    // XP2 declaration 0x2c5f530
    ResolutionTarget();
    // XP2 declaration 0x2c63960
    ~ResolutionTarget();
    // XP2 declaration 0x2c5d790
    virtual String::Basic GetTargetStringForUI() const;  // virtual slot 2
    // XP2 declaration 0x2c5d8f0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 4
    // XP2 declaration 0x2c5d9b0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;  // virtual slot 5
    // XP2 declaration 0x2c5dc20
    virtual void GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;  // virtual slot 42
protected:
    // XP2 declaration 0x2c5dd40
    virtual Serialization::OStream & Write(Serialization::OStream & saveTo) const;  // virtual slot 45
    // XP2 declaration 0x2c5dda0
    virtual Serialization::IStream & Read(Serialization::IStream & loadFrom);  // virtual slot 46
#endif // XP2 scaffold
};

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

    [[nodiscard]] std::vector<Hash> CanUseResolutions(const Manager&, std::span<const Hash>) const;
    [[nodiscard]] std::optional<std::vector<Hash>> Validate(
        const Manager&, const ResolutionDefinition&, Int player, const std::vector<Hash>&) const;
private:
    mutable std::map<std::string, std::vector<Hash>> cache;
};

struct Resolution {
    Int type, winner = -1;
    Slots options{}, votes{};
    std::shared_ptr<ResolutionTarget> target;
    TargetKind definition_kind = TargetKind::unspecified;

    Resolution();
    explicit Resolution(Int type, TargetKind = TargetKind::player);
    void InitializeTarget(TargetKind kind = TargetKind::unspecified);
    [[nodiscard]] Int GetResolutionType() const;
    [[nodiscard]] bool MatchesType(Int index) const;
    void GetResolutionTargets(Int player, TargetKind, std::vector<Int>& result) const;
    void SubmitTargetAndOption(const Manager&, Int player, TargetKind, Int value, Int option);
    [[nodiscard]] Int GetWinningPlayer() const;
    [[nodiscard]] const char* GetResolutionTypeString() const;
    [[nodiscard]] std::string GetTargetTypeString(const Manager&) const;
    [[nodiscard]] bool IsBiddingAllowed(Hash segment) const;
    void Copy(const Resolution&);
    void Reset(bool inactive);
    [[nodiscard]] bool IsVotingAllowed(Hash segment) const;
    [[nodiscard]] Int GetPlayerVotes(Int player) const;
    bool SetPlayerVotes(Int player, Int amount);
    [[nodiscard]] Int GetTotalVotes() const;
    [[nodiscard]] Int GetSelectedOption() const;
    [[nodiscard]] Int GetSelectedOption(Int player) const;
    [[nodiscard]] bool DidPlayerChooseWinningTarget(Int player) const;
    void FindResolutionOptions(const Manager&, const ResolutionDefinition&);
    Int CalculateWinningPlayer(const Manager&);

#if 0 // XP2 scaffold
// GameCore::Congress::Resolution
public:
    // XP2 declaration 0x2c4f4c0
    ~Resolution();
    // XP2 declaration 0x2c50470  stock constructor
    Resolution(const GameCore::Congress::Resolution &);
    // XP2 declaration 0x2c50530  stock constructor
    Resolution(GameCore::Congress::Resolution &&);
    // XP2 declaration 0x2c50ec0
    GameCore::Congress::Resolution & operator=(const GameCore::Congress::Resolution &);
    // XP2 declaration 0x2c542a0
    GameCore::Congress::Resolution & operator=(GameCore::Congress::Resolution &&);
    // XP2 declaration 0x2c56780
    void LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes);
    // XP2 declaration 0x2c56820
    void LogBids(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes);
    // XP2 declaration 0x2c568c0
    void LogOptionsChosen(GameCore::PlayerTypes player, int option, int target);
    // XP2 declaration 0x280cdc0
    String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c58440
    void GetResolutionTargetsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c58460
    void GetChosenTargetsForUI(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const;
    // XP2 declaration 0x2c58420
    void GetResolutionTargets<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::PlayerTypes player, c6::congress::Resolution::PossibleResolutionVector<String::BasicT<String::BasicStringAlloc, ASCII> > & output) const;
#endif // XP2 scaffold
};

struct Policy {
    Int target = -1, applied_turn = -1, passed = -1;
    Slots votes{};

    Policy();
    virtual ~Policy() = default;
    [[nodiscard]] Int GetTarget() const;
    [[nodiscard]] virtual Int GetPolicyType() const;
    [[nodiscard]] virtual bool IsVotingAllowed(Hash segment) const;
    [[nodiscard]] bool IsNew(Int turn) const;
    [[nodiscard]] bool HasPlayerInteractedWith(Int player, Hash segment) const;
    [[nodiscard]] Int GetPlayerVotes(Int player) const;
    bool SetPlayerVotes(Int player, Int amount);

#if 0 // XP2 scaffold
// GameCore::Congress::Policy
public:
    // XP2 declaration 0x2c4ff30
    Policy(const GameCore::Congress::Policy &);
    // XP2 declaration 0x2c50a50
    Policy(GameCore::Congress::Policy &&);
    // No separate body
    virtual void LogVotes(GameCore::Interfaces::ILogFile1 *, GameCore::PlayerTypes, int) = 0;  // virtual slot 2
    // No separate body
    virtual void LogOptionsChosen(GameCore::Interfaces::ILogFile1 *, GameCore::PlayerTypes, int, int) = 0;  // virtual slot 3
#endif // XP2 scaffold
};

struct Discussion : Policy {
    Int proposer = -1, type = -1;
    std::vector<Int> choices{};

    Discussion();
    Discussion(Int target, Int proposer);
    // Convenience for fixtures with a prepopulated ballot.
    Discussion(Int target, Int proposer, Int type, std::vector<Int> options = {},
               Int applied = -1, Int passed = -1);
    [[nodiscard]] Int GetPolicyType() const override;
    [[nodiscard]] bool IsVotingAllowed(Hash segment) const override;
    [[nodiscard]] Int GetDiscussionType() const;
    [[nodiscard]] Int GetRequestingPlayer() const;
    [[nodiscard]] bool IsDiscussionAvailable(Int type) const;

#if 0 // XP2 scaffold
// GameCore::Congress::Discussion
public:
    // XP2 declaration 0x2c4f560  stock constructor
    Discussion(const GameCore::Congress::Discussion &);
    // XP2 declaration 0x2c4f630
    ~Discussion();
    // XP2 declaration 0x2c50970  stock constructor
    Discussion(GameCore::Congress::Discussion &&);
    // No separate body
    Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1, 0> > GetAvailableActions() const;
    // XP2 declaration 0x2c4e4d0
    virtual void LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes);  // virtual slot 2
    // XP2 declaration 0x2c4fec0
    virtual void LogOptionsChosen(GameCore::Interfaces::ILogFile1 *, GameCore::PlayerTypes, int, int);  // virtual slot 3
#endif // XP2 scaffold
};

struct DiscussionDefinition {
    Int id;
    Hash hash;
    Int emergency = -1;
};

struct Emergency {
    Int target = -1, type = -1;
    Int start = -1, end = -1;
    bool complete = false, expired = false;
    std::vector<Int> members{};
    std::optional<Int> adjusted_duration{};
    std::optional<bool> hostile{};
    bool failed = false;
    std::vector<bool> examined{}, goals{};
    Int data_type = -1;
    std::vector<Hash> data{};
    Slots scores{};
    std::vector<std::string> strings{};

    [[nodiscard]] std::span<const Hash>::iterator GetDataEnd() const;
    [[nodiscard]] Int GetTarget() const;
    [[nodiscard]] bool IsComplete() const;
    [[nodiscard]] Int GetType() const;
    [[nodiscard]] std::vector<Int>::const_iterator GetMemberPlayersEnd() const;
    [[nodiscard]] std::string GetStringData(Hash index) const;
    [[nodiscard]] std::vector<Int>::const_iterator GetMemberPlayers() const;
    [[nodiscard]] Int GetStartingTurn() const;
    [[nodiscard]] bool IsExpired() const;
    [[nodiscard]] Int GetEndingTurn() const;
    using ScoreEntry = std::pair<Int, Int>;
    [[nodiscard]] static bool HigherTopScore(ScoreEntry a, ScoreEntry b);
    [[nodiscard]] static bool HigherBottomScore(ScoreEntry a, ScoreEntry b);
    [[nodiscard]] std::span<const Hash> GetData(Int kind) const;
    [[nodiscard]] Hash GetNumMembers() const;
    [[nodiscard]] bool ContainsPlayerID(Int player) const;
    [[nodiscard]] bool HasPlayerExamined(Int player) const;
    void SetPlayerExamined(Int player, bool value);
    [[nodiscard]] bool IsGoalCompleted() const;
    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] Int GetTurnsRemaining(Int turn) const;
    [[nodiscard]] Int GetPlayerScore(Int player) const;
    [[nodiscard]] bool IsPlayerInFirstPlace(Int player) const;
    [[nodiscard]] bool IsPlayerInTopScoreBracket(Int player) const;
    [[nodiscard]] bool IsPlayerInBottomScoreBracket(Int player) const;
    [[nodiscard]] Int GetPlayerTier(Int player) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Emergency::Instance
public:
    // XP2 declaration 0x2938d80  stock constructor
    Emergency();
    // XP2 declaration 0x2938ee0
    ~Emergency();
    // XP2 declaration 0x2939c50
    GameCore::Emergency::Instance & operator=(const GameCore::Emergency::Instance &);
    // XP2 declaration 0x2939f20  stock constructor
    Emergency(const GameCore::Emergency::Instance &);
    // XP2 declaration 0x21d5ab0
    Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // XP2 declaration 0x21d5ac0
    Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // XP2 declaration 0x272ece0  stock game-access
    uint GetNumGoals() const;
    // XP2 declaration 0x272ecf0
    bool GetStatus(uint uIndex) const;
#endif // XP2 scaffold
};

// Shared with the emergency manager. Expired entries retain their history
// when a new emergency starts for the same target and type.
struct EmergencyStore {
    std::list<Emergency> entries{}, evaluating{};

    using Key = std::tuple<Int, Int, Int>;
    [[nodiscard]] const Emergency* GetEmergency(Int target, Int type) const;
    [[nodiscard]] const Emergency* GetEmergency(Int target, Int type, Int start) const;
    [[nodiscard]] const Emergency* GetEmergency(Key key) const;
    Emergency* EditEmergency(Int target, Int type);
    Emergency* EditEmergency(Int target, Int type, Int start);
    Emergency* EditEmergency(Key key);
    void EditPlayersEmergencies(std::vector<Emergency*>& result, Int player);
    void GetPlayersEmergencies(std::vector<const Emergency*>& result, Int player) const;
    [[nodiscard]] std::vector<const Emergency*> GetPlayersEmergencies(Int player, Int type) const;
    [[nodiscard]] std::vector<const Emergency*> GetPlayersCompletedEmergencies(Int player, Int type) const;
    void GetCurrentEmergencies(std::vector<const Emergency*>& result, Int turn) const;
    void GetPendingEmergencies(std::vector<const Emergency*>& result, Int turn) const;
    Emergency& operator[](std::pair<Int, Int> key);
};

enum class Signal { regular_start, regular_ready, special_start, special_ready, special_event,
                    closed, notify_results, remove_effects, resolved, apply_resolution };

struct Manager {
    Rules rules{};
    bool has_player_manager = true;
    std::map<Int, Player> players;
    std::vector<Int> alive_majors;
    std::vector<Minor> alive_influence;
    Int average_last_co2 = 0;
    const climate::Manager* climate = nullptr;
    const trade::Manager* routes = nullptr;
    const diplomacy::DiplomaticRelations* relations = nullptr;
    Int favor_per_partner = 0;
    Hash segment = 0;
    Int current_turn = 0, chronology = 0, last_regular = -1, last_special = -1;
    std::vector<ResolutionDefinition> definitions;
    // Dense collection indices are positions in each ordered definition vector.
    std::map<TargetKind, std::vector<TargetDefinition>> target_definitions;
    std::vector<Int> religions; // Live religion indices, in founding order.
    std::vector<Resolution> resolutions;
    std::vector<Resolution> resolutions_for_injection;
    std::map<Int, Resolution> history;
    std::vector<DiscussionDefinition> discussion_definitions;
    std::vector<Discussion> discussions;
    EmergencyStore emergencies{};
    emergency::Manager* emergency_manager = nullptr; // Borrowed while the manager is attached.

    std::optional<StockValidation> stock_validation{};
    // nullopt models a failed processor call. A successful empty result removes every entry.
    std::function<std::optional<std::vector<Hash>>(const std::vector<Hash>&)> validate_resolutions;
    std::function<std::optional<std::vector<Hash>>(const ResolutionDefinition&, Int player,
                                                  const std::vector<Hash>&)> validate_targets;
    std::function<void(Signal, Int)> signal;
    std::function<void(Int target, Int type)> prepare_emergency;
    std::function<void(Int player, Int target, Int type)> reject_emergency;
    std::function<void(Player&, Int)> change_victory_points;
    std::function<void(const std::string& modifier, const char* key, const std::string& value,
                       bool)> attach_modifier;
    std::function<void()> destroy_congress_object;

    std::function<void(Int player, Hash event)> report{};
    std::function<void(Int player, Hash notification)> notify{};

    // Keep the manager and its world at stable addresses until Uninitialize.
    void Initialize(world::Congress*);
    void Uninitialize();
    void Reset();
    [[nodiscard]] const world::Congress* GetParent() const;
    [[nodiscard]] world::Congress* EditParent();
    void OnPlayerTurnStarted(Int player, const world::Congress&);
    [[nodiscard]] Int GetLastSpecialCongressTurn() const;
    [[nodiscard]] Int CalculateSuzerainFavor(Int player) const;
    [[nodiscard]] Int CalculateGrievancesFavor(Int player) const;
    [[nodiscard]] Int CalculateCO2Favor(Int player) const;
    [[nodiscard]] Int CalculateOriginalCapitalFavor(Int player) const;
    void StoreFavorEnteringCongress();
    [[nodiscard]] bool GetWorldCongressHasDiscussions() const;
    [[nodiscard]] bool CanCallSpecialSession(const world::Congress&) const;
    [[nodiscard]] Int GetLastCongressTurn() const;
    [[nodiscard]] Int GetTurnsUntilNextNormalSession(const world::Congress&) const;
    [[nodiscard]] bool IsInSession() const;
    void OnNewPhaseStarted(Int previous, Random& gameplay);
    void OnPhaseEnded();
    void FindDiscussionInjections(Random&);
    void FindResolutionOptions();
    [[nodiscard]] Hash GetTargetHash(TargetKind, Int value) const;
    [[nodiscard]] const ResolutionDefinition* FindResolutionDefinition(Hash value) const;
    [[nodiscard]] Int GetResolutionIndex(Int value) const;
    [[nodiscard]] const Resolution* FindResolution(Int type) const;
    [[nodiscard]] const Resolution* FindOldResolution(Int type) const;
    [[nodiscard]] const char* GetResolutionTypeString(Int type) const;
    bool GetActiveDiscussions(std::vector<const Discussion*>& result) const;
    void GetItemsFromLastSession(std::vector<const Discussion*>&, std::vector<Int>&) const;
    void RemoveEffects();

    bool GetResolutionsToVoteOn(std::vector<Int>& result, Int player) const;
    bool GetResolutionsToDecideOn(std::vector<Int>& result, Int player) const;
    bool GetActiveResolutions(std::vector<Int>& result) const;
    void GetPossibleResolutionTargets(Int player, Int resolution, TargetKind, std::vector<Int>& result) const;
    bool SubmitResolutionDecision(Int player, Int resolution, TargetKind, Int value, Int option);
    bool SubmitResolutionDecisionFromUi(Int player, Int resolution, TargetKind, Int selection, Int option);
    bool SubmitResolutionVotes(Int player, Int resolution, Int votes);
    [[nodiscard]] Policy* EditPolicy(const Policy&);
    bool SubmitVotes(Int player, const Policy&, Int votes);
    bool SubmitDiscussionDecision(Int player, Int target, Int discussion, const world::Congress&);
    [[nodiscard]] const Discussion* FindDiscussion(Int player, Int target) const;
    [[nodiscard]] const Emergency* DiscussionToEmergency(const Discussion&) const;
    [[nodiscard]] const Emergency* DiscussionToEmergency(Int type, Int target) const;
    [[nodiscard]] Emergency* EditDiscussionToEmergency(const Discussion&);
    void FilterDiscussionOptions();
    void FindDiscussionOptions(Int player, Int target, std::vector<Hash>& result) const;
    bool GetDiscussionsToDecideOn(std::vector<Hash>& types, std::vector<Int>& targets,
                                  std::vector<Hash>& reasons, Int player, const world::Congress&) const;
    bool GetDiscussionsToVoteOn(std::vector<const Discussion*>& result,
                                std::vector<Hash>& reasons, Int player) const;
    void GetDiscussionsToApplyThisTurn(std::vector<Discussion*>& result);
    void ApplyDiscussion(Discussion&);
    void ApplyResolution(const Resolution&);
    void RefundVotes(const Discussion&);
    void RefundVotes(const Resolution&);

private:
    world::Congress* parent = nullptr;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Congress::Manager
public:
    // XP2 declaration 0x2c49cc0  stock game-access
    static const GameCore::Congress::Manager & Get();
    // XP2 declaration 0x2c49d80
    static GameCore::Congress::Manager * CreateComponent();
    // XP2 declaration 0x2c49df0  stock constructor
    Manager();
    // XP2 declaration 0x2c4a260
    // XP2 declaration 0x2c4a310
    virtual ~Manager();  // virtual slot 0
    // No separate body
    const int GetTurnsSinceEstablished() const;
    // XP2 declaration 0x2c4d580
    void GetPossibleResolutionTargets<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c4d630
    void GetPossibleResolutionTargetsForUI<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>
public:
    // XP2 declaration 0x22472f0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> &&);
    // XP2 declaration 0x2248230
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a4420
    void clear();
    // XP2 declaration 0x22fc170
    void reserve(uint32_t count);
    // XP2 declaration 0x22fc1b0
    void push_back(GameCore::Definition::Resolution * value);
    // XP2 declaration 0x231dcd0
    c6::congress::Manager::iterator begin();
    // XP2 declaration 0x203d630
    c6::congress::Manager::const_iterator begin() const;
    // No separate body
    c6::congress::Manager::const_iterator cbegin() const;
    // XP2 declaration 0x231dce0
    c6::congress::Manager::iterator end();
    // XP2 declaration 0x203d640
    c6::congress::Manager::const_iterator end() const;
    // No separate body
    c6::congress::Manager::const_iterator cend() const;
    // XP2 declaration 0x2036950  stock catalog-lookup
    const GameCore::Definition::Resolution * At(uint32_t index) const;
    // XP2 declaration 0x210e3d0
    const GameCore::Definition::Resolution * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::Resolution * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x2052700  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x203a8e0  stock catalog-lookup
    uint32_t GetCount() const;
#endif // XP2 scaffold
};

Int RemoveAtRandom(std::vector<Int>& pool, Random& gameplay);

} // namespace c6::congress

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::ResolutionTypes, 1> {
private:
    /* template argument T = GameCore::ResolutionTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2c4f370
    WeightedVector();
    // XP2 declaration 0x2c4f680
    ~WeightedVector();
    // No separate body
    const GameCore::ResolutionTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2c4f390
    unsigned int push_back(const GameCore::ResolutionTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2c4f3d0
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::ResolutionTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::ResolutionTypes ChooseAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::ResolutionTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::ResolutionTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2c547a0
    WeightedElement();
    // XP2 declaration 0x2c54920
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::ResolutionTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold
