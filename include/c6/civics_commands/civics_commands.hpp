#pragma once

#include "xp2/types.hpp"

#include "c6/city_operation_requests.hpp"
#include "c6/messages/messages.hpp"
#include "c6/policies/policies.hpp"

namespace c6::civics_commands {

using messages::Hash;
using messages::Id;

enum class Command : Id {
    enact_policy = 0, change_government = 1, clear_policy_slot = 2, multi_policy_change = 3
};

struct SlotValuePair {
    Hash policy;
    Id slot;
    SlotValuePair(Hash, Id);
    bool operator==(const SlotValuePair&) const = default;

};

struct Player {
    const policies::Context& context;
    policies::PlayerPolicies& state;
    policies::Observer signal{};
    civics::Observer report{};
    // Bound to this player. Begin and end reporting block 0xd559f80d.
    std::function<void(Hash, bool begin)> block{};
};

struct World {
    Processor& turns;
    TurnEffects& effects;
    std::array<Player*, 64> players{};
    Player& Get(Id) const;
};

void WriteCommand(std::ostream&, Command);
void ReadCommand(std::istream&, Command&);

struct Message {
    static constexpr Hash type = 0xe57882af;
    Id player = -1;
    Command command = Command(-1);
    Id first = -1, second = -1;
    std::vector<Id> clear;
    std::vector<SlotValuePair> assign;

