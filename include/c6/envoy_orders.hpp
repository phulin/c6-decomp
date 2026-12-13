#pragma once

#include "c6/influence.hpp"
#include "c6/modifiers.hpp"

#include <array>
#include <map>
#include <vector>

namespace c6 { struct WorkerCityID; enum class ResourceOwnership : std::int32_t; }
namespace c6::initialization { struct Initializer; }
namespace c6::congress { struct Player; struct Minor; }
namespace c6::deals { struct Context; }
namespace c6::diplomacy { struct DiplomaticRelations; }
namespace c6::dismissal_commands { struct Player; struct State; }
namespace c6::found_city { struct World; struct Record; }
namespace c6::modifiers::collections { struct DiplomaticRoster; }
namespace c6::player_operations { struct Manager; }
namespace c6::policies { struct PlayerPolicies; }
namespace c6::religion { struct CityReligion; struct GameReligion; struct PlayerReligion; }
namespace c6::trade { struct Manager; }

namespace c6::influence {

enum class Kind { major, minor, barbarian, free_cities, other };

struct EnvoyPlayer {
    PlayerInfluence& influence;
    dismissal_commands::Player& levy; // Shared level, suzerain and levy counter.
    Kind kind;
    Id minor_bonus = none, capital_plot = none;
    std::array<Id, 64> received{}, virtual_tokens{}, modifier{}, maximum{}, open_borders{};
    std::bitset<64> blocked_from{};
    std::array<Id, 64> copy_luxuries{}, copy_strategics{};
    std::vector<Id> yield_per_given_token{}, yield_per_tributary{}, yield_modifier_per_tributary{}; // Q8
    Id suzerain_changes = 0, unique_bonus_disabled = 0, levy_discount_percent = 0;

    const policies::PlayerPolicies* policies = nullptr;
    congress::Player* congress = nullptr;
    congress::Minor* congress_minor = nullptr;
    std::vector<Id> favor_by_bonus{};
    religion::PlayerReligion* faith = nullptr;
    religion::CityReligion* capital = nullptr;
    Observer observe{};

    void Initialize(Id owner, std::uint32_t yield_count, const std::function<void()>& initialize_log = {});
    void Reset(std::uint32_t yield_count);
    void Uninitialize();
    [[nodiscard]] Id GetYieldPerGivenToken(Id yield) const;
    void SetYieldPerGivenToken(Id yield, Id value_q8);
    void ChangeYieldPerGivenToken(Id yield, Id delta_q8);
    [[nodiscard]] Id GetYieldPerTributary(Id yield) const;
    void SetYieldPerTributary(Id yield, Id value_q8);
    void ChangeYieldPerTributary(Id yield, Id delta_q8);
    [[nodiscard]] Id GetYieldModifierPerTributary(Id yield) const;
    void SetYieldModifierPerTributary(Id yield, Id value_q8);
    void ChangeYieldModifierPerTributary(Id yield, Id delta_q8);
    [[nodiscard]] Id GetSuzerainChangedCount() const;
    void ChangeSendInfluenceTokenFavorByBonusType(Id bonus, Id amount);
    [[nodiscard]] Id GetSendInfluenceTokenFavorByBonusType(Id bonus) const;
};

struct EnvoyMoment {
    std::uint32_t type;
    Id actor;
    Id city_state; // Moment data 0xd49dbf8f.
    Id previous = none; // Optional 0xa6fe45c4.
    bool operator==(const EnvoyMoment&) const = default;
};

struct EnvoySignals {
    std::function<void(Id sender, Id recipient, Id delta, Id old_suzerain, bool had_levy)> game{};
    std::function<void(Id sender, Id recipient, Id delta)> sent{};
    std::function<void(Id recipient, Id sender, Id delta)> received{};
    std::function<void(std::uint32_t event, Id recipient)> report{};
    std::function<void(Id sender, Id recipient, bool was_suzerain)> log{};
    std::function<void(std::uint32_t type, Id sender, Id recipient, Id amount)> first_meet{};
    std::function<void(Id owner, bool disabled)> unique_bonus{};
};

// One game. Supply valid player slots and the ordered live roster separately.
// All bindings, including the roster, must remain valid during synchronous calls.
struct EnvoyOrders final : EnvoyEffects {
    explicit EnvoyOrders(diplomacy::DiplomaticRelations& game) : relations(game) {}
    diplomacy::DiplomaticRelations& relations;
    std::map<Id, EnvoyPlayer> players{};
    std::vector<Id> alive{}, ever_alive{};
    Id free_first_meet = 0;
    bool game_present = true, uninitializing = false;
    // Current Era_XP1.LiberatedEnvoys. Missing game or era skips the award.
    std::function<std::optional<Id>()> liberated_envoys{};
    Id minimum = 3, turn = 0;
    dismissal_commands::State* levies = nullptr;
    deals::Context* deals = nullptr;
    std::span<const Id> resources{}; // Non-null definition indices, in collection order.
    trade::Manager* trade = nullptr;
    const religion::GameReligion* religions = nullptr;
    EnvoySignals signals{};
    std::function<void(Id from, Id to, bool)> make_peace{};
    std::function<void(Id from, Id to, std::uint32_t war, bool, bool, bool)> declare_war{};
    std::function<void(Id owner, Id target)> return_levied{};

