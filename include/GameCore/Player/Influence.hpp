#pragma once

#include "FAutoArchive.hpp"
#include "GameCore/ParentPtr.hpp"
#include "FixedPointT.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"

namespace GameCore::Definition { class Government_SlotCount; }

#include <EASTL/vector.h>
#include <bitset>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <span>

namespace GameCore::Player { struct Instance; }

namespace Simulation::Influence {

using Id = std::int32_t;
inline constexpr Id none = -1;

}

namespace GameCore::Definition {

struct Government : IProperties {
    std::int32_t points_per_turn{};
    std::int32_t points_threshold{};
    std::int32_t tokens_per_threshold{};
    std::uint32_t collection_index = 0, hash = 0;
    std::string accumulated_bonus_desc{};
    std::string accumulated_bonus_short_desc{};
    std::string bonus_type{};
    std::string type{};
    std::string inherent_bonus_desc{};
    std::string name{};
    std::optional<std::string> policy_to_unlock{};
    std::optional<std::string> prereq_civic{};
    std::optional<std::string> tier{};
    using Slots = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>;
    Slots slots{};
    const GameCore::Definition::Policy* unlock = nullptr;
    const GameCore::Definition::Civic* prerequisite = nullptr;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] const char* GetGovernmentType() const;
    [[nodiscard]] std::uint32_t GetGovernmentTypeHash() const;
    [[nodiscard]] const char* GetTier() const;
    [[nodiscard]] const Slots& GetGovernmentSlotsReference() const;
    [[nodiscard]] const GameCore::Definition::Policy* GetPolicyToUnlockReference() const;
    [[nodiscard]] const GameCore::Definition::Civic* GetPrereqCivicReference() const;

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
    Government();
    Government(std::int32_t points, std::int32_t threshold, std::int32_t tokens);
    Government(Government&&) = default;
    Government& operator=(Government&&) = default;
    void SetDatabaseRowId(std::int32_t value);
    void SetInfluencePointsPerTurn(std::int32_t value);
    void SetInfluencePointsThreshold(std::int32_t value);
    void SetInfluenceTokensPerThreshold(std::int32_t value);
    void SetOtherGovernmentIntolerance(std::int32_t value);
    // XP2 declaration 0x227c4d0
    // XP2 declaration 0x227c560
    ~Government() override;
    std::int32_t GetDatabaseRowId() const;
    void SetGovernmentSlotsReference(GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference);
    void SetPolicyToUnlockReference(const GameCore::Definition::Policy * policyToUnlockReference);
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    GameCore::Definition::StartingGovernmentReferenceCollection starting_government_collection{};
    void SetStartingGovernmentCollection(GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection);
    void SetCollectionIndex(std::uint32_t value);
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char* GetName() const;

