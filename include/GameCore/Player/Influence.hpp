#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"

namespace GameCore::Definition { class Government_SlotCount; }

#include <bitset>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>

namespace GameCore::Player { struct Instance; }

namespace Simulation::Influence {

using Id = std::int32_t;
inline constexpr Id none = -1;

}

namespace GameCore::Definition {

struct Government {
    std::int32_t points_per_turn;
    std::int32_t points_threshold;
    std::int32_t tokens_per_threshold;
    std::uint32_t collection_index = 0, hash = 0;
    std::string type{};
    std::optional<std::string> tier{};
    using Slots = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>;
    Slots slots{};
    const GameCore::Definition::Policy* unlock = nullptr;
    const GameCore::Definition::Civic* prerequisite = nullptr;

    // Linux XP2 RVA 0x2036410
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return collection_index; }
    // Linux XP2 RVA 0x203c740
    [[nodiscard]] std::uint32_t GetTypeHash() const { return hash; }
    // Linux XP2 RVA 0x231c330
    [[nodiscard]] const char* GetTypeName() const { return type.c_str(); }
    // Linux XP2 RVA 0x203afb0
    [[nodiscard]] const char* GetGovernmentType() const { return type.c_str(); }
    // Linux XP2 RVA 0x2a80f70
    [[nodiscard]] std::uint32_t GetGovernmentTypeHash() const { return hash; }
    // Linux XP2 RVA 0x2849cb0
    [[nodiscard]] const char* GetTier() const { return tier ? tier->c_str() : nullptr; }
    // Linux XP2 RVA 0x21d5b70
    [[nodiscard]] const Slots& GetGovernmentSlotsReference() const { return slots; }
    // Linux XP2 RVA 0x2a80ee0
    [[nodiscard]] const GameCore::Definition::Policy* GetPolicyToUnlockReference() const { return unlock; }
    // Linux XP2 RVA 0x2a80f80
    [[nodiscard]] const GameCore::Definition::Civic* GetPrereqCivicReference() const { return prerequisite; }

    [[nodiscard]] std::int32_t GetInfluencePointsPerTurn() const;
    [[nodiscard]] std::int32_t GetInfluencePointsThreshold() const;
    [[nodiscard]] std::int32_t GetInfluenceTokensPerThreshold() const;

public:
    void SetAccumulatedBonusDesc(const char* value);
    void SetAccumulatedBonusShortDesc(const char* value);
    void SetBonusType(const char* value);
    void SetGovernmentType(const char* value);
    void SetInherentBonusDesc(const char* value);
    void SetName(const char* value);
    void SetPolicyToUnlock(const char* value);
    void SetPrereqCivic(const char* value);
    void SetTier(const char* value);
    // XP2 declaration 0x2235cf0
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetInfluencePointsPerTurn(std::int32_t value);
    void SetInfluencePointsThreshold(std::int32_t value);
    void SetInfluenceTokensPerThreshold(std::int32_t value);
    void SetOtherGovernmentIntolerance(std::int32_t value);
    // XP2 declaration 0x227c4d0
    // XP2 declaration 0x227c560
    void Destruct();
    std::int32_t GetDatabaseRowId() const;
    void SetGovernmentSlotsReference(GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference);
    void SetPolicyToUnlockReference(const GameCore::Definition::Policy * policyToUnlockReference);
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    GameCore::Definition::StartingGovernmentReferenceCollection starting_government_collection{};
    void SetStartingGovernmentCollection(GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
    void SetCollectionIndex(std::uint32_t value);
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char* GetName() const;

    std::int32_t database_row_id{};
    std::string accumulated_bonus_desc{};
    std::string accumulated_bonus_short_desc{};
    std::string bonus_type{};
    std::string inherent_bonus_desc{};
    std::string name{};
    std::int32_t other_government_intolerance{};
    std::optional<std::string> policy_to_unlock{};
    std::optional<std::string> prereq_civic{};
};

} // namespace GameCore::Definition

