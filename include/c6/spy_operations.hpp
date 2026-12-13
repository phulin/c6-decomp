#pragma once

#include "c6/espionage.hpp"
#include "c6/game_components.hpp"
#include "c6/modifiers.hpp"
#include "c6/unit_operations.hpp"

#include <array>

namespace c6 {
struct UnitStart;
struct DistrictWork;
namespace eras { struct GameEras; }
struct CityGold;
namespace influence { struct EnvoyOrders; }
namespace governors { struct Governors; struct Instance; }
namespace relics { struct Player; struct Buildings; struct Culture; }
namespace elimination { struct Captivity; }
namespace disaster_damage { struct Manager; }
namespace contact { struct Manager; }
namespace modifiers::collections { struct DiplomaticRoster; }
namespace found_city { struct Record; }
namespace teleport_operations { struct World; }
}

namespace c6::spy_operations {

namespace ops = skip_turn;
using unit_operations::Hash;
using unit_operations::Id;
using unit_operations::Registry;

struct EspionageRules final : components::Component {
    Hash last_read_version = 0;

    void Initialize() override;
    void InitializePostLoad() override;
    [[nodiscard]] Hash GetID() const;
};

struct DistrictMission {
    Id district, base_probability, level_change, enemy_change, enemy_level_change;
};

struct Types {
    const unit_operations::Definitions& definitions;
    // Turns column in the same collection order as the operation registry.
    std::vector<Id> turns;
    std::map<Hash, DistrictMission> missions{}; // By operation hash.
    std::vector<Id> district_travel{}; // TravelTime by district collection index.
    [[nodiscard]] Id GetTravelTime(Id district) const;
    [[nodiscard]] Id GetTypeIndex(Hash) const;
    [[nodiscard]] Id GetIndex(Hash) const;
    [[nodiscard]] Id GetTurns(Hash index) const;
};

struct Reduction {
    Id operation, amount;
    bool operator==(const Reduction&) const = default;
};

// The operation index is owned by the starting unit's live operation queue.
struct UnitEspionage {
    SpyUnit& spy;
    const Types& types;
    std::vector<Reduction> reductions{};
    Id end_turn = 0;
    PlotCoord destination{-9999, -9999};
    Id escape_route = -1, stolen_boost = -1, gold = 0, great_work = -1;
    bool escaping = false;