    std::int32_t database_row_id{};
    std::int32_t other_government_intolerance{};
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

[[nodiscard]] Player Giver(const GameCore::Player::Instance&);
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
    Influence(Simulation::ArchiveSync* sync = nullptr);
    Instance& EditPlayer();
    Simulation::Influence::Id owner = Simulation::Influence::none;
    FAutoArchiveClassContainer<Influence> m_syncArchive;
    FAutoVariable<bool, Influence> m_isInitialized{"m_isInitialized", m_syncArchive};
    FAutoVariable<FixedPointT<8>, Influence> m_xPointsEarned{"m_xPointsEarned", m_syncArchive};
    FAutoVariable<FixedPointT<8>, Influence> m_xBasePointsPerTurn{"m_xBasePointsPerTurn", m_syncArchive};
    FAutoVariable<bool, Influence> m_bNotEarningPoints{"m_bNotEarningPoints", m_syncArchive};
    FAutoVariable<int, Influence> m_iPointsThreshold{"m_iPointsThreshold", m_syncArchive};
    FAutoVariable<int, Influence> m_iTokensPerThreshold{"m_iTokensPerThreshold", m_syncArchive};
    FAutoVariable<int, Influence> m_iTokensToGive{"m_iTokensToGive", m_syncArchive};
    FAutoVariable<int, Influence> m_iDuplicateFirstTokens{"m_iDuplicateFirstTokens", m_syncArchive};
    FAutoVariable<int, Influence> m_iTokensOnFirstToMeet{"m_iTokensOnFirstToMeet", m_syncArchive};
    FAutoVariable<int, Influence> m_iTokensOnTradeRouteStarted{"m_iTokensOnTradeRouteStarted", m_syncArchive};
    FAutoVariable<int, Influence> m_iDuplicateTokensWhenRivalGovernment{"m_iDuplicateTokensWhenRivalGovernment", m_syncArchive};
    FAutoVariable<int, Influence> m_iDuplicateTokensWhenTradeRouteTo{"m_iDuplicateTokensWhenTradeRouteTo", m_syncArchive};
    FAutoVariable<int, Influence> m_iDuplicateTokensWhenSameReligion{"m_iDuplicateTokensWhenSameReligion", m_syncArchive};
    FAutoVariable<eastl::vector<int>, Influence> m_aiTokensReceived{"m_aiTokensReceived", m_syncArchive, eastl::vector<int>(64)};
    FAutoVariable<eastl::vector<int>, Influence> m_aiVirtualTokensReceived{"m_aiVirtualTokensReceived", m_syncArchive, eastl::vector<int>(64)};
    FAutoVariable<eastl::vector<int>, Influence> m_aiTokensReceivedModifier{"m_aiTokensReceivedModifier", m_syncArchive, eastl::vector<int>(64)};
    FAutoVariable<eastl::vector<int>, Influence> m_aiMaxTokensReceived{"m_aiMaxTokensReceived", m_syncArchive, eastl::vector<int>(64)};
    FAutoVariable<eastl::vector<int>, Influence> m_aiOpenBordersCount{"m_aiOpenBordersCount", m_syncArchive, eastl::vector<int>(64)};
    FAutoVariable<eastl::vector<int>, Influence> m_aiLevyDiscountPercent{"m_aiLevyDiscountPercent", m_syncArchive};
    FAutoVariable<eastl::vector<int>, Influence> m_aiCopyLuxuriesCount{"m_aiCopyLuxuriesCount", m_syncArchive, eastl::vector<int>(64)};
    FAutoVariable<eastl::vector<int>, Influence> m_aiCopyStrategicsCount{"m_aiCopyStrategicsCount", m_syncArchive, eastl::vector<int>(64)};
    FAutoVariable<eastl::vector<bool>, Influence> m_disallowTokensFrom{"m_disallowTokensFrom", m_syncArchive};
    FAutoVariable<eastl::vector<FixedPointT<8>>, Influence> m_axYieldPerGivenToken{"m_axYieldPerGivenToken", m_syncArchive};
    FAutoVariable<eastl::vector<FixedPointT<8>>, Influence> m_axYieldPerTributary{"m_axYieldPerTributary", m_syncArchive};
    FAutoVariable<eastl::vector<FixedPointT<8>>, Influence> m_axYieldModifierPerTributary{"m_axYieldModifierPerTributary", m_syncArchive};
    FAutoVariable<PlayerTypes, Influence> m_eSuzerain{"m_eSuzerain", m_syncArchive};
    FAutoVariable<int, Influence> m_iSuzerainChangedCount{"m_iSuzerainChangedCount", m_syncArchive};
    FAutoVariable<int, Influence> m_iSuzerainUniqueBonusDisabledCount{"m_iSuzerainUniqueBonusDisabledCount", m_syncArchive};
    FAutoVariable<int, Influence> m_iLevyTurnCounter{"m_iLevyTurnCounter", m_syncArchive};
    FAutoVariable<int, Influence> m_iSuzerainVisibilityCounter{"m_iSuzerainVisibilityCounter", m_syncArchive};
    FAutoVariable<int, Influence> m_iLevyDiscountPercent{"m_iLevyDiscountPercent", m_syncArchive};
    ParentPtr<Instance> parent;
    bool giving_tokens_considered = true;

