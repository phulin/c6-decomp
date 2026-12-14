#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Player/Influence.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"

#include <array>
#include <map>
#include <vector>

namespace Simulation { struct WorkerCityID; enum class ResourceOwnership : std::int32_t; }
namespace Simulation::Initialization { struct Initializer; }
namespace GameCore::Player { struct Congress; }
namespace Simulation::Congress { struct Minor; }
namespace Simulation::Deals { struct Context; }
namespace GameCore::Game { struct DiplomaticRelations; }
namespace Simulation::DismissalCommands { struct Player; struct State; }
namespace GameCore::City {

struct Placement;

struct Instance;

} // namespace GameCore::City

namespace Simulation::Modifiers::Collections { struct DiplomaticRoster; }
namespace Simulation::PlayerOperations { struct Manager; }
namespace Simulation::Policies { struct PlayerPolicies; }
namespace GameCore::City { struct Religion; }
namespace GameCore::Game { struct Religion; }
namespace GameCore::Player { struct Religion; }
namespace GameCore::Trade { struct Manager; }

namespace Simulation::Influence {

enum class Kind { major, minor, barbarian, free_cities, other };

struct EnvoyPlayer {
    GameCore::Player::Influence& influence;
    DismissalCommands::Player& levy; // Shared level, suzerain and levy counter.
    Kind kind;
    Id minor_bonus = none, capital_plot = none;
    std::array<Id, 64> received{}, virtual_tokens{}, modifier{}, maximum{}, open_borders{};
    std::bitset<64> blocked_from{};
    std::array<Id, 64> copy_luxuries{}, copy_strategics{};
    std::vector<Id> yield_per_given_token{}, yield_per_tributary{}, yield_modifier_per_tributary{}; // Q8
    Id suzerain_changes = 0, unique_bonus_disabled = 0, levy_discount_percent = 0;

    const Policies::PlayerPolicies* policies = nullptr;
    GameCore::Player::Congress* congress = nullptr;
    Congress::Minor* congress_minor = nullptr;
    std::vector<Id> favor_by_bonus{};
    GameCore::Player::Religion* faith = nullptr;
    GameCore::City::Religion* capital = nullptr;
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
    explicit EnvoyOrders(GameCore::Game::DiplomaticRelations& game) : relations(game) {}
    GameCore::Game::DiplomaticRelations& relations;
    std::map<Id, EnvoyPlayer> players{};
    std::vector<Id> alive{}, ever_alive{};
    Id free_first_meet = 0;
    bool game_present = true, uninitializing = false;
    // Current Era_XP1.LiberatedEnvoys. Missing game or era skips the award.
    std::function<std::optional<Id>()> liberated_envoys{};
    Id minimum = 3, turn = 0;
    DismissalCommands::State* levies = nullptr;
    Deals::Context* deals = nullptr;
    std::span<const Id> resources{}; // Non-null definition indices, in collection order.
    GameCore::Trade::Manager* trade = nullptr;
    const GameCore::Game::Religion* religions = nullptr;
    EnvoySignals signals{};
    std::function<void(Id from, Id to, bool)> make_peace{};
    std::function<void(Id from, Id to, std::uint32_t war, bool, bool, bool)> declare_war{};
    std::function<void(Id owner, Id target)> return_levied{};

    Initialization::Initializer* game = nullptr;
    void BindGame(Initialization::Initializer&);
    void Bind(PlayerOperations::Manager&);
    void OnPlayersMet(Id owner, Id first, Id second);
    void OnTradeRouteStarted(Id owner, WorkerCityID from, WorkerCityID to);
    void OnWarDeclared(Id owner, Id first, Id second, std::uint32_t war);
    void OnPeaceDeclared(Id owner, Id first, Id second);
    void ClearAllTokensReceived(Id owner);
    void OnPlayerDestroyed(Id owner, Id destroyed);
    void OnCityLiberated(Id owner, Id liberator, const GameCore::City::Instance* city);
    void GrantPlayerSuzerainship(Id owner, Id sender);
    void RemoveNonSuzerainTokens(Id owner);
    [[nodiscard]] bool IsSuzerainUniqueBonusDisabled(Id owner) const;
    void ChangeSuzerainUniqueBonusDisabledCount(Id owner, Id delta);
    // Invoke from signals.game in the subscription order of the loaded game.
    void OnCityToken(GameCore::City::Placement&, GameCore::City::Instance&, Id sender, Id recipient, Id delta) const;
    void OnHistoryToken(Id sender, Id recipient, Id previous, bool had_levy,
                        const std::function<void(EnvoyMoment)>& handle) const;
    [[nodiscard]] Player Owner(Id) const;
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
    [[nodiscard]] const GameCore::Definition::Resource& ResourceRow(Id resource) const;
    void CopyLuxuries(Id owner, Id other, bool start);
    [[nodiscard]] bool FollowsConflict(Id owner, Id first, Id second) const;
    void Dispatch(Id recipient, Id sender, Id delta, Id previous, bool levy);
};

}