namespace Simulation::Influence {

struct CivilizationLevel {
    bool can_give;
    bool can_receive;
};

struct Player {
    Id id = none;
    bool alive = false;
    std::optional<CivilizationLevel> level{};
};

struct Recipient {
    Player player;
    std::bitset<64> blocked_from{};
    bool met_by_sender = false;
};

// These queries and recipient writes are synchronous. Each change can alter
// the suzerain, trade routes or religion seen by subsequent bonus checks.
struct EnvoyEffects {
    virtual ~EnvoyEffects() = default;
    virtual Id GetSuzerain(Id recipient) const = 0;
    virtual std::int32_t GetTokensReceived(Id recipient, Id sender) const = 0;
    virtual std::int32_t GetVirtualTokensReceived(Id recipient, Id sender) const = 0;
    virtual Id GetCurrentGovernment(Id player) const = 0;
    virtual bool HasAnyRoute(Id sender, Id recipient) const = 0;
    virtual Id GetReligionInMajorityOfCities(Id player) const = 0;
    virtual void ChangeTokensReceived(Id recipient, Id sender, std::int32_t delta) = 0;
    virtual void LogTokenGiven(Id sender, Id recipient, bool was_suzerain) = 0;
};

struct Context {
    Player owner;
    std::int32_t cities = 0;
    std::int32_t government_bonus_percent = 0;
    Id ally = none;
    std::int32_t points_per_ally_tributary = 0;
    // One entry per non-null alive player, including none for those without a suzerain.
    std::span<const Id> alive_suzerains{};
    std::span<const GameCore::Definition::Government> governments{};
    std::int32_t speed_cost_percent = 100;
};

[[nodiscard]] bool CanGiveInfluence(const Player&);
[[nodiscard]] bool CanReceiveInfluence(const Player&);
[[nodiscard]] bool CanReceiveInfluenceFrom(const Recipient&, Id sender);
[[nodiscard]] bool CanGiveTokensToPlayer(const Player&, const Recipient&);
[[nodiscard]] bool CanGiveTokensToAnyPlayer(const Player&, std::span<const Recipient>);
[[nodiscard]] std::int32_t CountTributaries(Id player, std::span<const Id> alive_suzerains);
[[nodiscard]] std::int32_t GetEnvoyPointsBonusFromAlliances(const Context&);  // Q8

enum class Signal : std::uint32_t {
    InfluenceChanged = 0xd35e571d, SendTokenNotification = 0x579b28d1, UpdateEndTurnBlocking = 0
};
}

namespace GameCore::Player { struct Influence; }

namespace Simulation::Influence {
using Observer = std::function<void(const GameCore::Player::Influence&, Signal)>;

}

namespace GameCore::Player {

struct Influence {
    Influence();
    Instance* parent = nullptr;
    Instance& EditPlayer();
    bool initialized = false;
    Simulation::Influence::Id owner = Simulation::Influence::none;
    std::int32_t points_earned_q8 = 0;
    std::int32_t base_points_per_turn_q8 = 0;
    bool not_earning_points = false;
    std::int32_t points_threshold = 0;
    std::int32_t tokens_per_threshold = 0;
    std::int32_t tokens_to_give = 0;
    bool giving_tokens_considered = true;
    std::int32_t duplicate_first_tokens = 0;
    std::int32_t tokens_on_first_to_meet = 0;
    std::int32_t tokens_on_trade_route_started = 0;
    std::int32_t duplicate_tokens_when_rival_government = 0;
    std::int32_t duplicate_tokens_when_trade_route_to = 0;
    std::int32_t duplicate_tokens_when_same_religion = 0;

    [[nodiscard]] Simulation::Influence::Id GetPlayer() const;
    [[nodiscard]] bool IsGivingTokensConsidered() const;
    void CheckSendTokenNotification(const Simulation::Influence::Observer& = {}) const;
    [[nodiscard]] std::int32_t GetPointsEarned() const;
    [[nodiscard]] std::int32_t GetPointsThreshold() const;
    [[nodiscard]] std::int32_t GetTokensPerThreshold() const;
    [[nodiscard]] std::int32_t GetTokensToGive() const;

    [[nodiscard]] std::int32_t GetDuplicateFirstTokens() const;
    void SetDuplicateFirstTokens(const Simulation::Influence::Player&, std::int32_t value);
    void ChangeDuplicateFirstTokens(const Simulation::Influence::Player&, std::int32_t delta);

    [[nodiscard]] std::int32_t GetTokensOnFirstToMeet() const;
    void SetTokensOnFirstToMeet(const Simulation::Influence::Player&, std::int32_t value);
    void ChangeTokensOnFirstToMeet(const Simulation::Influence::Player&, std::int32_t delta);