    Message();
    Message(Id player, Command, Id first, Id second);
    Message(Id player, Command, const std::vector<Id>&, const std::vector<SlotValuePair>&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<Message> CreateMessage();
    bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(const World&) const;

public:
    // XP2 declaration 0x203baa0
    // XP2 declaration 0x2d220f0
    void Destruct();
    // XP2 declaration 0x2d21f50
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

// Requests consult the cached active flag. All gameplay queries and dispatch
// consult the live player. The broadcast callback must consume or copy the message.
struct Cache {
    const World& world;
    CachedTurn turn;
    std::function<void(const Message&)> broadcast;

    bool RequestEnactPolicy(Hash, Id slot) const;
    bool RequestPolicyChanges(const std::vector<Id>&, const std::vector<SlotValuePair>&) const;
    bool RequestClearSlot(Id slot) const;
    bool RequestChangeGovernment(Hash) const;

    bool IsPolicyObsolete(Hash) const;
    bool CanSlotPolicy(Hash, Id slot) const;
    Id GetAnarchyTurns(Id government) const;
    Id GetAnarchyEndTurn() const;
    bool CanChangeGovernment(Hash) const;
    bool CanChangeGovernmentAtAll() const;
    bool CanProgress(Id civic) const;
    bool CivicCompletedThisTurn() const;
    Id GetCivicCompletedThisTurn() const;
    bool CivicUnlocksGovernment(Id civic) const;
    bool PolicyChangeMade() const;
    bool GovernmentChangeMade() const;
    Id GetCostToUnlockPolicies() const;
    bool GovernmentChangeConsidered() const;
    void SetGovernmentChangeConsidered(bool);

public:
    class Values;
    // XP2 declaration 0x27a1050
    int GetTurnsLeft() const;
    // XP2 declaration 0x27a1070
    bool HasCivic(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27a10b0
    // DWARF: const GameCore::Analysis::Civic::CivicPath & GetResearchQueue() const;
    const ::xp2::Type<"GameCore::Analysis::Civic::CivicPath"> & GetResearchQueue() const;
    // XP2 declaration 0x27a12e0
    int GetExtraTradeRouteTourismModifier() const;
    // XP2 declaration 0x27a1470
    GameCore::FixedPoint GetCulturalProgress(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27a1530
    bool CanTriggerBoost(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27a15e0
    bool HasBoostBeenTriggered(GameCore::TechTypes eCivic) const;
    // XP2 declaration 0x27a18b0
    bool IsCivicRevealed(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27ca080
    static void Construct(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27ca0b0
    void Destruct();
    // XP2 declaration 0x27ca0d0
    void Initialize(const GameCore::Player::Culture * pkCulture, bool bInitailizeChildObjects);
    // XP2 declaration 0x27ca0e0
    void Update(const GameCore::Player::Culture * pkCulture, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27ca140
    void Uninitialize();
    // XP2 declaration 0x27ca150
    // DWARF: static void Check(const GameCore::Player::Culture * pkCulture, const GameCore::Cache::Player::Culture::Values & kValues);
    static void Check(const GameCore::Player::Culture * pkCulture, const ::xp2::Type<"GameCore::Cache::Player::Culture::Values"> & kValues);
    // XP2 declaration 0x27ca1f0
    // DWARF: static void Fill(const GameCore::Player::Culture * pkCulture, GameCore::Cache::Player::Culture::Values & kValues);
    static void Fill(const GameCore::Player::Culture * pkCulture, ::xp2::Type<"GameCore::Cache::Player::Culture::Values"> & kValues);
    // XP2 declaration 0x27ca3f0
    // DWARF: static void GetTurnsLeftForCivics(const GameCore::Player::Culture * pkCulture, std::__1::vector<int, std::__1::allocator<int> > & rTurnsLeftForCivic, GameCore::FixedPoint xCultureYield);
    static void GetTurnsLeftForCivics(const GameCore::Player::Culture * pkCulture, ::xp2::Type<"std::__1::vector<int, std::__1::allocator<int> >"> & rTurnsLeftForCivic, GameCore::FixedPoint xCultureYield);
    // XP2 declaration 0x27ca470
    void Update(const GameCore::Cache::PlayerCulture::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27ca4d0
    static void Fill(const GameCore::Player::Culture * pkCulture, GameCore::PlayerCulture::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x27ca580
    GameCore::FixedPoint GetCultureYield() const;
    // XP2 declaration 0x27ca5a0
    // DWARF: std::__1::string GetCultureYieldToolTip() const;
    ::xp2::Type<"std::__1::string"> GetCultureYieldToolTip() const;
    // XP2 declaration 0x27ca5c0
    GameCore::FixedPoint GetLifetimeCulture() const;
    // XP2 declaration 0x27ca5e0
    int GetStaycationers() const;
    // XP2 declaration 0x27ca5f0
    int GetTouristsTo() const;
    // XP2 declaration 0x27ca600
    int GetTouristsFrom(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ca630
    // DWARF: Localization::String GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const;
    ::xp2::Type<"Localization::String"> GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ca670
    int GetTurnsUntilDominant(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ca6a0
    int GetTurnsUntilVictory() const;
    // XP2 declaration 0x27ca6d0
    int GetCurrentGovernment() const;
    // XP2 declaration 0x27ca6e0
    bool IsInAnarchy() const;
    // XP2 declaration 0x27ca6f0
    int GetNumPolicySlots() const;
    // XP2 declaration 0x27ca700
    int GetNumPolicySlotsOpen() const;
    // XP2 declaration 0x27ca710
    int GetNumPoliciesUnlocked() const;
    // XP2 declaration 0x27ca720
    bool IsPolicyUnlocked(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27ca780
    bool CanPolicyBeSlotted(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27ca840
    bool IsPolicyActive(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27ca890
    bool IsPolicyBanned(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27ca8e0
    GameCore::GovernmentSlotTypes GetSlotType(int iSlotIndex) const;
    // XP2 declaration 0x27ca920
    GameCore::PolicyTypes GetSlotPolicy(int iSlotIndex) const;
    // XP2 declaration 0x27caaf0
    int GetEnactPolicyCost(GameCore::HashID ePolicyHash) const;
    // XP2 declaration 0x27cab90
    bool IsGovernmentUnlocked(GameCore::HashID governmentHash) const;
    // XP2 declaration 0x27cac50
    int GetPolicyToUnlock(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x27cada0
    int GetProgressingCivic() const;
    // XP2 declaration 0x27cadb0
    int GetTurnsLeft(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27cade0
    int GetCultureCost(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27cafd0
    int GetFlatBonus(GameCore::GovernmentBonusTypes eBonus) const;
    // XP2 declaration 0x27caff0
    int GetIncrementingBonus(GameCore::GovernmentBonusTypes eBonus) const;
    // XP2 declaration 0x27cb000
    int GetIncrementingBonusInterval(GameCore::GovernmentBonusTypes eBonus) const;
    // XP2 declaration 0x27cb010
    int GetIncrementingBonusIncrement(GameCore::GovernmentBonusTypes eBonus) const;
    // XP2 declaration 0x27cb020
    int GetIncrementingBonusTurnsUntilNext(GameCore::GovernmentBonusTypes eBonus) const;
    // XP2 declaration 0x27cb030
    bool DoesLockExist(GameCore::PolicyTypes ePolicy) const;
    // XP2 declaration 0x27cb040
    bool DoesLockExist(GameCore::GovernmentTypes eGovernment) const;
    // XP2 declaration 0x27cb050
    int GetTouristsAt(int iPlotIndex) const;
    // XP2 declaration 0x27cb080
    // DWARF: Localization::String GetTourismTooltipAt(int iPlotIndex) const;
    ::xp2::Type<"Localization::String"> GetTourismTooltipAt(int iPlotIndex) const;
    // XP2 declaration 0x27cb0c0
    int GetTourismAt(int iPlotIndex) const;
    // XP2 declaration 0x27cb0f0
    bool IsDominantOver(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27cb120
    GameCore::BuildingTypes GetAutoThemedBuilding() const;
    // XP2 declaration 0x27cb150
    bool IsEverAutoThemable(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x27cb180
    // DWARF: void GetGreatWorksInCity(uint cityID, GameCore::Player::Culture::GreatWorkList & kList);
    void GetGreatWorksInCity(unsigned int cityID, ::xp2::Type<"GameCore::Player::Culture::GreatWorkList"> & kList);
};

void Bind(messages::Manager&, const World&);

} // namespace c6::civics_commands

namespace c6::civics_commands {

class Cache::Values {
public:
    // XP2 declaration 0x27cb1c0
    Values();
    // XP2 declaration 0x27cb300
    ~Values();
    // XP2 declaration 0x27cb360
    Cache::Values & Assign(const Cache::Values &);
private:
    xp2::Type<"GameCore::Cache::Player::Culture::Values::BoolArray"> m_abHasCivic;  // 0x0
    xp2::Type<"GameCore::Cache::Player::Culture::Values::BoolArray"> m_abCivicRevealed;  // 0x18
    xp2::Type<"GameCore::Cache::Player::Culture::Values::BoolArray"> m_abBoostTriggered;  // 0x30
    xp2::Type<"GameCore::Cache::Player::Culture::Values::BoolArray"> m_abCanTriggerBoost;  // 0x48
    xp2::Type<"GameCore::Cache::Player::Culture::Values::FixedPointArray"> m_axCulturalProgress;  // 0x60
    xp2::Type<"GameAttribute"> m_CultureYield;  // 0x78
    xp2::Type<"GameCore::Analysis::Civic::CivicPath"> m_kCivicsQueue;  // 0xd8
    xp2::Type<"GameCore::Cache::Player::Culture::Values::GovernmentSlots"> m_aActivePolicies;  // 0xf8
    xp2::Type<"GameCore::PlayerCulture::Reflection::Variants1"> m_Variants;  // 0x110
};

} // namespace c6::civics_commands