    struct Bonus { Id operation; bool offensive; Id amount; };
    std::vector<Bonus> bonuses{};
    Id boost_all = 0, nerf_all_enemies = 0, adjacent_level_boost = 0;
    bool counterspy_entire_city = false;
    Id establish_reduction = 0, escape_boost = 0;
    void Initialize();
    void Reset();
    void AddEspionageBonus(Hash operation, bool offensive, Id amount);
    void RemoveEspionageBonus(Hash operation, bool offensive, Id amount);
    void ChangeEscapeBoost(Id);
    void ChangeBoostAllSpies(Id);
    void ChangeNerfAllEnemySpies(Id);
    [[nodiscard]] Id GetEscapeBoost() const;
    [[nodiscard]] Id GetBoostAllSpies() const;
    [[nodiscard]] Id GetNerfAllEnemySpies() const;
    void ChangeEstablishInCityTimeReduction(Id);
    [[nodiscard]] Id GetEstablishInCityTimeReduction() const;
    void ChangeCounterSpyAdjacentLevelBoost(Id);
    [[nodiscard]] Id GetCounterSpyAdjacentLevelBoost() const;
    void SetCounterSpyEntireCity(bool);
    [[nodiscard]] bool IsCounterspyEntireCity() const;
    [[nodiscard]] Id GetEspionageBonus(Hash, bool offensive) const;
    void SetOperation(Hash);
    void AddEspionageTimeReduction(Hash, Id);
    void RemoveEspionageTimeReduction(Hash, Id);
    [[nodiscard]] Id GetEspionageTimeReduction(Hash) const;
    void SetOperationEndTurn(Id);
    [[nodiscard]] Id GetOperationEndTurn() const;
    void SetOperationEndDestination(PlotCoord);
    [[nodiscard]] PlotCoord GetOperationEndDestination() const;
    void SetIsEscaping(bool);
    [[nodiscard]] bool IsEscapingSpy() const;
    void SetEscapeRoute(Id);
    [[nodiscard]] Id GetEscapeRoute() const;
    void ChangeSiphonedGold(Id);
    [[nodiscard]] Id GetSiphonedGold() const;
    void SetStolenBoost(Id);
    [[nodiscard]] Id GetStolenBoost() const;
    void SetStolenGreatWork(Id);
    [[nodiscard]] Id GetStolenGreatWork() const;

#if 0 // XP2 scaffold
// GameCore::Unit::Espionage
public:
    // XP2 declaration 0x2c2d440
    GameCore::Unit::Espionage & operator=(const GameCore::Unit::Espionage &);
    // XP2 declaration 0x2c15f80  stock constructor
    UnitEspionage();
    // XP2 declaration 0x2c15fe0
    ~UnitEspionage();
    // No separate body
    void ChangeOperationEndTurn(int);
    // XP2 declaration 0x2c16680
    AutoVariableString toString() const;
    // No separate body
    int GetVisibilityReductionAllCities() const;
    // No separate body
    void ChangeVisibilityReductionAllCities(int);
    // XP2 declaration 0x2c16490
    Localization::String GetLootName() const;
    // XP2 declaration 0x2c16600
    Localization::String GetPursuingSpyName() const;
#endif // XP2 scaffold
};

// Supply resolved modifier arguments. Numeric arguments use signed Q8.
struct AdjustCitySpyBonus {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(found_city::Record&) const;
    bool Remove(found_city::Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitySpyBonus
public:
    // XP2 declaration 0x24314a0
    virtual ~AdjustCitySpyBonus();  // virtual slot 0
    // XP2 declaration 0x24789f0
    AdjustCitySpyBonus();
    // XP2 declaration 0x2347b30
    static const char * GetTypeName();
    // XP2 declaration 0x2347b40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDistrictWithinOneHexEspionageDefenseBonus {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(DistrictWork&) const;
    bool Remove(DistrictWork&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus
public:
    // XP2 declaration 0x24319e0
    virtual ~AdjustDistrictWithinOneHexEspionageDefenseBonus();  // virtual slot 0
    // XP2 declaration 0x2484ed0
    AdjustDistrictWithinOneHexEspionageDefenseBonus();
    // XP2 declaration 0x234add0
    static const char * GetTypeName();
    // XP2 declaration 0x234ade0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantSpy {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(PlayerEspionage&) const;
    bool Remove(PlayerEspionage&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantSpy
public:
    // XP2 declaration 0x2434880
    virtual ~GrantSpy();  // virtual slot 0
    // XP2 declaration 0x24eef40
    GrantSpy();
    // XP2 declaration 0x236d170
    static const char * GetTypeName();
    // XP2 declaration 0x236d180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerSpyBonus {
    Id amount = 0;
    bool offense = true;
    bool Initialize(Id amount_q8 = 0, bool offensive = true);
    bool Apply(PlayerEspionage&) const;
    bool Remove(PlayerEspionage&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerSpyBonus
public:
    // XP2 declaration 0x2432350
    virtual ~AdjustPlayerSpyBonus();  // virtual slot 0
    // XP2 declaration 0x249c4d0
    AdjustPlayerSpyBonus();
    // XP2 declaration 0x2350050
    static const char * GetTypeName();
    // XP2 declaration 0x2350060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerStealTechBoosts {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(PlayerEspionage&) const;
    bool Remove(PlayerEspionage&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerStealTechBoosts
public:
    // XP2 declaration 0x2432370
    virtual ~AdjustPlayerStealTechBoosts();  // virtual slot 0
    // XP2 declaration 0x249ca30
    AdjustPlayerStealTechBoosts();
    // XP2 declaration 0x23501a0
    static const char * GetTypeName();
    // XP2 declaration 0x23501b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerCounterSpyYieldAwardPerLevel {
    Id yield = -1, amount = 0, per_levels = 0;
    bool Initialize(Id yield_index = -1, Id amount_q8 = 0, Id per_levels_q8 = 0);
    bool Apply(PlayerEspionage&) const;
    bool Remove(PlayerEspionage&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel
public:
    // XP2 declaration 0x2432000
    virtual ~AdjustPlayerCounterSpyYieldAwardPerLevel();  // virtual slot 0
    // XP2 declaration 0x2493c20
    AdjustPlayerCounterSpyYieldAwardPerLevel();
    // XP2 declaration 0x234e360
    static const char * GetTypeName();
    // XP2 declaration 0x234e370
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTargetCitySpyYieldPercent {
    Id yield = -1, percent = 0;
    bool Initialize(Id yield_index = -1, Id percent_q8 = 0);
    bool Apply(PlayerEspionage&) const;
    bool Remove(PlayerEspionage&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTargetCitySpyYieldPercent
public:
    // XP2 declaration 0x24323f0
    virtual ~AdjustPlayerTargetCitySpyYieldPercent();  // virtual slot 0
    // XP2 declaration 0x249d560
    AdjustPlayerTargetCitySpyYieldPercent();
    // XP2 declaration 0x2350990
    static const char * GetTypeName();
    // XP2 declaration 0x23509a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustSpyOperationChance {
    Hash operation = UINT32_MAX;
    bool offensive = true;
    Id amount = 0;
    bool Initialize(Hash type = UINT32_MAX, Id amount_q8 = 0, bool offense = true);
    bool Apply(UnitEspionage&) const;
    bool Remove(UnitEspionage&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyOperationChance
public:
    // XP2 declaration 0x24329e0
    virtual ~AdjustSpyOperationChance();  // virtual slot 0
    // XP2 declaration 0x24ac4a0
    AdjustSpyOperationChance();
    // XP2 declaration 0x2354350
    static const char * GetTypeName();
    // XP2 declaration 0x2354360
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustSpyOperationTime {
    Hash operation = UINT32_MAX;
    Id reduction = 0;
    bool Initialize(Hash type = UINT32_MAX, Id reduction_percent_q8 = 0);
    bool Apply(UnitEspionage&) const;
    bool Remove(UnitEspionage&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyOperationTime
public:
    // XP2 declaration 0x2432a00
    virtual ~AdjustSpyOperationTime();  // virtual slot 0
    // XP2 declaration 0x24aca00
    AdjustSpyOperationTime();
    // XP2 declaration 0x23544c0
    static const char * GetTypeName();
    // XP2 declaration 0x23544d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustSpyOffensiveOperationTime {
    Id reduction = 0;
    bool Initialize(Id reduction_percent_q8 = 0);
    bool Apply(UnitEspionage&) const;
    bool Remove(UnitEspionage&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyOffensiveOperationTime
public:
    // XP2 declaration 0x2436410
    virtual ~AdjustSpyOffensiveOperationTime();  // virtual slot 0
    // XP2 declaration 0x2592210
    AdjustSpyOffensiveOperationTime();
    // XP2 declaration 0x23a8720
    static const char * GetTypeName();
    // XP2 declaration 0x23a8730
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustEscapeBoost {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(UnitEspionage&) const;
    bool Remove(UnitEspionage&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustEscapeBoost
public:
    // XP2 declaration 0x2431ae0
    virtual ~AdjustEscapeBoost();  // virtual slot 0
    // XP2 declaration 0x24879d0
    AdjustEscapeBoost();
    // XP2 declaration 0x234b5c0
    static const char * GetTypeName();
    // XP2 declaration 0x234b5d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustBoostAllSpies {
    Id amount = 0;
    bool defense = false;
    bool Initialize(Id amount_q8 = 0, bool defensive = false);
    bool Apply(UnitEspionage&) const;
    bool Remove(UnitEspionage&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBoostAllSpies
public:
    // XP2 declaration 0x2437510
    virtual ~AdjustBoostAllSpies();  // virtual slot 0
    // XP2 declaration 0x25e79e0
    AdjustBoostAllSpies();
    // XP2 declaration 0x23ce190
    static const char * GetTypeName();
    // XP2 declaration 0x23ce1a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustSpyEstablishTime {
    Id reduction = 0;
    bool Initialize(Id reduction_percent_q8 = 0);
    bool Apply(UnitEspionage&) const;
    bool Remove(UnitEspionage&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyEstablishTime
public:
    // XP2 declaration 0x24329c0
    virtual ~AdjustSpyEstablishTime();  // virtual slot 0
    // XP2 declaration 0x24abf40
    AdjustSpyEstablishTime();
    // XP2 declaration 0x2354250
    static const char * GetTypeName();
    // XP2 declaration 0x2354260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustSpyCounterspyAdjacentLevelBoost {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(UnitEspionage&) const;
    bool Remove(UnitEspionage&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost
public:
    // XP2 declaration 0x2438320
    virtual ~AdjustSpyCounterspyAdjacentLevelBoost();  // virtual slot 0
    // XP2 declaration 0x260cd20
    AdjustSpyCounterspyAdjacentLevelBoost();
    // XP2 declaration 0x23d6c20
    static const char * GetTypeName();
    // XP2 declaration 0x23d6c30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustSpyCounterspyEntireCity {
    bool enabled = true;
    bool Initialize(bool entire_city = true);
    bool Apply(UnitEspionage&) const;
    bool Remove(UnitEspionage&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpyCounterspyEntireCity
public:
    // XP2 declaration 0x2438340
    virtual ~AdjustSpyCounterspyEntireCity();  // virtual slot 0
    // XP2 declaration 0x260d280
    AdjustSpyCounterspyEntireCity();
    // XP2 declaration 0x23d6d20
    static const char * GetTypeName();
    // XP2 declaration 0x23d6d30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct RebellionTag {
    Id level, num_created;
    Hash tag;
    std::optional<Hash> forbidden{};
};

[[nodiscard]] bool AreAnyPillaged(const found_city::Record&, Id type);
[[nodiscard]] bool HasSlotForGreatWork(const relics::Player&, Id work);
Id RemoveGreatWork(relics::Buildings&, Id work, const relics::Culture&);

// Signed whole values from the seven XP1 mission parameters.
struct CityMissionRules {
    Id base_envoys = 0, level_envoys = 0;
    Id base_loyalty = 0, level_loyalty = 0, base_identity = 0, level_identity = 0;
    Id base_turns = 0;
    [[nodiscard]] Id ScandalBaseEnvoysRemoved() const;
    [[nodiscard]] Id ScandalLevelEnvoysRemoved() const;
    [[nodiscard]] Id UnrestBaseLoyaltyChange() const;
    [[nodiscard]] Id UnrestLevelLoyaltyChange() const;
    [[nodiscard]] Id UnrestBaseIdentityChange() const;
    [[nodiscard]] Id UnrestLevelIdentityChange() const;
    [[nodiscard]] Id NeutralizeGovernorBaseTurns() const;
};

enum class DisplacementReason : Id { none = -1, city_captured = 0, alliance = 1 };

struct EscapeRules {
    Id base_chance = 0, level_boost = 0, counterspy_modifier = 0, police_modifier = 0;
    [[nodiscard]] Id BaseChance() const;
    [[nodiscard]] Id LevelBoost() const;
    [[nodiscard]] Id CounterspyLevelModifier() const;
    [[nodiscard]] Id PoliceCorrectModifier() const;
};

struct World {
    const teleport_operations::World& placement;
    contact::Manager& contacts;
    const Types& types;
    const Registry& registry;
    Id dominance_reduction, duration_multiplier;
    std::map<Id, PlayerEspionage&> players{};
    std::map<Id, std::map<Hash, UnitEspionage>> units{};
    // Optional override when placement loses the owning city or district.
    std::function<void(Hash operation, ops::Manager&)> kill{};

    // Live city loss accounts and defense modifiers. Use stable city and district records.
    std::map<Id, elimination::Captivity&> captivity{};
    std::map<const found_city::Record*, CityGold&> city_gold{};
    std::map<Id, std::vector<const DistrictWork*>> districts{};
    requirements::Signal<Id, const found_city::Record&> city_captured{};
    requirements::Signal<Id> player_destroyed{};
    std::map<Hash, requirements::Signal<Id, const found_city::Record*, bool>> mission_success{};
    EscapeRules escape_rules{};
    Id source_bonus = 0, max_level = 0;
    disaster_damage::Manager* damage = nullptr;
    eras::GameEras* eras = nullptr;
    // Siphon Funds, Disrupt Rocketry and Recruit Partisans check duplicates only with output.
    std::vector<Hash>* target_plots = nullptr;
    std::function<ops::Manager&(Id, Hash)> manager{};
    std::function<void(Hash operation, Id owner, WorkerCityID, bool detected)> signal{};
    std::function<void(Id owner, WorkerCityID, bool)> capture_signal{};
    std::function<void(Hash event, Hash subtype, Id owner, Id other, Id index)> casualty_report{};
    std::function<void(Id target, Id owner)> incursion_signal{};

    // Bind both players to the same culture manager and live city identities.
    std::map<Id, relics::Player&> culture{};

    std::vector<RebellionTag> rebellion_tags{}; // Unit_RebellionTags in definition order.
    // Supply the type index for each creation attempt, or -1 for no selection.
    std::function<Id(Id city_owner, Hash required, std::span<const Hash> excluded)> partisan_type{};
    std::function<void(initialization::StartingUnit&, bool)> partisan_created{};
    Id SpawnRebelPartisans(const found_city::Record&, Id level, const Map::Plot*);

    CityMissionRules city_rules{};
    influence::EnvoyOrders* envoys = nullptr;
    std::map<Id, governors::Governors&> governors{};
    [[nodiscard]] bool IsMinor(Id player) const;

    void BindVisibility() const;
    void BindAllianceDisplacement();
    [[nodiscard]] UnitEspionage& unit(const ops::Manager&);
    [[nodiscard]] Id GetSpyingOnLevel(Id player, Id target) const;
    [[nodiscard]] Id GetSpyNameIndex(Id player, Id target) const;
    [[nodiscard]] bool DoesPlayerHaveMissionUnderwayAt(Id player, Id operation, PlotCoord) const;
    [[nodiscard]] bool IsCityCenterContaminated(const found_city::Record*) const;
    [[nodiscard]] Id GetTimeToComplete(Hash, const ops::Manager&) const;
    [[nodiscard]] Id GetTravelTime(const ops::Manager*, const found_city::Record*) const;
    [[nodiscard]] Id GetEstablishInCityTime(const ops::Manager*, const found_city::Record*) const;
    void JumpToDistrict(ops::Manager&, Id district);
    [[nodiscard]] bool IsRequiredDistrictContaminated(const found_city::Record*, Id) const;
    [[nodiscard]] UnitEspionage* GetCounterSpy(PlotCoord);
    [[nodiscard]] Id GetPromotionGlobalOffenseBonus(Id player) const;
    [[nodiscard]] Id GetPromotionGlobalDefenseBonus(Id player) const;
    [[nodiscard]] Id ComputeNeededDieRoll(Hash, const ops::Manager&, const UnitEspionage*, PlotCoord) const;
    [[nodiscard]] static Id GetNumRollsForResult(Id low, Id high);
    [[nodiscard]] std::array<Id, 6> GetResultsArray(Hash, const ops::Manager&, const UnitEspionage*, PlotCoord) const;
    // Q8 fraction. The operation can be a collection index or a hash.
    [[nodiscard]] Id GetResultProbability(Id result, Hash, const ops::Manager&,
                                          const UnitEspionage*, PlotCoord) const;
    [[nodiscard]] Id GetEspionageResult(Hash, const ops::Manager&, const UnitEspionage*) const;
    [[nodiscard]] Id ComputeEscapeNeededDieRoll(const UnitEspionage&, const UnitEspionage*, bool police) const;
    [[nodiscard]] std::array<Id, 6> GetEscapeResultsArray(const UnitEspionage&, const UnitEspionage*, bool police) const;
    [[nodiscard]] Id GetEscapeResult(const UnitEspionage&, const UnitEspionage*, bool police) const;
    [[nodiscard]] bool ArePoliceInPosition(const ops::Manager&) const;
    void AwardLoot(ops::Manager&);
    void ResolveEscape(ops::Manager&);
    void LevelUpSpy(ops::Manager&);
    void ResetFailedSpy(Hash, ops::Manager&);
    void AwardCounterYield(const UnitEspionage*, Id target) const;
    void AddEspionageIncursion(Id target, Id player, Id turn);
    void KillSpy(Hash, ops::Manager&, const UnitEspionage*);
    void CaptureSpy(Hash, ops::Manager&, const UnitEspionage*);
    void RewardCounterSpy(Hash, Id result, ops::Manager&);
    void JumpToCityCenter(ops::Manager&, Hash operation);
    void ResetSpyData(ops::Manager&);
    void DisplaceSpiesOnAlliance(const found_city::Record*, Id player);
    void DisplacePlayerSpiesFromCity(const found_city::Record*, Id player, DisplacementReason);
    void DisplaceSpiesOnCityCapture(const found_city::Record*);
    void DisplaceSpiesOnCityDestroy(const found_city::Record*);
    void AbortMission(Hash operation, ops::Manager&);

#if 0 // XP2 scaffold
// GameCore::Rules::Espionage::Instance
public:
    // XP2 declaration 0x2bea4f0
    virtual ~World();  // virtual slot 0
    // XP2 declaration 0x2be62b0
    World();
    // XP2 declaration 0x2be6280
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2be62a0
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2be6320
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2be62e0
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2be62f0
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
    // XP2 declaration 0x2be6a80
    Localization::String BuildOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy, Localization::String szRewardText);
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Espionage::Shared::Instance
public:
    // XP2 declaration 0x26ae230
    World();
#endif // XP2 scaffold
};

struct KillEmergencyTargetSpyInCity {
    modifiers::Object owner{};
    bool Initialize(modifiers::Object);
    bool Apply(World&, modifiers::collections::DiplomaticRoster&, const found_city::Record&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::KillEmergencyTargetSpyInCity
public:
    // XP2 declaration 0x2436dc0
    // XP2 declaration 0x2436df0
    virtual ~KillEmergencyTargetSpyInCity();  // virtual slot 0
    // XP2 declaration 0x25a1f70
    KillEmergencyTargetSpyInCity();
    // XP2 declaration 0x23aea40
    static const char * GetTypeName();
    // XP2 declaration 0x23aea50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

// Connect the active spy handlers to UnitStart, preserving the previous fallback.
void BindTurnStart(UnitStart&);
void PopFront(std::vector<ops::Node>&);

struct SpyBaseHandler : ops::BaseHandler {
    World& world;
    SpyBaseHandler(World&, Hash);
    using ops::BaseHandler::CanStart;
    // Only Gain Sources and Listening Post accept null actors in a query.
    bool CanStart(const ops::Manager*, const ops::Operation&, std::optional<PlotCoord>, bool) const;
    virtual bool TurnStartCheck(ops::Manager*) const = 0;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyBaseHandler
public:
    // XP2 declaration 0x2dadb20
    virtual ~SpyBaseHandler();  // virtual slot 0
#endif // XP2 scaffold
};

struct SpyGainSources : SpyBaseHandler {
    explicit SpyGainSources(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyGainSources> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    virtual void ResolveOperation(ops::Manager&) const;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyGainSources
public:
    // XP2 declaration 0x2db00a0
    virtual ~SpyGainSources();  // virtual slot 0
    // XP2 declaration 0x2dafb90
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;  // virtual slot 20
    // XP2 declaration 0x2dafc50
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;  // virtual slot 21
#endif // XP2 scaffold
};

struct SpyListeningPost : SpyBaseHandler {
    explicit SpyListeningPost(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyListeningPost> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    virtual void ResolveOperation(ops::Manager&) const;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyListeningPost
public:
    // XP2 declaration 0x2db1c20
    virtual ~SpyListeningPost();  // virtual slot 0
    // XP2 declaration 0x2db1a90
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;  // virtual slot 20
    // XP2 declaration 0x2db1af0
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;  // virtual slot 21
#endif // XP2 scaffold
};

struct SpySabotageProduction : SpyBaseHandler {
    explicit SpySabotageProduction(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpySabotageProduction> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    virtual void ResolveOperation(ops::Manager&) const;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;
    [[nodiscard]] bool HasBuildingToPillage(const found_city::Record*) const;
    void PillageAllBuildingsInTile(ops::Manager&) const;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpySabotageProduction
public:
    // XP2 declaration 0x2db35a0
    virtual ~SpySabotageProduction();  // virtual slot 0
    // XP2 declaration 0x2db2ac0
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;  // virtual slot 20
    // XP2 declaration 0x2db2b80
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;  // virtual slot 21
#endif // XP2 scaffold
};

struct SpyDisruptRocketry : SpyBaseHandler {
    explicit SpyDisruptRocketry(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyDisruptRocketry> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    virtual void ResolveOperation(ops::Manager&) const;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyDisruptRocketry
public:
    // XP2 declaration 0x2daf6f0
    virtual ~SpyDisruptRocketry();  // virtual slot 0
    // XP2 declaration 0x2daec10
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;  // virtual slot 20
    // XP2 declaration 0x2daecd0
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;  // virtual slot 21
#endif // XP2 scaffold
};

struct SpyGreatWorkHeist : SpyBaseHandler {
    explicit SpyGreatWorkHeist(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyGreatWorkHeist> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    virtual void ResolveOperation(ops::Manager&) const;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;
    [[nodiscard]] Id FindBestGreatWorkToSteal(Id owner, const DistrictWork*) const;
    [[nodiscard]] virtual Id HasGreatWorkToSteal(const ops::Manager&, const found_city::Record*) const;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyGreatWorkHeist
public:
    // XP2 declaration 0x2db1360
    virtual ~SpyGreatWorkHeist();  // virtual slot 0
    // XP2 declaration 0x2db0730
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;  // virtual slot 20
    // XP2 declaration 0x2db07f0
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;  // virtual slot 21
#endif // XP2 scaffold
};

struct SpyRecruitPartisans : SpyBaseHandler {
    explicit SpyRecruitPartisans(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyRecruitPartisans> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    virtual void ResolveOperation(ops::Manager&) const;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;
    virtual void PillageAllBuildingsInTile(ops::Manager&) const;
    [[nodiscard]] virtual bool HasDistrictsToRecruit(const found_city::Record*) const;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyRecruitPartisans
public:
    // XP2 declaration 0x2db2490
    virtual ~SpyRecruitPartisans();  // virtual slot 0
    // XP2 declaration 0x2db2210
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;  // virtual slot 20
    // XP2 declaration 0x2db22d0
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;  // virtual slot 21
#endif // XP2 scaffold
};

struct SpySiphonFunds : SpyBaseHandler {
    explicit SpySiphonFunds(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpySiphonFunds> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    virtual void ResolveOperation(ops::Manager&) const;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpySiphonFunds
public:
    // XP2 declaration 0x2db4590
    virtual ~SpySiphonFunds();  // virtual slot 0
    // XP2 declaration 0x2db3c60
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;  // virtual slot 20
    // XP2 declaration 0x2db3d40
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;  // virtual slot 21
#endif // XP2 scaffold
};

struct SpyStealTechBoost : SpyBaseHandler {
    explicit SpyStealTechBoost(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyStealTechBoost> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    virtual void ResolveOperation(ops::Manager&) const;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;
    [[nodiscard]] static Id FindBestBoostToSteal(const Registry&, Id owner, Id target);
    [[nodiscard]] virtual Id BestBoostToSteal(Id owner, Id target) const;
    Id StealBoosts(ops::Manager&) const;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyStealTechBoost
public:
    // XP2 declaration 0x2db58d0
    virtual ~SpyStealTechBoost();  // virtual slot 0
    // XP2 declaration 0x2db4c80
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;  // virtual slot 20
    // XP2 declaration 0x2db4d40
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;  // virtual slot 21
#endif // XP2 scaffold
};

struct SpyTravelNewCity : SpyBaseHandler {
    explicit SpyTravelNewCity(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyTravelNewCity> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    unit_operations::SingleLocation* EditParameters(ops::Parameters*) const;
    const unit_operations::SingleLocation* GetParameters(const ops::Parameters*) const;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    static bool MakeRequest(const Registry&, PlotCoord, ops::Request&);
    [[nodiscard]] bool CanUnitEverTeleport(const ops::Manager*) const;
    [[nodiscard]] virtual bool IsValidTeleportDestination(const ops::Manager*, PlotCoord) const;

protected:
    bool CheckTargets(const ops::Manager&, const ops::Operation&) const;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyTravelNewCity
public:
    // XP2 declaration 0x2db6370
    virtual ~SpyTravelNewCity();  // virtual slot 0
#endif // XP2 scaffold
};

struct SpyCounterspy : SpyBaseHandler {
    explicit SpyCounterspy(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyCounterspy> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    std::shared_ptr<ops::Parameters> MakeParameters() const override;
    unit_operations::SingleLocation* EditParameters(ops::Parameters*) const;
    const unit_operations::SingleLocation* GetParameters(const ops::Parameters*) const;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;
    virtual void ResolveOperation(ops::Manager*) const;
    [[nodiscard]] bool IsValidTeleportDestination(const ops::Manager*, PlotCoord) const;

protected:
    bool CheckTargets(const ops::Manager&, const ops::Operation&, PlotCoord origin, bool expansion) const;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::SpyCounterspy
public:
    // XP2 declaration 0x2dae5a0
    virtual ~SpyCounterspy();  // virtual slot 0
#endif // XP2 scaffold
};

namespace xp1 {
struct SpyFabricateScandal final : SpyBaseHandler {
    explicit SpyFabricateScandal(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyFabricateScandal> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    void ResolveOperation(ops::Manager&) const;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;

    struct PlayerEnvoyRecord {
        Id received, removed, player;
        [[nodiscard]] Id GetEnvoys() const;
    };
    [[nodiscard]] bool HasEnvoysToRemove(const ops::Manager&, const found_city::Record*) const;
    std::vector<Id> RemoveGovernors(const ops::Manager&, const found_city::Record&) const;
    std::vector<Id> RemoveEnvoys(const ops::Manager&, const found_city::Record&) const;
    std::vector<Id> DistributeEnvoyRemoval(Id target, Id spy_owner, Id amount) const;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyFabricateScandal
public:
    // XP2 declaration 0x2dbce40
    virtual ~SpyFabricateScandal();  // virtual slot 0
    // XP2 declaration 0x2dbb2e0
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;  // virtual slot 20
    // XP2 declaration 0x2dbb3a0
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;  // virtual slot 21
#endif // XP2 scaffold
};

struct SpyFomentUnrest final : SpyBaseHandler {
    explicit SpyFomentUnrest(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyFomentUnrest> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    void ResolveOperation(ops::Manager&) const;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;

    void ResolveFomentUnrest(const ops::Manager&, found_city::Record*) const;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyFomentUnrest
public:
    // XP2 declaration 0x2dbde70
    virtual ~SpyFomentUnrest();  // virtual slot 0
    // XP2 declaration 0x2dbd2c0
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;  // virtual slot 20
    // XP2 declaration 0x2dbd380
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;  // virtual slot 21
#endif // XP2 scaffold
};

struct SpyNeutralizeGovernor final : SpyBaseHandler {
    explicit SpyNeutralizeGovernor(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyNeutralizeGovernor> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    void ResolveOperation(ops::Manager&) const;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;

    [[nodiscard]] const governors::Instance* GetEnemyGovernor(const found_city::Record*) const;
    [[nodiscard]] Id GetNeutralizationDuration(const ops::Manager&) const;
    const governors::Instance* NeutralizeGovernor(const found_city::Record*, const ops::Manager&, Id turns) const;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor
public:
    // XP2 declaration 0x2dbf9c0
    virtual ~SpyNeutralizeGovernor();  // virtual slot 0
    // XP2 declaration 0x2dbed80
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;  // virtual slot 20
    // XP2 declaration 0x2dbee40
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;  // virtual slot 21
#endif // XP2 scaffold
};

struct SpyGainSources final : spy_operations::SpyGainSources {
    explicit SpyGainSources(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyGainSources> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyGainSources
public:
    // XP2 declaration 0x2dbe170
    virtual ~SpyGainSources();  // virtual slot 0
#endif // XP2 scaffold
};

struct SpyListeningPost final : spy_operations::SpyListeningPost {
    explicit SpyListeningPost(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyListeningPost> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyListeningPost
public:
    // XP2 declaration 0x2dbe8b0
    virtual ~SpyListeningPost();  // virtual slot 0
#endif // XP2 scaffold
};
struct SpySabotageProduction final : spy_operations::SpySabotageProduction {
    explicit SpySabotageProduction(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpySabotageProduction> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpySabotageProduction
public:
    // XP2 declaration 0x2dc0cc0
    virtual ~SpySabotageProduction();  // virtual slot 0
#endif // XP2 scaffold
};

struct SpyDisruptRocketry final : spy_operations::SpyDisruptRocketry {
    explicit SpyDisruptRocketry(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyDisruptRocketry> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyDisruptRocketry
public:
    // XP2 declaration 0x2dbae50
    virtual ~SpyDisruptRocketry();  // virtual slot 0
#endif // XP2 scaffold
};

struct SpyGreatWorkHeist final : spy_operations::SpyGreatWorkHeist {
    explicit SpyGreatWorkHeist(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyGreatWorkHeist> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyGreatWorkHeist
public:
    // XP2 declaration 0x2dbe5e0
    virtual ~SpyGreatWorkHeist();  // virtual slot 0
#endif // XP2 scaffold
};

struct SpyRecruitPartisans final : spy_operations::SpyRecruitPartisans {
    explicit SpyRecruitPartisans(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyRecruitPartisans> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void ResolveOperation(ops::Manager&) const override;
    void PillageAllBuildingsInTile(ops::Manager&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyRecruitPartisans
public:
    // XP2 declaration 0x2dc08b0
    virtual ~SpyRecruitPartisans();  // virtual slot 0
#endif // XP2 scaffold
};

struct SpySiphonFunds final : spy_operations::SpySiphonFunds {
    explicit SpySiphonFunds(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpySiphonFunds> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpySiphonFunds
public:
    // XP2 declaration 0x2dc10d0
    virtual ~SpySiphonFunds();  // virtual slot 0
#endif // XP2 scaffold
};

struct SpyStealTechBoost final : spy_operations::SpyStealTechBoost {
    explicit SpyStealTechBoost(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyStealTechBoost> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    Id BestBoostToSteal(Id owner, Id target) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyStealTechBoost
public:
    // XP2 declaration 0x2dc15c0
    virtual ~SpyStealTechBoost();  // virtual slot 0
#endif // XP2 scaffold
};

struct SpyTravelNewCity final : spy_operations::SpyTravelNewCity {
    explicit SpyTravelNewCity(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyTravelNewCity> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    bool IsValidTeleportDestination(const ops::Manager*, PlotCoord) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyTravelNewCity
public:
    // XP2 declaration 0x2dc1bf0
    virtual ~SpyTravelNewCity();  // virtual slot 0
#endif // XP2 scaffold
};

struct SpyCounterspy final : spy_operations::SpyCounterspy {
    explicit SpyCounterspy(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyCounterspy> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP1::SpyCounterspy
public:
    // XP2 declaration 0x2dbaa30
    virtual ~SpyCounterspy();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace xp1

namespace xp2 {

struct SpyBreachDam final : SpyBaseHandler {
    explicit SpyBreachDam(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyBreachDam> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    void ResolveOperation(ops::Manager&) const;
    void ResolveBreachDam(ops::Manager&, const found_city::Record*) const;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;
    [[nodiscard]] bool HasDamToBreach(const ops::Manager&, const found_city::Record*) const;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::SpyBreachDam
public:
    // XP2 declaration 0x2dc9ef0
    virtual ~SpyBreachDam();  // virtual slot 0
    // XP2 declaration 0x2dc9290
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;  // virtual slot 20
    // XP2 declaration 0x2dc9350
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;  // virtual slot 21
#endif // XP2 scaffold
};

} // namespace xp2
} // namespace c6::spy_operations

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2be6270
// DWARF Rules_Espionage.cpp:56; GameCore::Rules::Espionage::Get()
GameCore::Rules::Espionage::Instance & GameCore::Rules::Espionage::Get();
#endif // XP2 scaffold: outside stock declarations