    bool& initialized = m_isInitialized.m_value;
    int& points_earned_q8 = m_xPointsEarned.m_value.raw;
    int& base_points_per_turn_q8 = m_xBasePointsPerTurn.m_value.raw;
    bool& not_earning_points = m_bNotEarningPoints.m_value;
    int& points_threshold = m_iPointsThreshold.m_value;
    int& tokens_per_threshold = m_iTokensPerThreshold.m_value;
    int& tokens_to_give = m_iTokensToGive.m_value;
    int& duplicate_first_tokens = m_iDuplicateFirstTokens.m_value;
    int& tokens_on_first_to_meet = m_iTokensOnFirstToMeet.m_value;
    int& tokens_on_trade_route_started = m_iTokensOnTradeRouteStarted.m_value;
    int& duplicate_tokens_when_rival_government = m_iDuplicateTokensWhenRivalGovernment.m_value;
    int& duplicate_tokens_when_trade_route_to = m_iDuplicateTokensWhenTradeRouteTo.m_value;
    int& duplicate_tokens_when_same_religion = m_iDuplicateTokensWhenSameReligion.m_value;
    eastl::vector<int>& received = m_aiTokensReceived.m_value;
    eastl::vector<int>& virtual_tokens = m_aiVirtualTokensReceived.m_value;
    eastl::vector<int>& modifier = m_aiTokensReceivedModifier.m_value;
    eastl::vector<int>& maximum = m_aiMaxTokensReceived.m_value;
    eastl::vector<int>& open_borders = m_aiOpenBordersCount.m_value;
    eastl::vector<int>& copy_luxuries = m_aiCopyLuxuriesCount.m_value;
    eastl::vector<int>& copy_strategics = m_aiCopyStrategicsCount.m_value;
    int& suzerain_changes = m_iSuzerainChangedCount.m_value;
    int& unique_bonus_disabled = m_iSuzerainUniqueBonusDisabledCount.m_value;
    int& levy_discount_percent = m_iLevyDiscountPercent.m_value;

    [[nodiscard]] Simulation::Influence::Id GetPlayer() const;
    [[nodiscard]] bool IsGivingTokensConsidered() const;
    void CheckSendTokenNotification(const Simulation::Influence::Observer& = {}) const;
    [[nodiscard]] std::int32_t GetPointsEarned() const;
    [[nodiscard]] std::int32_t GetPointsThreshold() const;
    [[nodiscard]] std::int32_t GetTokensPerThreshold() const;
    [[nodiscard]] std::int32_t GetTokensToGive() const;

    [[nodiscard]] std::int32_t GetDuplicateFirstTokens() const;
    void SetDuplicateFirstTokens(int value);
    void ChangeDuplicateFirstTokens(int delta);

    [[nodiscard]] std::int32_t GetTokensOnFirstToMeet() const;
    void SetTokensOnFirstToMeet(int value);
    void ChangeTokensOnFirstToMeet(int delta);

    [[nodiscard]] std::int32_t GetTokensOnTradeRouteStarted() const;
    void SetTokensOnTradeRouteStarted(int value);
    void ChangeTokensOnTradeRouteStarted(int delta);

    [[nodiscard]] std::int32_t GetDuplicateTokensWhenRivalGovernment() const;
    void SetDuplicateTokensWhenRivalGovernment(std::int32_t value);
    void ChangeDuplicateTokensWhenRivalGovernment(std::int32_t delta);

    [[nodiscard]] std::int32_t GetDuplicateTokensWhenTradeRouteTo() const;
    void SetDuplicateTokensWhenTradeRouteTo(std::int32_t value);
    void ChangeDuplicateTokensWhenTradeRouteTo(std::int32_t delta);

    [[nodiscard]] std::int32_t GetDuplicateTokensWhenSameReligion() const;
    void SetDuplicateTokensWhenSameReligion(std::int32_t value);
    void ChangeDuplicateTokensWhenSameReligion(std::int32_t delta);

    [[nodiscard]] bool GiveFreeTokenToPlayer(const Simulation::Influence::Player& sender, const Simulation::Influence::Recipient&, Simulation::Influence::EnvoyEffects&);
    [[nodiscard]] bool GiveTokenToPlayer(const Simulation::Influence::Player& sender, const Simulation::Influence::Recipient&, Simulation::Influence::EnvoyEffects&,
                                         const Simulation::Influence::Observer& = {});

    [[nodiscard]] std::int32_t GetPointsPerTurn(const Simulation::Influence::Context&) const;  // Q8
    void SetNotEarningPoints(bool value);
    void SetBasePointsPerTurn(std::int32_t value_q8, const Simulation::Influence::Observer& = {});
    void ChangeYieldPerGivenToken(YieldTypes yield, FixedPoint change);
    void ChangeYieldPerTributary(YieldTypes yield, FixedPoint change);
    void ChangeYieldModifierPerTributary(YieldTypes yield, FixedPoint change);
    void AddLevyDiscountPercent(int percent);
    void RemoveLevyDiscountPercent(int percent);
    void IncrementOpenBordersCount(PlayerTypes other);
    void DecrementOpenBordersCount(PlayerTypes other);
    void ChangeSuzerainUniqueBonusDisabledCount(int delta);
    void ChangeBasePointsPerTurn(FixedPoint change, const Simulation::Influence::Observer& = {});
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
    ~Influence();
};

} // namespace GameCore::Player
