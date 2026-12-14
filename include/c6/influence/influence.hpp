#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"

namespace GameCore::Definition { class Government_SlotCount; }

#include <bitset>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>

namespace c6::initialization { struct Player; }

namespace c6::influence {

using Id = std::int32_t;
inline constexpr Id none = -1;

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
    // XP2 declaration 0x21fa980
    void SetAccumulatedBonusDesc(const char * accumulatedBonusDesc);
    // XP2 declaration 0x21fa9a0
    void SetAccumulatedBonusShortDesc(const char * accumulatedBonusShortDesc);
    // XP2 declaration 0x21fa9c0
    void SetBonusType(const char * bonusType);
    // XP2 declaration 0x21fa9e0
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x21faa20
    void SetInherentBonusDesc(const char * inherentBonusDesc);
    // XP2 declaration 0x21faa40
    void SetName(const char * name);
    // XP2 declaration 0x21faa60
    void SetPolicyToUnlock(const char * policyToUnlock);
    // XP2 declaration 0x21faac0
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x21fab20
    void SetTier(const char * tier);
    // XP2 declaration 0x2235cf0
    static void Construct();
    // XP2 declaration 0x2235e50
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2235e60
    void SetInfluencePointsPerTurn(int32_t influencePointsPerTurn);
    // XP2 declaration 0x2235e70
    void SetInfluencePointsThreshold(int32_t influencePointsThreshold);
    // XP2 declaration 0x2235e80
    void SetInfluenceTokensPerThreshold(int32_t influenceTokensPerThreshold);
    // XP2 declaration 0x2235e90
    void SetOtherGovernmentIntolerance(int32_t otherGovernmentIntolerance);
    // XP2 declaration 0x227c4d0
    // XP2 declaration 0x227c560
    void Destruct();
    // XP2 declaration 0x22884e0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2294ca0
    void SetGovernmentSlotsReference(GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference);
    // XP2 declaration 0x2294d60
    void SetPolicyToUnlockReference(const GameCore::Definition::Policy * policyToUnlockReference);
    // XP2 declaration 0x2294d90
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2294dc0
    void SetStartingGovernmentCollection(GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
    // XP2 declaration 0x22d14d0
    void SetCollectionIndex(uint32_t index);
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2645860
    const char * GetName() const;
};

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
    std::span<const Government> governments{};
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
struct PlayerInfluence;
using Observer = std::function<void(const PlayerInfluence&, Signal)>;

struct PlayerInfluence {
    PlayerInfluence();
    initialization::Player* parent = nullptr;
    initialization::Player& EditPlayer();
    bool initialized = false;
    Id owner = none;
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

    [[nodiscard]] Id GetPlayer() const;
    [[nodiscard]] bool IsGivingTokensConsidered() const;
    void CheckSendTokenNotification(const Observer& = {}) const;
    [[nodiscard]] std::int32_t GetPointsEarned() const;
    [[nodiscard]] std::int32_t GetPointsThreshold() const;
    [[nodiscard]] std::int32_t GetTokensPerThreshold() const;
    [[nodiscard]] std::int32_t GetTokensToGive() const;

    [[nodiscard]] std::int32_t GetDuplicateFirstTokens() const;
    void SetDuplicateFirstTokens(const Player&, std::int32_t value);
    void ChangeDuplicateFirstTokens(const Player&, std::int32_t delta);

    [[nodiscard]] std::int32_t GetTokensOnFirstToMeet() const;
    void SetTokensOnFirstToMeet(const Player&, std::int32_t value);
    void ChangeTokensOnFirstToMeet(const Player&, std::int32_t delta);

    [[nodiscard]] std::int32_t GetTokensOnTradeRouteStarted() const;
    void SetTokensOnTradeRouteStarted(const Player&, std::int32_t value);
    void ChangeTokensOnTradeRouteStarted(const Player&, std::int32_t delta);

    [[nodiscard]] std::int32_t GetDuplicateTokensWhenRivalGovernment() const;
    void SetDuplicateTokensWhenRivalGovernment(const Player&, std::int32_t value);
    void ChangeDuplicateTokensWhenRivalGovernment(const Player&, std::int32_t delta);

    [[nodiscard]] std::int32_t GetDuplicateTokensWhenTradeRouteTo() const;
    void SetDuplicateTokensWhenTradeRouteTo(const Player&, std::int32_t value);
    void ChangeDuplicateTokensWhenTradeRouteTo(const Player&, std::int32_t delta);

    [[nodiscard]] std::int32_t GetDuplicateTokensWhenSameReligion() const;
    void SetDuplicateTokensWhenSameReligion(const Player&, std::int32_t value);
    void ChangeDuplicateTokensWhenSameReligion(const Player&, std::int32_t delta);

    [[nodiscard]] bool GiveFreeTokenToPlayer(const Player& sender, const Recipient&, EnvoyEffects&);
    [[nodiscard]] bool GiveTokenToPlayer(const Player& sender, const Recipient&, EnvoyEffects&,
                                         const Observer& = {});

    [[nodiscard]] std::int32_t GetPointsPerTurn(const Context&) const;  // Q8
    void SetNotEarningPoints(bool value);
    void SetBasePointsPerTurn(std::int32_t value_q8, const Observer& = {});
    void ChangeBasePointsPerTurn(std::int32_t delta_q8, const Observer& = {});
    void SetPointsEarned(const Context&, std::int32_t value_q8, const Observer& = {});
    void ChangePointsEarned(const Context&, std::int32_t delta_q8, const Observer& = {});
    void SetPointsThreshold(std::int32_t value, const Observer& = {});
    void ChangePointsThreshold(std::int32_t delta, const Observer& = {});
    void SetTokensPerThreshold(std::int32_t value, const Observer& = {});
    void ChangeTokensPerThreshold(std::int32_t delta, const Observer& = {});
    void SetTokensToGive(std::int32_t value, const Observer& = {});
    void ChangeTokensToGive(std::int32_t delta, const Observer& = {});
    void SetGivingTokensConsidered(bool value, const Observer& = {});
    void CheckForTokensEarned(const Context&, const Observer& = {});
    void OnGovernmentEnacted(const Context&, Id player, Id government, const Observer& = {});
    void OnGovernmentRetracted(const Context&, Id player, Id government, const Observer& = {});

    // Only the influence accrual segment of DoTurn.
    void AccrueTurn(const Context&, const Observer& = {});

private:
    void ApplyGovernment(const Context&, Id player, Id government, int sign, const Observer&);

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

}  // namespace c6::influence