    initialization::Initializer* game = nullptr;
    void BindGame(initialization::Initializer&);
    void Bind(player_operations::Manager&);
    void OnPlayersMet(Id owner, Id first, Id second);
    void OnTradeRouteStarted(Id owner, WorkerCityID from, WorkerCityID to);
    void OnWarDeclared(Id owner, Id first, Id second, std::uint32_t war);
    void OnPeaceDeclared(Id owner, Id first, Id second);
    void ClearAllTokensReceived(Id owner);
    void OnPlayerDestroyed(Id owner, Id destroyed);
    void OnCityLiberated(Id owner, Id liberator, const found_city::Record* city);
    void GrantPlayerSuzerainship(Id owner, Id sender);
    void RemoveNonSuzerainTokens(Id owner);
    [[nodiscard]] bool IsSuzerainUniqueBonusDisabled(Id owner) const;
    void ChangeSuzerainUniqueBonusDisabledCount(Id owner, Id delta);
    // Invoke from signals.game in the subscription order of the loaded game.
    void OnCityToken(found_city::World&, found_city::Record&, Id sender, Id recipient, Id delta) const;
    void OnHistoryToken(Id sender, Id recipient, Id previous, bool had_levy,
                        const std::function<void(EnvoyMoment)>& handle) const;
    [[nodiscard]] Recipient Target(Id recipient, Id sender) const;
    [[nodiscard]] Id GetSuzerain(Id recipient) const override;
    [[nodiscard]] Id GetCurrentGovernment(Id player) const override;
    [[nodiscard]] bool HasAnyRoute(Id sender, Id recipient) const override;
    [[nodiscard]] Id GetReligionInMajorityOfCities(Id player) const override;
    void LogTokenGiven(Id sender, Id recipient, bool was_suzerain) override;

