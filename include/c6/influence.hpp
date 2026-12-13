#pragma once

#include <bitset>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>

namespace c6::influence {

using Id = std::int32_t;
inline constexpr Id none = -1;

struct Government {
    std::int32_t points_per_turn;
    std::int32_t points_threshold;
    std::int32_t tokens_per_threshold;

    [[nodiscard]] std::int32_t GetInfluencePointsPerTurn() const;
    [[nodiscard]] std::int32_t GetInfluencePointsThreshold() const;
    [[nodiscard]] std::int32_t GetInfluenceTokensPerThreshold() const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Definition::Government
public:
    // XP2 declaration 0x2235cf0
    Government();
    // XP2 declaration 0x227c4d0
    // XP2 declaration 0x227c560
    virtual ~Government();  // virtual slot 0
    // No separate body
    Government(const GameCore::Definition::Government &);
    // No separate body
    Government(GameCore::Definition::Government &&);
    // No separate body
    GameCore::Definition::Government & operator=(const GameCore::Definition::Government &);
    // No separate body
    GameCore::Definition::Government & operator=(GameCore::Definition::Government &&);
    // XP2 declaration 0x22884e0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2235e50
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2036410  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d14d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x203c740  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c330  stock catalog-id
    const char * GetTypeName() const;
    // No separate body
    const char * GetAccumulatedBonusDesc() const;
    // XP2 declaration 0x21fa980
    void SetAccumulatedBonusDesc(const char * accumulatedBonusDesc);
    // No separate body
    const char * GetAccumulatedBonusShortDesc() const;
    // XP2 declaration 0x21fa9a0
    void SetAccumulatedBonusShortDesc(const char * accumulatedBonusShortDesc);
    // No separate body
    const char * GetBonusType() const;
    // XP2 declaration 0x21fa9c0
    void SetBonusType(const char * bonusType);
    // XP2 declaration 0x203afb0  stock definition
    const char * GetGovernmentType() const;
    // XP2 declaration 0x2a80f70  stock definition
    uint32 GetGovernmentTypeHash() const;
    // XP2 declaration 0x21fa9e0
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x2235e60
    void SetInfluencePointsPerTurn(int32 influencePointsPerTurn);
    // XP2 declaration 0x2235e70
    void SetInfluencePointsThreshold(int32 influencePointsThreshold);
    // XP2 declaration 0x2235e80
    void SetInfluenceTokensPerThreshold(int32 influenceTokensPerThreshold);
    // No separate body
    const char * GetInherentBonusDesc() const;
    // XP2 declaration 0x21faa20
    void SetInherentBonusDesc(const char * inherentBonusDesc);
    // XP2 declaration 0x2645860
    const char * GetName() const;
    // XP2 declaration 0x21faa40
    void SetName(const char * name);
    // XP2 declaration 0x2235e90
    void SetOtherGovernmentIntolerance(int32 otherGovernmentIntolerance);
    // No separate body
    const char * GetPolicyToUnlock() const;
    // XP2 declaration 0x21faa60
    void SetPolicyToUnlock(const char * policyToUnlock);
    // No separate body
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x21faac0
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2849cb0  stock definition
    const char * GetTier() const;
    // XP2 declaration 0x21fab20
    void SetTier(const char * tier);
    // XP2 declaration 0x21d5b70  stock definition
    const GameCore::Definition::Government_SlotCountReferenceCollection & GetGovernmentSlotsReference() const;
    // XP2 declaration 0x2294ca0
    void SetGovernmentSlotsReference(GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference);
    // XP2 declaration 0x2a80ee0  stock definition
    const GameCore::Definition::Policy * GetPolicyToUnlockReference() const;
    // XP2 declaration 0x2294d60
    void SetPolicyToUnlockReference(const GameCore::Definition::Policy * policyToUnlockReference);
    // XP2 declaration 0x2a80f80  stock definition
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2294d90
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // No separate body
    const GameCore::Definition::StartingGovernmentReferenceCollection & GetStartingGovernmentCollection() const;
    // XP2 declaration 0x2294dc0
    void SetStartingGovernmentCollection(GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
    // XP2 declaration 0x231c300
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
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
};

}  // namespace c6::influence

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::Influence
namespace GameCore::Player {
class Influence {
public:
    // XP2 declaration 0x2b34030
    ~Influence();
    // XP2 declaration 0x2b25870  stock game-access
    GameCore::Player::Instance & EditPlayer();
    // No separate body
    bool IsNotEarningPoints() const;
    // No separate body
    int GetTokensReceivedModifier(GameCore::PlayerTypes) const;
private:
    static const int GAME_INFLUENCE_LOGGING = -1926703983;
    // XP2 declaration 0x2b20220
    void InitializeLogging() const;
    // XP2 declaration 0x2b21550
    void LogTokenGiven(GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver, bool hadUnique) const;
    // XP2 declaration 0x2b24cc0
    void LogEvent(const char * sEvent, GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver) const;
    // XP2 declaration 0x2b24dc0
    void LogUnique(GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver, bool hadUnique) const;
    // No separate body
    void InitializeSignals();
    // No separate body
    void UninitializeSignals();
    FAutoArchiveClassContainer<GameCore::Player::Influence> m_syncArchive;  // offset 0x0
    FAutoVariable<bool, GameCore::Player::Influence> m_isInitialized;  // offset 0x98
    FAutoVariable<FixedPointT<8>, GameCore::Player::Influence> m_xPointsEarned;  // offset 0xb0
    FAutoVariable<FixedPointT<8>, GameCore::Player::Influence> m_xBasePointsPerTurn;  // offset 0xc8
    FAutoVariable<bool, GameCore::Player::Influence> m_bNotEarningPoints;  // offset 0xe0
    FAutoVariable<int, GameCore::Player::Influence> m_iPointsThreshold;  // offset 0xf8
    FAutoVariable<int, GameCore::Player::Influence> m_iTokensPerThreshold;  // offset 0x110
    FAutoVariable<int, GameCore::Player::Influence> m_iTokensToGive;  // offset 0x128
    FAutoVariable<int, GameCore::Player::Influence> m_iDuplicateFirstTokens;  // offset 0x140
    FAutoVariable<int, GameCore::Player::Influence> m_iTokensOnFirstToMeet;  // offset 0x158
    FAutoVariable<int, GameCore::Player::Influence> m_iTokensOnTradeRouteStarted;  // offset 0x170
    FAutoVariable<int, GameCore::Player::Influence> m_iDuplicateTokensWhenRivalGovernment;  // offset 0x188
    FAutoVariable<int, GameCore::Player::Influence> m_iDuplicateTokensWhenTradeRouteTo;  // offset 0x1a0
    FAutoVariable<int, GameCore::Player::Influence> m_iDuplicateTokensWhenSameReligion;  // offset 0x1b8
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiTokensReceived;  // offset 0x1d0
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiVirtualTokensReceived;  // offset 0x200
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiTokensReceivedModifier;  // offset 0x230
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiMaxTokensReceived;  // offset 0x260
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiOpenBordersCount;  // offset 0x290
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiLevyDiscountPercent;  // offset 0x2c0
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiCopyLuxuriesCount;  // offset 0x2f0
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence> m_aiCopyStrategicsCount;  // offset 0x320
    FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Influence> m_disallowTokensFrom;  // offset 0x350
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Influence> m_axYieldPerGivenToken;  // offset 0x380
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Influence> m_axYieldPerTributary;  // offset 0x3b0
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Influence> m_axYieldModifierPerTributary;  // offset 0x3e0
    FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence> m_eSuzerain;  // offset 0x410
    FAutoVariable<int, GameCore::Player::Influence> m_iSuzerainChangedCount;  // offset 0x428
    FAutoVariable<int, GameCore::Player::Influence> m_iSuzerainUniqueBonusDisabledCount;  // offset 0x440
    FAutoVariable<int, GameCore::Player::Influence> m_iLevyTurnCounter;  // offset 0x458
    FAutoVariable<int, GameCore::Player::Influence> m_iSuzerainVisibilityCounter;  // offset 0x470
    FAutoVariable<int, GameCore::Player::Influence> m_iLevyDiscountPercent;  // offset 0x488
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;  // offset 0x4a0
    bool m_bGivingTokensConsidered;  // offset 0x4a8
};
}
#endif // XP2 scaffold