namespace GameEffects::Effects {

// The argument processor supplies resolved Amount (Q8), YieldType and player interface values.
// Linux XP2 RVA 0x2431f00
struct AdjustInfluencePointsPerTurn {
    Simulation::Influence::Id amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(Simulation::Influence::EnvoyPlayer&) const;
    bool Remove(Simulation::Influence::EnvoyPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24910e0
    static void Construct();
};

// Linux XP2 RVA 0x2435d80
struct AdjustDisableInfluence {
    bool disable = false;
    bool Initialize(std::optional<bool> value);
    bool Apply(Simulation::Influence::EnvoyPlayer&) const;
    bool Remove(Simulation::Influence::EnvoyPlayer&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2580e70
    static void Construct();
};

// Linux XP2 RVA 0x24321d0
struct AdjustPlayerLevyDiscount {
    Simulation::Influence::Id percent = 0;
    bool Initialize(Simulation::Influence::Id percent_q8 = 0);
    bool Apply(Simulation::Influence::EnvoyPlayer&) const;
    bool Remove(Simulation::Influence::EnvoyPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24982e0
    static void Construct();
};

// Linux XP2 RVA 0x2436930 0x2436960
struct AlliancePlayersShareSuzerain {
    Simulation::Modifiers::Object owner{};
    bool Initialize(Simulation::Modifiers::Object);
    bool Apply(Simulation::Influence::EnvoyOrders&, const Simulation::Modifiers::Collections::DiplomaticRoster&) const;
    bool Remove(Simulation::Influence::EnvoyOrders&, const Simulation::Modifiers::Collections::DiplomaticRoster&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x259a430
    static void Construct();
};

// Linux XP2 RVA 0x2438060
struct AdjustPlayerSuzerainBonusDisabled {
    bool Initialize();
    bool Apply(Simulation::Influence::EnvoyOrders&, Simulation::Influence::Id owner) const;
    bool Remove(Simulation::Influence::EnvoyOrders&, Simulation::Influence::Id owner) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26056e0
    static void Construct();
};

// Linux XP2 RVA 0x2432230
struct AdjustPlayerOpenBordersFromInfluence {
    Simulation::Influence::Id other = Simulation::Influence::none;
    bool Initialize(std::optional<Simulation::Influence::Id> player);
    bool Apply(Simulation::Influence::EnvoyOrders&, Simulation::Influence::Id owner) const;
    bool Remove(Simulation::Influence::EnvoyOrders&, Simulation::Influence::Id owner) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2499300
    static void Construct();
};

// Linux XP2 RVA 0x2431a60
struct AdjustDuplicateFirstInfluenceToken {
    Simulation::Influence::Id amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;
    bool Remove(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2486450
    static void Construct();
};

// Linux XP2 RVA 0x2432410
struct AdjustPlayerTokenOnFirstMeeting {
    Simulation::Influence::Id amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;
    bool Remove(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249dac0
    static void Construct();
};

// Linux XP2 RVA 0x2432430
struct AdjustPlayerTokenOnTradeRouteStarted {
    Simulation::Influence::Id amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;
    bool Remove(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249e020
    static void Construct();
};

// Linux XP2 RVA 0x2431a80
struct AdjustDuplicateInfluenceTokenWhenRivalGovernment {
    Simulation::Influence::Id amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;
    bool Remove(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24869b0
    static void Construct();
};

// Linux XP2 RVA 0x2431aa0
struct AdjustDuplicateInfluenceTokenWhenTradeRouteTo {
    Simulation::Influence::Id amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;
    bool Remove(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2486f10
    static void Construct();
};

// Linux XP2 RVA 0x2435e50
struct AdjustDuplicateInfluenceTokenWhenSameReligion {
    Simulation::Influence::Id amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;
    bool Remove(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2582a10
    static void Construct();
};

// Linux XP2 RVA 0x2432700
struct AdjustPlayerYieldChangePerTributary {
    Simulation::Influence::Id yield = 0, amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> definition, std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(Simulation::Influence::EnvoyPlayer&) const;
    bool Remove(Simulation::Influence::EnvoyPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a5610
    static void Construct();
};

// Linux XP2 RVA 0x2432720
struct AdjustPlayerYieldChangePerUsedInfluenceToken {
    Simulation::Influence::Id yield = 0, amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> definition, std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(Simulation::Influence::EnvoyPlayer&) const;
    bool Remove(Simulation::Influence::EnvoyPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a5b70
    static void Construct();
};

// Linux XP2 RVA 0x2432760
struct AdjustPlayerYieldModifierPerTributary {
    Simulation::Influence::Id yield = 0, amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> definition, std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(Simulation::Influence::EnvoyPlayer&) const;
    bool Remove(Simulation::Influence::EnvoyPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a6630
    static void Construct();
};

} // namespace GameEffects::Effects