    [[nodiscard]] Id GetVirtualTokensReceived(Id recipient, Id sender) const override;
    [[nodiscard]] Id GetTokensReceived(Id recipient, Id sender) const override;
    [[nodiscard]] Id GetMaxTokensReceived(Id recipient, Id sender) const;
    [[nodiscard]] Id GetMostTokensReceived(Id recipient) const;
    [[nodiscard]] Id GetTotalTokensReceived(Id recipient) const;
    [[nodiscard]] Id GetEnemyNonVirtualTokensReceived(Id recipient, Id sender) const;
    [[nodiscard]] Id CountTokensGivenToAnyPlayer(Id sender) const;
    [[nodiscard]] Id GetYieldFromGivenTokens(Id sender, Id yield) const;
    [[nodiscard]] Id GetYieldFromTributaries(Id sender, Id yield) const;
    [[nodiscard]] Id GetYieldModifierFromTributaries(Id sender, Id yield) const;
    [[nodiscard]] bool IsResourceStrategic(Id resource) const;
    [[nodiscard]] bool IsResourceLuxury(Id resource) const;
    void IncrementCopyStrategicsCount(Id owner, Id other);
    void DecrementCopyStrategicsCount(Id owner, Id other);
    [[nodiscard]] Id GetCopyStrategicsCount(Id owner, Id other) const;
    void IncrementCopyLuxuriesCount(Id owner, Id other);
    void DecrementCopyLuxuriesCount(Id owner, Id other);
    void OnPlayerResourcesChanged(Id owner, Id changed, Id resource, ResourceOwnership kind, Id delta);
    void IncrementOpenBordersCount(Id recipient, Id other);
    void DecrementOpenBordersCount(Id recipient, Id other);
    void UpdateSuzerain(Id recipient);
    void SetTokensReceived(Id recipient, Id sender, Id value);
    void ChangeTokensReceived(Id recipient, Id sender, Id delta) override;
    void SetVirtualTokensReceived(Id recipient, Id sender, Id value);
    void ChangeVirtualTokensReceived(Id recipient, Id sender, Id delta);
    void ChangeTokensReceivedModifier(Id recipient, Id sender, Id delta);
    void BlockInfluenceFrom(Id recipient, Id sender);
    void UnblockInfluenceFrom(Id recipient, Id sender);

private:
    [[nodiscard]] Id Tributaries(Id sender) const;
    [[nodiscard]] std::uint32_t ResourceClassHash(Id resource) const;
    void CopyLuxuries(Id owner, Id other, bool start);
    [[nodiscard]] Player Owner(Id) const;
    [[nodiscard]] bool FollowsConflict(Id owner, Id first, Id second) const;
    void Dispatch(Id recipient, Id sender, Id delta, Id previous, bool levy);
};

// The argument processor supplies resolved Amount (Q8), YieldType and player interface values.
struct AdjustInfluencePointsPerTurn {
    Id amount = 0;
    bool Initialize(std::optional<Id> amount_q8);
    bool Apply(EnvoyPlayer&) const;
    bool Remove(EnvoyPlayer&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustInfluencePointsPerTurn
public:
    // XP2 declaration 0x2431f00
    virtual ~AdjustInfluencePointsPerTurn();  // virtual slot 0
    // XP2 declaration 0x24910e0
    AdjustInfluencePointsPerTurn();
    // XP2 declaration 0x234db00
    static const char * GetTypeName();
    // XP2 declaration 0x234db10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDisableInfluence {
    bool disable = false;
    bool Initialize(std::optional<bool> value);
    bool Apply(EnvoyPlayer&) const;
    bool Remove(EnvoyPlayer&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDisableInfluence
public:
    // XP2 declaration 0x2435d80
    virtual ~AdjustDisableInfluence();  // virtual slot 0
    // XP2 declaration 0x2580e70
    AdjustDisableInfluence();
    // XP2 declaration 0x23a4730
    static const char * GetTypeName();
    // XP2 declaration 0x23a4740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerLevyDiscount {
    Id percent = 0;
    bool Initialize(Id percent_q8 = 0);
    bool Apply(EnvoyPlayer&) const;
    bool Remove(EnvoyPlayer&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerLevyDiscount
public:
    // XP2 declaration 0x24321d0
    virtual ~AdjustPlayerLevyDiscount();  // virtual slot 0
    // XP2 declaration 0x24982e0
    AdjustPlayerLevyDiscount();
    // XP2 declaration 0x234f340
    static const char * GetTypeName();
    // XP2 declaration 0x234f350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AlliancePlayersShareSuzerain {
    modifiers::Object owner{};
    bool Initialize(modifiers::Object);
    bool Apply(EnvoyOrders&, const modifiers::collections::DiplomaticRoster&) const;
    bool Remove(EnvoyOrders&, const modifiers::collections::DiplomaticRoster&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayersShareSuzerain
public:
    // XP2 declaration 0x259a430
    AlliancePlayersShareSuzerain();
    // No separate body
    AlliancePlayersShareSuzerain(const GameEffects::Effects::AlliancePlayersShareSuzerain &);
    // No separate body
    AlliancePlayersShareSuzerain(GameEffects::Effects::AlliancePlayersShareSuzerain &&);
    // No separate body
    GameEffects::Effects::AlliancePlayersShareSuzerain & operator=(const GameEffects::Effects::AlliancePlayersShareSuzerain &);
    // No separate body
    GameEffects::Effects::AlliancePlayersShareSuzerain & operator=(GameEffects::Effects::AlliancePlayersShareSuzerain &&);
    // XP2 declaration 0x2436930
    // XP2 declaration 0x2436960
    virtual ~AlliancePlayersShareSuzerain();  // virtual slot 0
    // XP2 declaration 0x23aabf0
    static const char * GetTypeName();
    // XP2 declaration 0x23aac00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerSuzerainBonusDisabled {
    bool Initialize();
    bool Apply(EnvoyOrders&, Id owner) const;
    bool Remove(EnvoyOrders&, Id owner) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled
public:
    // XP2 declaration 0x2438060
    virtual ~AdjustPlayerSuzerainBonusDisabled();  // virtual slot 0
    // XP2 declaration 0x26056e0
    AdjustPlayerSuzerainBonusDisabled();
    // XP2 declaration 0x23d5110
    static const char * GetTypeName();
    // XP2 declaration 0x23d5120
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerOpenBordersFromInfluence {
    Id other = none;
    bool Initialize(std::optional<Id> player);
    bool Apply(EnvoyOrders&, Id owner) const;
    bool Remove(EnvoyOrders&, Id owner) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence
public:
    // XP2 declaration 0x2432230
    virtual ~AdjustPlayerOpenBordersFromInfluence();  // virtual slot 0
    // XP2 declaration 0x2499300
    AdjustPlayerOpenBordersFromInfluence();
    // XP2 declaration 0x234f5e0
    static const char * GetTypeName();
    // XP2 declaration 0x234f5f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDuplicateFirstInfluenceToken {
    Id amount = 0;
    bool Initialize(std::optional<Id> amount_q8);
    bool Apply(PlayerInfluence&, const Player&) const;
    bool Remove(PlayerInfluence&, const Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDuplicateFirstInfluenceToken
public:
    // XP2 declaration 0x2431a60
    virtual ~AdjustDuplicateFirstInfluenceToken();  // virtual slot 0
    // XP2 declaration 0x2486450
    AdjustDuplicateFirstInfluenceToken();
    // XP2 declaration 0x234b200
    static const char * GetTypeName();
    // XP2 declaration 0x234b210
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTokenOnFirstMeeting {
    Id amount = 0;
    bool Initialize(std::optional<Id> amount_q8);
    bool Apply(PlayerInfluence&, const Player&) const;
    bool Remove(PlayerInfluence&, const Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting
public:
    // XP2 declaration 0x2432410
    virtual ~AdjustPlayerTokenOnFirstMeeting();  // virtual slot 0
    // XP2 declaration 0x249dac0
    AdjustPlayerTokenOnFirstMeeting();
    // XP2 declaration 0x2350ab0
    static const char * GetTypeName();
    // XP2 declaration 0x2350ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTokenOnTradeRouteStarted {
    Id amount = 0;
    bool Initialize(std::optional<Id> amount_q8);
    bool Apply(PlayerInfluence&, const Player&) const;
    bool Remove(PlayerInfluence&, const Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted
public:
    // XP2 declaration 0x2432430
    virtual ~AdjustPlayerTokenOnTradeRouteStarted();  // virtual slot 0
    // XP2 declaration 0x249e020
    AdjustPlayerTokenOnTradeRouteStarted();
    // XP2 declaration 0x2350bd0
    static const char * GetTypeName();
    // XP2 declaration 0x2350be0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDuplicateInfluenceTokenWhenRivalGovernment {
    Id amount = 0;
    bool Initialize(std::optional<Id> amount_q8);
    bool Apply(PlayerInfluence&, const Player&) const;
    bool Remove(PlayerInfluence&, const Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment
public:
    // XP2 declaration 0x2431a80
    virtual ~AdjustDuplicateInfluenceTokenWhenRivalGovernment();  // virtual slot 0
    // XP2 declaration 0x24869b0
    AdjustDuplicateInfluenceTokenWhenRivalGovernment();
    // XP2 declaration 0x234b320
    static const char * GetTypeName();
    // XP2 declaration 0x234b330
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDuplicateInfluenceTokenWhenTradeRouteTo {
    Id amount = 0;
    bool Initialize(std::optional<Id> amount_q8);
    bool Apply(PlayerInfluence&, const Player&) const;
    bool Remove(PlayerInfluence&, const Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo
public:
    // XP2 declaration 0x2431aa0
    virtual ~AdjustDuplicateInfluenceTokenWhenTradeRouteTo();  // virtual slot 0
    // XP2 declaration 0x2486f10
    AdjustDuplicateInfluenceTokenWhenTradeRouteTo();
    // XP2 declaration 0x234b400
    static const char * GetTypeName();
    // XP2 declaration 0x234b410
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDuplicateInfluenceTokenWhenSameReligion {
    Id amount = 0;
    bool Initialize(std::optional<Id> amount_q8);
    bool Apply(PlayerInfluence&, const Player&) const;
    bool Remove(PlayerInfluence&, const Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion
public:
    // XP2 declaration 0x2435e50
    virtual ~AdjustDuplicateInfluenceTokenWhenSameReligion();  // virtual slot 0
    // XP2 declaration 0x2582a10
    AdjustDuplicateInfluenceTokenWhenSameReligion();
    // XP2 declaration 0x23a4f60
    static const char * GetTypeName();
    // XP2 declaration 0x23a4f70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerYieldChangePerTributary {
    Id yield = 0, amount = 0;
    bool Initialize(std::optional<Id> definition, std::optional<Id> amount_q8);
    bool Apply(EnvoyPlayer&) const;
    bool Remove(EnvoyPlayer&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldChangePerTributary
public:
    // XP2 declaration 0x2432700
    virtual ~AdjustPlayerYieldChangePerTributary();  // virtual slot 0
    // XP2 declaration 0x24a5610
    AdjustPlayerYieldChangePerTributary();
    // XP2 declaration 0x23527f0
    static const char * GetTypeName();
    // XP2 declaration 0x2352800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerYieldChangePerUsedInfluenceToken {
    Id yield = 0, amount = 0;
    bool Initialize(std::optional<Id> definition, std::optional<Id> amount_q8);
    bool Apply(EnvoyPlayer&) const;
    bool Remove(EnvoyPlayer&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken
public:
    // XP2 declaration 0x2432720
    virtual ~AdjustPlayerYieldChangePerUsedInfluenceToken();  // virtual slot 0
    // XP2 declaration 0x24a5b70
    AdjustPlayerYieldChangePerUsedInfluenceToken();
    // XP2 declaration 0x2352970
    static const char * GetTypeName();
    // XP2 declaration 0x2352980
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerYieldModifierPerTributary {
    Id yield = 0, amount = 0;
    bool Initialize(std::optional<Id> definition, std::optional<Id> amount_q8);
    bool Apply(EnvoyPlayer&) const;
    bool Remove(EnvoyPlayer&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldModifierPerTributary
public:
    // XP2 declaration 0x2432760
    virtual ~AdjustPlayerYieldModifierPerTributary();  // virtual slot 0
    // XP2 declaration 0x24a6630
    AdjustPlayerYieldModifierPerTributary();
    // XP2 declaration 0x2352c70
    static const char * GetTypeName();
    // XP2 declaration 0x2352c80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::influence

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::Utility
namespace GameCore::Definition {
class Utility {
public:
    // XP2 declaration 0x21f10f0  stock definition
    static GameCore::BeliefClassTypes NameToBeliefClassType(int beliefClassName);
    // XP2 declaration 0x21f1230  stock definition
    static GameCore::CostProgressionModels NameToCostProgressionModel(int modelName);
    // XP2 declaration 0x21f13e0  stock definition
    static GameCore::GreatWorkSlotTypes NameToGreatWorkSlotType(int greatWorkSlotType);
    // XP2 declaration 0x21f14a0  stock definition
    static GameCore::GreatWorkObjectTypes NameToGreatWorkObjectType(int greatWorkObjectType);
    // XP2 declaration 0x21f16d0  stock definition
    static GameCore::DirectionTypes NameToDirectionType(int directionType);
    // XP2 declaration 0x21f1730  stock definition
    static const char * GreatPersonActionAttachmentTargetTypeToName(const GameCore::GreatPersonActionAttachmentTargetTypes attachmentTargetType);
    // XP2 declaration 0x21f1750  stock definition
    static bool IsResourceBonus(const GameCore::ResourceTypes resource);
    // XP2 declaration 0x21f1910  stock definition
    static bool IsResourceArtifact(const GameCore::ResourceTypes resource);
    // XP2 declaration 0x21f19a0
    static bool IsResourceLeyline(const GameCore::ResourceTypes resource);
};
}
#endif // XP2 scaffold