    [[nodiscard]] std::int32_t GetTokensOnTradeRouteStarted() const;
    void SetTokensOnTradeRouteStarted(const Simulation::Influence::Player&, std::int32_t value);
    void ChangeTokensOnTradeRouteStarted(const Simulation::Influence::Player&, std::int32_t delta);

    [[nodiscard]] std::int32_t GetDuplicateTokensWhenRivalGovernment() const;
    void SetDuplicateTokensWhenRivalGovernment(const Simulation::Influence::Player&, std::int32_t value);
    void ChangeDuplicateTokensWhenRivalGovernment(const Simulation::Influence::Player&, std::int32_t delta);

    [[nodiscard]] std::int32_t GetDuplicateTokensWhenTradeRouteTo() const;
    void SetDuplicateTokensWhenTradeRouteTo(const Simulation::Influence::Player&, std::int32_t value);
    void ChangeDuplicateTokensWhenTradeRouteTo(const Simulation::Influence::Player&, std::int32_t delta);

    [[nodiscard]] std::int32_t GetDuplicateTokensWhenSameReligion() const;
    void SetDuplicateTokensWhenSameReligion(const Simulation::Influence::Player&, std::int32_t value);
    void ChangeDuplicateTokensWhenSameReligion(const Simulation::Influence::Player&, std::int32_t delta);

    [[nodiscard]] bool GiveFreeTokenToPlayer(const Simulation::Influence::Player& sender, const Simulation::Influence::Recipient&, Simulation::Influence::EnvoyEffects&);
    [[nodiscard]] bool GiveTokenToPlayer(const Simulation::Influence::Player& sender, const Simulation::Influence::Recipient&, Simulation::Influence::EnvoyEffects&,
                                         const Simulation::Influence::Observer& = {});

    [[nodiscard]] std::int32_t GetPointsPerTurn(const Simulation::Influence::Context&) const;  // Q8
    void SetNotEarningPoints(bool value);
    void SetBasePointsPerTurn(std::int32_t value_q8, const Simulation::Influence::Observer& = {});
    void ChangeBasePointsPerTurn(std::int32_t delta_q8, const Simulation::Influence::Observer& = {});
    void SetPointsEarned(const Simulation::Influence::Context&, std::int32_t value_q8, const Simulation::Influence::Observer& = {});
    void ChangePointsEarned(const Simulation::Influence::Context&, std::int32_t delta_q8, const Simulation::Influence::Observer& = {});
    void SetPointsThreshold(std::int32_t value, const Simulation::Influence::Observer& = {});
    void ChangePointsThreshold(std::int32_t delta, const Simulation::Influence::Observer& = {});
    void SetTokensPerThreshold(std::int32_t value, const Simulation::Influence::Observer& = {});
    void ChangeTokensPerThreshold(std::int32_t delta, const Simulation::Influence::Observer& = {});
    void SetTokensToGive(std::int32_t value, const Simulation::Influence::Observer& = {});
    void ChangeTokensToGive(std::int32_t delta, const Simulation::Influence::Observer& = {});
    void SetGivingTokensConsidered(bool value, const Simulation::Influence::Observer& = {});
    void CheckForTokensEarned(const Simulation::Influence::Context&, const Simulation::Influence::Observer& = {});
    void OnGovernmentEnacted(const Simulation::Influence::Context&, Simulation::Influence::Id player, Simulation::Influence::Id government, const Simulation::Influence::Observer& = {});
    void OnGovernmentRetracted(const Simulation::Influence::Context&, Simulation::Influence::Id player, Simulation::Influence::Id government, const Simulation::Influence::Observer& = {});

    // Only the influence accrual segment of DoTurn.
    void AccrueTurn(const Simulation::Influence::Context&, const Simulation::Influence::Observer& = {});

private:
    void ApplyGovernment(const Simulation::Influence::Context&, Simulation::Influence::Id player, Simulation::Influence::Id government, int sign, const Simulation::Influence::Observer&);

public:
    // XP2 declaration 0x2b20220
    void InitializeLogging() const;
    // XP2 declaration 0x2b21550
    void LogTokenGiven(GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver, bool hadUnique) const;
    // XP2 declaration 0x2b24cc0
    void LogEvent(const char * sEvent, GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver) const;
    // XP2 declaration 0x2b24dc0
    void LogUnique(GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver, bool hadUnique) const;
    // XP2 declaration 0x2b34030
    void Destruct();
};

} // namespace GameCore::Player
