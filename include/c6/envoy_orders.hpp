#pragma once

#include "c6/influence.hpp"

#include <array>
#include <map>
#include <vector>

namespace c6::congress { struct Player; struct Minor; }
namespace c6::deals { struct Context; }
namespace c6::diplomacy { struct DiplomaticRelations; }
namespace c6::dismissal_commands { struct Player; struct State; }
namespace c6::found_city { struct World; struct Record; }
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
    Id minor_bonus = none;
    std::array<Id, 64> received{}, virtual_tokens{}, modifier{}, maximum{}, open_borders{};
    std::bitset<64> blocked_from{};
    Id suzerain_changes = 0;

    const policies::PlayerPolicies* policies = nullptr;
    congress::Player* congress = nullptr;
    congress::Minor* congress_minor = nullptr;
    std::vector<Id> favor_by_bonus{};
    religion::PlayerReligion* faith = nullptr;
    religion::CityReligion* capital = nullptr;
    Observer observe{};

    [[nodiscard]] Id GetSuzerainChangedCount() const;
    [[nodiscard]] Id GetSendInfluenceTokenFavorByBonusType(Id bonus) const;
};

// Additional field on the founded religion, indexed by religion type.
struct EnvoyReligion {
    Id pressure = 0;
    [[nodiscard]] Id GetAwardsEnvoyReligiousPressure() const;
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
};

// One game. Supply valid player slots and the ordered live roster separately.
// All bindings, including the roster, must remain valid during synchronous calls.
struct EnvoyOrders final : EnvoyEffects {
    explicit EnvoyOrders(diplomacy::DiplomaticRelations& game) : relations(game) {}
    diplomacy::DiplomaticRelations& relations;
    std::map<Id, EnvoyPlayer> players{};
    std::vector<Id> alive{};
    Id minimum = 3, turn = 0;
    dismissal_commands::State* levies = nullptr;
    deals::Context* deals = nullptr;
    std::span<const Id> resources{}; // Non-null definition indices, in collection order.
    trade::Manager* trade = nullptr;
    const religion::GameReligion* religions = nullptr;
    std::map<Id, EnvoyReligion> religion_rules{};
    EnvoySignals signals{};
    std::function<void(Id from, Id to, bool)> make_peace{};
    std::function<void(Id from, Id to, std::uint32_t war, bool, bool, bool)> declare_war{};
    std::function<void(Id owner, Id target)> return_levied{};

    void Bind(player_operations::Manager&);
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
    [[nodiscard]] Player Owner(Id) const;
    void Dispatch(Id recipient, Id sender, Id delta, Id previous, bool levy);
};

} // namespace c6::influence
