#pragma once

#include "Localization/String.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Game/Components.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

#include <array>

namespace Simulation {
struct UnitStart;
struct DistrictWork;
}

namespace GameCore::Game { struct Eras; }
namespace GameCore::City { struct Gold; }
namespace Simulation::Influence { struct EnvoyOrders; }
namespace GameCore::Player { struct Governors; }
namespace GameCore::Governor { struct Instance; }
namespace Simulation::Relics { struct Player; struct Buildings; struct Culture; }
namespace Simulation::Elimination { struct Captivity; }
namespace GameCore::Game { struct RandomEvents; }
namespace Simulation::Contact { struct Manager; }
namespace Simulation::Modifiers::Collections { struct DiplomaticRoster; }
namespace GameCore::City { struct Instance; }
namespace Simulation::TeleportOperations { struct World; }

namespace Simulation::SpyOperations {

namespace ops = SkipTurn;
using UnitOperations::Hash;
using UnitOperations::Id;
using UnitOperations::Registry;

struct EspionageRules final : Components::Component {
    static EspionageRules* Get(const GameCore::Rules::Manager&);
    Hash last_read_version = 0;

    void Initialize() override;
    void InitializePostLoad() override;
    [[nodiscard]] Hash GetID() const;
};

struct DistrictMission {
    Id district, base_probability, level_change, enemy_change, enemy_level_change;
};

struct Types {
    const UnitOperations::Definitions& definitions;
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

}

namespace GameCore::Unit {

// The operation index is owned by the starting unit's live operation queue.
struct Espionage {
    Espionage(Simulation::SpyUnit&, const Simulation::SpyOperations::Types&);
    Simulation::SpyUnit& spy;
    const Simulation::SpyOperations::Types& types;
    std::vector<Simulation::SpyOperations::Reduction> reductions{};
    Simulation::SpyOperations::Id end_turn = 0;
    Simulation::PlotCoord destination{-9999, -9999};
    Simulation::SpyOperations::Id escape_route = -1, stolen_boost = -1, gold = 0, great_work = -1;
    bool escaping = false;

    struct Bonus { Simulation::SpyOperations::Id operation; bool offensive; Simulation::SpyOperations::Id amount; };
    std::vector<Bonus> bonuses{};
    Simulation::SpyOperations::Id boost_all = 0, nerf_all_enemies = 0, adjacent_level_boost = 0;
    bool counterspy_entire_city = false;
    Simulation::SpyOperations::Id establish_reduction = 0, escape_boost = 0;
    void Initialize();
    void Reset();
    void AddEspionageBonus(Simulation::SpyOperations::Hash operation, bool offensive, Simulation::SpyOperations::Id amount);
    void RemoveEspionageBonus(Simulation::SpyOperations::Hash operation, bool offensive, Simulation::SpyOperations::Id amount);
    void ChangeEscapeBoost(Simulation::SpyOperations::Id);
    void ChangeBoostAllSpies(Simulation::SpyOperations::Id);
    void ChangeNerfAllEnemySpies(Simulation::SpyOperations::Id);
    [[nodiscard]] Simulation::SpyOperations::Id GetEscapeBoost() const;
    [[nodiscard]] Simulation::SpyOperations::Id GetBoostAllSpies() const;
    [[nodiscard]] Simulation::SpyOperations::Id GetNerfAllEnemySpies() const;
    void ChangeEstablishInCityTimeReduction(Simulation::SpyOperations::Id);
    [[nodiscard]] Simulation::SpyOperations::Id GetEstablishInCityTimeReduction() const;
    void ChangeCounterSpyAdjacentLevelBoost(Simulation::SpyOperations::Id);
    [[nodiscard]] Simulation::SpyOperations::Id GetCounterSpyAdjacentLevelBoost() const;
    void SetCounterSpyEntireCity(bool);
    [[nodiscard]] bool IsCounterspyEntireCity() const;
    [[nodiscard]] Simulation::SpyOperations::Id GetEspionageBonus(Simulation::SpyOperations::Hash, bool offensive) const;
    void SetOperation(Simulation::SpyOperations::Hash);
    void AddEspionageTimeReduction(Simulation::SpyOperations::Hash, Simulation::SpyOperations::Id);
    void RemoveEspionageTimeReduction(Simulation::SpyOperations::Hash, Simulation::SpyOperations::Id);
    [[nodiscard]] Simulation::SpyOperations::Id GetEspionageTimeReduction(Simulation::SpyOperations::Hash) const;
    void SetOperationEndTurn(Simulation::SpyOperations::Id);
    [[nodiscard]] Simulation::SpyOperations::Id GetOperationEndTurn() const;
    void SetOperationEndDestination(Simulation::PlotCoord);
    [[nodiscard]] Simulation::PlotCoord GetOperationEndDestination() const;
    void SetIsEscaping(bool);
    [[nodiscard]] bool IsEscapingSpy() const;
    void SetEscapeRoute(Simulation::SpyOperations::Id);
    [[nodiscard]] Simulation::SpyOperations::Id GetEscapeRoute() const;
    void ChangeSiphonedGold(Simulation::SpyOperations::Id);
    [[nodiscard]] Simulation::SpyOperations::Id GetSiphonedGold() const;
    void SetStolenBoost(Simulation::SpyOperations::Id);
    [[nodiscard]] Simulation::SpyOperations::Id GetStolenBoost() const;
    void SetStolenGreatWork(Simulation::SpyOperations::Id);
    [[nodiscard]] Simulation::SpyOperations::Id GetStolenGreatWork() const;

public:
    // XP2 declaration 0x2c15fe0
    void Destruct();
    // XP2 declaration 0x2c16490
    // DWARF: Localization::String GetLootName() const;
    Localization::String GetLootName() const;
    // XP2 declaration 0x2c16600
    // DWARF: Localization::String GetPursuingSpyName() const;
    Localization::String GetPursuingSpyName() const;
    // XP2 declaration 0x2c16680
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2c2d440
    GameCore::Unit::Espionage & Assign(const GameCore::Unit::Espionage &);
};

} // namespace GameCore::Unit

namespace GameEffects::Effects {

// Supply resolved modifier arguments. Numeric arguments use signed Q8.
// Linux XP2 RVA 0x24314a0
struct AdjustCitySpyBonus {
    Simulation::SpyOperations::Id amount = 0;
    bool Initialize(Simulation::SpyOperations::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24789f0
    static void Construct();
};

// Linux XP2 RVA 0x24319e0
struct AdjustDistrictWithinOneHexEspionageDefenseBonus {
    Simulation::SpyOperations::Id amount = 0;
    bool Initialize(Simulation::SpyOperations::Id amount_q8 = 0);
    bool Apply(Simulation::DistrictWork&) const;
    bool Remove(Simulation::DistrictWork&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2484ed0
    static void Construct();
};

// Linux XP2 RVA 0x2434880
struct GrantSpy {
    Simulation::SpyOperations::Id amount = 0;
    bool Initialize(Simulation::SpyOperations::Id amount_q8 = 0);
    bool Apply(GameCore::Player::Espionage&) const;
    bool Remove(GameCore::Player::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24eef40
    static void Construct();
};

// Linux XP2 RVA 0x2432350
struct AdjustPlayerSpyBonus {
    Simulation::SpyOperations::Id amount = 0;
    bool offense = true;
    bool Initialize(Simulation::SpyOperations::Id amount_q8 = 0, bool offensive = true);
    bool Apply(GameCore::Player::Espionage&) const;
    bool Remove(GameCore::Player::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249c4d0
    static void Construct();
};

// Linux XP2 RVA 0x2432370
struct AdjustPlayerStealTechBoosts {
    Simulation::SpyOperations::Id amount = 0;
    bool Initialize(Simulation::SpyOperations::Id amount_q8 = 0);
    bool Apply(GameCore::Player::Espionage&) const;
    bool Remove(GameCore::Player::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249ca30
    static void Construct();
};

// Linux XP2 RVA 0x2432000
struct AdjustPlayerCounterSpyYieldAwardPerLevel {
    Simulation::SpyOperations::Id yield = -1, amount = 0, per_levels = 0;
    bool Initialize(Simulation::SpyOperations::Id yield_index = -1, Simulation::SpyOperations::Id amount_q8 = 0, Simulation::SpyOperations::Id per_levels_q8 = 0);
    bool Apply(GameCore::Player::Espionage&) const;
    bool Remove(GameCore::Player::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2493c20
    static void Construct();
};

// Linux XP2 RVA 0x24323f0
struct AdjustPlayerTargetCitySpyYieldPercent {
    Simulation::SpyOperations::Id yield = -1, percent = 0;
    bool Initialize(Simulation::SpyOperations::Id yield_index = -1, Simulation::SpyOperations::Id percent_q8 = 0);
    bool Apply(GameCore::Player::Espionage&) const;
    bool Remove(GameCore::Player::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249d560
    static void Construct();
};

// Linux XP2 RVA 0x24329e0
struct AdjustSpyOperationChance {
    Simulation::SpyOperations::Hash operation = UINT32_MAX;
    bool offensive = true;
    Simulation::SpyOperations::Id amount = 0;
    bool Initialize(Simulation::SpyOperations::Hash type = UINT32_MAX, Simulation::SpyOperations::Id amount_q8 = 0, bool offense = true);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ac4a0
    static void Construct();
};

// Linux XP2 RVA 0x2432a00
struct AdjustSpyOperationTime {
    Simulation::SpyOperations::Hash operation = UINT32_MAX;
    Simulation::SpyOperations::Id reduction = 0;
    bool Initialize(Simulation::SpyOperations::Hash type = UINT32_MAX, Simulation::SpyOperations::Id reduction_percent_q8 = 0);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24aca00
    static void Construct();
};

// Linux XP2 RVA 0x2436410
struct AdjustSpyOffensiveOperationTime {
    Simulation::SpyOperations::Id reduction = 0;
    bool Initialize(Simulation::SpyOperations::Id reduction_percent_q8 = 0);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2592210
    static void Construct();
};

// Linux XP2 RVA 0x2431ae0
struct AdjustEscapeBoost {
    Simulation::SpyOperations::Id amount = 0;
    bool Initialize(Simulation::SpyOperations::Id amount_q8 = 0);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24879d0
    static void Construct();
};

// Linux XP2 RVA 0x2437510
struct AdjustBoostAllSpies {
    Simulation::SpyOperations::Id amount = 0;
    bool defense = false;
    bool Initialize(Simulation::SpyOperations::Id amount_q8 = 0, bool defensive = false);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e79e0
    static void Construct();
};

// Linux XP2 RVA 0x24329c0
struct AdjustSpyEstablishTime {
    Simulation::SpyOperations::Id reduction = 0;
    bool Initialize(Simulation::SpyOperations::Id reduction_percent_q8 = 0);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24abf40
    static void Construct();
};

// Linux XP2 RVA 0x2438320
struct AdjustSpyCounterspyAdjacentLevelBoost {
    Simulation::SpyOperations::Id amount = 0;
    bool Initialize(Simulation::SpyOperations::Id amount_q8 = 0);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260cd20
    static void Construct();
};

// Linux XP2 RVA 0x2438340
struct AdjustSpyCounterspyEntireCity {
    bool enabled = true;
    bool Initialize(bool entire_city = true);
    bool Apply(GameCore::Unit::Espionage&) const;
    bool Remove(GameCore::Unit::Espionage&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260d280
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::SpyOperations {

struct RebellionTag {
    Id level, num_created;
    Hash tag;
    std::optional<Hash> forbidden{};
};

[[nodiscard]] bool AreAnyPillaged(const GameCore::City::Instance&, Id type);
[[nodiscard]] bool HasSlotForGreatWork(const Relics::Player&, Id work);
Id RemoveGreatWork(Relics::Buildings&, Id work, const Relics::Culture&);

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

}

namespace GameCore::Rules::Espionage::Shared {

struct Instance {
    const Simulation::TeleportOperations::World& placement;
    Simulation::Contact::Manager& contacts;
    const Simulation::SpyOperations::Types& types;
    const Simulation::UnitOperations::Registry& registry;
    Simulation::SpyOperations::Id dominance_reduction, duration_multiplier;
    std::map<Simulation::SpyOperations::Id, GameCore::Player::Espionage&> players{};
    std::map<Simulation::SpyOperations::Id, std::map<Simulation::SpyOperations::Hash, GameCore::Unit::Espionage>> units{};
    // Optional override when placement loses the owning city or district.
    std::function<void(Simulation::SpyOperations::Hash operation, GameCore::Unit::Operations::Manager&)> kill{};

    // Live city loss accounts and defense modifiers. Use stable city and district records.
    std::map<Simulation::SpyOperations::Id, Simulation::Elimination::Captivity&> captivity{};
    std::map<const GameCore::City::Instance*, GameCore::City::Gold&> city_gold{};
    std::map<Simulation::SpyOperations::Id, std::vector<const Simulation::DistrictWork*>> districts{};
    Simulation::Requirements::Signal<Simulation::SpyOperations::Id, const GameCore::City::Instance&> city_captured{};
    Simulation::Requirements::Signal<Simulation::SpyOperations::Id> player_destroyed{};
    std::map<Simulation::SpyOperations::Hash, Simulation::Requirements::Signal<Simulation::SpyOperations::Id, const GameCore::City::Instance*, bool>> mission_success{};
    Simulation::SpyOperations::EscapeRules escape_rules{};
    Simulation::SpyOperations::Id source_bonus = 0, max_level = 0;
    GameCore::Game::RandomEvents* damage = nullptr;
    GameCore::Game::Eras* eras = nullptr;
    // Siphon Funds, Disrupt Rocketry and Recruit Partisans check duplicates only with output.
    std::vector<Simulation::SpyOperations::Hash>* target_plots = nullptr;
    std::function<GameCore::Unit::Operations::Manager&(Simulation::SpyOperations::Id, Simulation::SpyOperations::Hash)> manager{};
    std::function<void(Simulation::SpyOperations::Hash operation, Simulation::SpyOperations::Id owner, Simulation::WorkerCityID, bool detected)> signal{};
    std::function<void(Simulation::SpyOperations::Id owner, Simulation::WorkerCityID, bool)> capture_signal{};
    std::function<void(Simulation::SpyOperations::Hash event, Simulation::SpyOperations::Hash subtype, Simulation::SpyOperations::Id owner, Simulation::SpyOperations::Id other, Simulation::SpyOperations::Id index)> casualty_report{};
    std::function<void(Simulation::SpyOperations::Id target, Simulation::SpyOperations::Id owner)> incursion_signal{};

    // Bind both players to the same culture manager and live city identities.
    std::map<Simulation::SpyOperations::Id, Simulation::Relics::Player&> culture{};

    std::vector<Simulation::SpyOperations::RebellionTag> rebellion_tags{}; // Unit_RebellionTags in definition order.
    // Supply the type index for each creation attempt, or -1 for no selection.
    std::function<Simulation::SpyOperations::Id(Simulation::SpyOperations::Id city_owner, Simulation::SpyOperations::Hash required, std::span<const Simulation::SpyOperations::Hash> excluded)> partisan_type{};
    std::function<void(GameCore::Unit::Instance&, bool)> partisan_created{};
    Simulation::SpyOperations::Id SpawnRebelPartisans(const GameCore::City::Instance&, Simulation::SpyOperations::Id level, const GameCore::Map::IInstance::Plot*);

    Simulation::SpyOperations::CityMissionRules city_rules{};
    Simulation::Influence::EnvoyOrders* envoys = nullptr;
    std::map<Simulation::SpyOperations::Id, GameCore::Player::Governors&> governors{};
    [[nodiscard]] bool IsMinor(Simulation::SpyOperations::Id player) const;

    void BindVisibility() const;
    void BindAllianceDisplacement();
    [[nodiscard]] GameCore::Unit::Espionage& unit(const GameCore::Unit::Operations::Manager&);
    [[nodiscard]] Simulation::SpyOperations::Id GetSpyingOnLevel(Simulation::SpyOperations::Id player, Simulation::SpyOperations::Id target) const;
    [[nodiscard]] Simulation::SpyOperations::Id GetSpyNameIndex(Simulation::SpyOperations::Id player, Simulation::SpyOperations::Id target) const;
    [[nodiscard]] bool DoesPlayerHaveMissionUnderwayAt(Simulation::SpyOperations::Id player, Simulation::SpyOperations::Id operation, Simulation::PlotCoord) const;
    [[nodiscard]] bool IsCityCenterContaminated(const GameCore::City::Instance*) const;
    [[nodiscard]] Simulation::SpyOperations::Id GetTimeToComplete(Simulation::SpyOperations::Hash, const GameCore::Unit::Operations::Manager&) const;
    [[nodiscard]] Simulation::SpyOperations::Id GetTravelTime(const GameCore::Unit::Operations::Manager*, const GameCore::City::Instance*) const;
    [[nodiscard]] Simulation::SpyOperations::Id GetEstablishInCityTime(const GameCore::Unit::Operations::Manager*, const GameCore::City::Instance*) const;
    void JumpToDistrict(GameCore::Unit::Operations::Manager&, Simulation::SpyOperations::Id district);
    [[nodiscard]] bool IsRequiredDistrictContaminated(const GameCore::City::Instance*, Simulation::SpyOperations::Id) const;
    [[nodiscard]] GameCore::Unit::Espionage* GetCounterSpy(Simulation::PlotCoord);
    [[nodiscard]] Simulation::SpyOperations::Id GetPromotionGlobalOffenseBonus(Simulation::SpyOperations::Id player) const;
    [[nodiscard]] Simulation::SpyOperations::Id GetPromotionGlobalDefenseBonus(Simulation::SpyOperations::Id player) const;
    [[nodiscard]] Simulation::SpyOperations::Id ComputeNeededDieRoll(Simulation::SpyOperations::Hash, const GameCore::Unit::Operations::Manager&, const GameCore::Unit::Espionage*, Simulation::PlotCoord) const;
    [[nodiscard]] static Simulation::SpyOperations::Id GetNumRollsForResult(Simulation::SpyOperations::Id low, Simulation::SpyOperations::Id high);
    [[nodiscard]] std::array<Simulation::SpyOperations::Id, 6> GetResultsArray(Simulation::SpyOperations::Hash, const GameCore::Unit::Operations::Manager&, const GameCore::Unit::Espionage*, Simulation::PlotCoord) const;
    // Q8 fraction. The operation can be a collection index or a hash.
    [[nodiscard]] Simulation::SpyOperations::Id GetResultProbability(Simulation::SpyOperations::Id result, Simulation::SpyOperations::Hash, const GameCore::Unit::Operations::Manager&,
                                          const GameCore::Unit::Espionage*, Simulation::PlotCoord) const;
    [[nodiscard]] Simulation::SpyOperations::Id GetEspionageResult(Simulation::SpyOperations::Hash, const GameCore::Unit::Operations::Manager&, const GameCore::Unit::Espionage*) const;
    [[nodiscard]] Simulation::SpyOperations::Id ComputeEscapeNeededDieRoll(const GameCore::Unit::Espionage&, const GameCore::Unit::Espionage*, bool police) const;
    [[nodiscard]] std::array<Simulation::SpyOperations::Id, 6> GetEscapeResultsArray(const GameCore::Unit::Espionage&, const GameCore::Unit::Espionage*, bool police) const;
    [[nodiscard]] Simulation::SpyOperations::Id GetEscapeResult(const GameCore::Unit::Espionage&, const GameCore::Unit::Espionage*, bool police) const;
    [[nodiscard]] bool ArePoliceInPosition(const GameCore::Unit::Operations::Manager&) const;
    void AwardLoot(GameCore::Unit::Operations::Manager&);
    void ResolveEscape(GameCore::Unit::Operations::Manager&);
    void LevelUpSpy(GameCore::Unit::Operations::Manager&);
    void ResetFailedSpy(Simulation::SpyOperations::Hash, GameCore::Unit::Operations::Manager&);
    void AwardCounterYield(const GameCore::Unit::Espionage*, Simulation::SpyOperations::Id target) const;
    void AddEspionageIncursion(Simulation::SpyOperations::Id target, Simulation::SpyOperations::Id player, Simulation::SpyOperations::Id turn);
    void KillSpy(Simulation::SpyOperations::Hash, GameCore::Unit::Operations::Manager&, const GameCore::Unit::Espionage*);
    void CaptureSpy(Simulation::SpyOperations::Hash, GameCore::Unit::Operations::Manager&, const GameCore::Unit::Espionage*);
    void RewardCounterSpy(Simulation::SpyOperations::Hash, Simulation::SpyOperations::Id result, GameCore::Unit::Operations::Manager&);
    void JumpToCityCenter(GameCore::Unit::Operations::Manager&, Simulation::SpyOperations::Hash operation);
    void ResetSpyData(GameCore::Unit::Operations::Manager&);
    void DisplaceSpiesOnAlliance(const GameCore::City::Instance*, Simulation::SpyOperations::Id player);
    void DisplacePlayerSpiesFromCity(const GameCore::City::Instance*, Simulation::SpyOperations::Id player, Simulation::SpyOperations::DisplacementReason);
    void DisplaceSpiesOnCityCapture(const GameCore::City::Instance*);
    void DisplaceSpiesOnCityDestroy(const GameCore::City::Instance*);
    void AbortMission(Simulation::SpyOperations::Hash operation, GameCore::Unit::Operations::Manager&);

public:
    // XP2 declaration 0x26ae230
    static void Construct();
};

} // namespace GameCore::Rules::Espionage::Shared

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2436dc0 0x2436df0
struct KillEmergencyTargetSpyInCity {
    Simulation::Modifiers::Object owner{};
    bool Initialize(Simulation::Modifiers::Object);
    bool Apply(GameCore::Rules::Espionage::Shared::Instance&, Simulation::Modifiers::Collections::DiplomaticRoster&, const GameCore::City::Instance&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25a1f70
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::SpyOperations {

// Connect the active spy handlers to UnitStart, preserving the previous fallback.
void BindTurnStart(UnitStart&);
void PopFront(std::vector<GameCore::Unit::Operations::Node>&);

}

namespace GameCore::Unit::Operations {

struct SpyBaseHandler : BaseHandler {
    GameCore::Rules::Espionage::Shared::Instance& world;
    SpyBaseHandler(GameCore::Rules::Espionage::Shared::Instance&, Simulation::SpyOperations::Hash);
    using BaseHandler::CanStart;
    // Only Gain Sources and Listening Post accept null actors in a query.
    bool CanStart(const Manager*, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const;
    virtual bool TurnStartCheck(Manager*) const = 0;

public:
    // XP2 declaration 0x2dadb20
    void Destruct();
};

struct SpyGainSources : SpyBaseHandler {
    explicit SpyGainSources(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyGainSources> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool TurnStartCheck(Manager*) const override;
    Simulation::SpyOperations::Id GetTimeToComplete(const Manager&) const override;
    virtual void ResolveOperation(Manager&) const;
    bool Deactivate(Manager&, const Node&) const override;

public:
    // XP2 declaration 0x2dafb90
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2dafc50
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    ~SpyGainSources() override;
};

struct SpyListeningPost : SpyBaseHandler {
    explicit SpyListeningPost(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyListeningPost> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool TurnStartCheck(Manager*) const override;
    Simulation::SpyOperations::Id GetTimeToComplete(const Manager&) const override;
    virtual void ResolveOperation(Manager&) const;
    bool Deactivate(Manager&, const Node&) const override;

public:
    // XP2 declaration 0x2db1a90
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2db1af0
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    ~SpyListeningPost() override;
};

struct SpySabotageProduction : SpyBaseHandler {
    explicit SpySabotageProduction(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpySabotageProduction> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool TurnStartCheck(Manager*) const override;
    Simulation::SpyOperations::Id GetTimeToComplete(const Manager&) const override;
    virtual void ResolveOperation(Manager&) const;
    bool Deactivate(Manager&, const Node&) const override;
    [[nodiscard]] bool HasBuildingToPillage(const GameCore::City::Instance*) const;
    void PillageAllBuildingsInTile(Manager&) const;

public:
    // XP2 declaration 0x2db2ac0
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2db2b80
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    ~SpySabotageProduction() override;
};

struct SpyDisruptRocketry : SpyBaseHandler {
    explicit SpyDisruptRocketry(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyDisruptRocketry> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool TurnStartCheck(Manager*) const override;
    Simulation::SpyOperations::Id GetTimeToComplete(const Manager&) const override;
    virtual void ResolveOperation(Manager&) const;
    bool Deactivate(Manager&, const Node&) const override;

public:
    // XP2 declaration 0x2daec10
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2daecd0
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    ~SpyDisruptRocketry() override;
};

struct SpyGreatWorkHeist : SpyBaseHandler {
    explicit SpyGreatWorkHeist(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyGreatWorkHeist> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool TurnStartCheck(Manager*) const override;
    Simulation::SpyOperations::Id GetTimeToComplete(const Manager&) const override;
    virtual void ResolveOperation(Manager&) const;
    bool Deactivate(Manager&, const Node&) const override;
    [[nodiscard]] Simulation::SpyOperations::Id FindBestGreatWorkToSteal(Simulation::SpyOperations::Id owner, const Simulation::DistrictWork*) const;
    [[nodiscard]] virtual Simulation::SpyOperations::Id HasGreatWorkToSteal(const Manager&, const GameCore::City::Instance*) const;

public:
    // XP2 declaration 0x2db0730
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2db07f0
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    ~SpyGreatWorkHeist() override;
};

struct SpyRecruitPartisans : SpyBaseHandler {
    explicit SpyRecruitPartisans(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyRecruitPartisans> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool TurnStartCheck(Manager*) const override;
    Simulation::SpyOperations::Id GetTimeToComplete(const Manager&) const override;
    virtual void ResolveOperation(Manager&) const;
    bool Deactivate(Manager&, const Node&) const override;
    virtual void PillageAllBuildingsInTile(Manager&) const;
    [[nodiscard]] virtual bool HasDistrictsToRecruit(const GameCore::City::Instance*) const;

public:
    // XP2 declaration 0x2db2210
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2db22d0
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    ~SpyRecruitPartisans() override;
};

struct SpySiphonFunds : SpyBaseHandler {
    explicit SpySiphonFunds(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpySiphonFunds> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool TurnStartCheck(Manager*) const override;
    Simulation::SpyOperations::Id GetTimeToComplete(const Manager&) const override;
    virtual void ResolveOperation(Manager&) const;
    bool Deactivate(Manager&, const Node&) const override;

public:
    // XP2 declaration 0x2db3c60
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2db3d40
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    ~SpySiphonFunds() override;
};

struct SpyStealTechBoost : SpyBaseHandler {
    explicit SpyStealTechBoost(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyStealTechBoost> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool TurnStartCheck(Manager*) const override;
    Simulation::SpyOperations::Id GetTimeToComplete(const Manager&) const override;
    virtual void ResolveOperation(Manager&) const;
    bool Deactivate(Manager&, const Node&) const override;
    [[nodiscard]] static Simulation::SpyOperations::Id FindBestBoostToSteal(const Simulation::UnitOperations::Registry&, Simulation::SpyOperations::Id owner, Simulation::SpyOperations::Id target);
    [[nodiscard]] virtual Simulation::SpyOperations::Id BestBoostToSteal(Simulation::SpyOperations::Id owner, Simulation::SpyOperations::Id target) const;
    Simulation::SpyOperations::Id StealBoosts(Manager&) const;

public:
    // XP2 declaration 0x2db4c80
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2db4d40
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    ~SpyStealTechBoost() override;
};

struct SpyTravelNewCity : SpyBaseHandler {
    explicit SpyTravelNewCity(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyTravelNewCity> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*) const;
    const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*) const;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool TurnStartCheck(Manager*) const override;
    Simulation::SpyOperations::Id GetTimeToComplete(const Manager&) const override;
    static bool MakeRequest(const Simulation::UnitOperations::Registry&, Simulation::PlotCoord, Simulation::SkipTurn::Request&);
    [[nodiscard]] bool CanUnitEverTeleport(const Manager*) const;
    [[nodiscard]] virtual bool IsValidTeleportDestination(const Manager*, Simulation::PlotCoord) const;

protected:
    bool CheckTargets(const Manager&, const Simulation::SkipTurn::Operation&) const;

public:
    ~SpyTravelNewCity() override;
};

struct SpyCounterspy : SpyBaseHandler {
    explicit SpyCounterspy(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyCounterspy> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    GameCore::SharedParameters::SingleLocation* EditParameters(Simulation::SkipTurn::Parameters*) const;
    const GameCore::SharedParameters::SingleLocation* GetParameters(const Simulation::SkipTurn::Parameters*) const;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool TurnStartCheck(Manager*) const override;
    Simulation::SpyOperations::Id GetTimeToComplete(const Manager&) const override;
    bool Update(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool Deactivate(Manager&, const Node&) const override;
    virtual void ResolveOperation(Manager*) const;
    [[nodiscard]] bool IsValidTeleportDestination(const Manager*, Simulation::PlotCoord) const;

protected:
    bool CheckTargets(const Manager&, const Simulation::SkipTurn::Operation&, Simulation::PlotCoord origin, bool expansion) const;

public:
    ~SpyCounterspy() override;
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP1 {

struct SpyFabricateScandal final : GameCore::Unit::Operations::SpyBaseHandler {
    explicit SpyFabricateScandal(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyFabricateScandal> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using GameCore::Unit::Operations::SpyBaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool TurnStartCheck(GameCore::Unit::Operations::Manager*) const override;
    Simulation::SpyOperations::Id GetTimeToComplete(const GameCore::Unit::Operations::Manager&) const override;
    void ResolveOperation(GameCore::Unit::Operations::Manager&) const;
    bool Deactivate(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&) const override;

    struct PlayerEnvoyRecord {
        Simulation::SpyOperations::Id received, removed, player;
        [[nodiscard]] Simulation::SpyOperations::Id GetEnvoys() const;
    };
    [[nodiscard]] bool HasEnvoysToRemove(const GameCore::Unit::Operations::Manager&, const GameCore::City::Instance*) const;
    std::vector<Simulation::SpyOperations::Id> RemoveGovernors(const GameCore::Unit::Operations::Manager&, const GameCore::City::Instance&) const;
    std::vector<Simulation::SpyOperations::Id> RemoveEnvoys(const GameCore::Unit::Operations::Manager&, const GameCore::City::Instance&) const;
    std::vector<Simulation::SpyOperations::Id> DistributeEnvoyRemoval(Simulation::SpyOperations::Id target, Simulation::SpyOperations::Id spy_owner, Simulation::SpyOperations::Id amount) const;

public:
    // XP2 declaration 0x2dbb2e0
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2dbb3a0
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    ~SpyFabricateScandal() override;
};

struct SpyFomentUnrest final : GameCore::Unit::Operations::SpyBaseHandler {
    explicit SpyFomentUnrest(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyFomentUnrest> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using GameCore::Unit::Operations::SpyBaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool TurnStartCheck(GameCore::Unit::Operations::Manager*) const override;
    Simulation::SpyOperations::Id GetTimeToComplete(const GameCore::Unit::Operations::Manager&) const override;
    void ResolveOperation(GameCore::Unit::Operations::Manager&) const;
    bool Deactivate(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&) const override;

    void ResolveFomentUnrest(const GameCore::Unit::Operations::Manager&, GameCore::City::Instance*) const;

public:
    // XP2 declaration 0x2dbd2c0
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2dbd380
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    ~SpyFomentUnrest() override;
};

struct SpyNeutralizeGovernor final : GameCore::Unit::Operations::SpyBaseHandler {
    explicit SpyNeutralizeGovernor(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyNeutralizeGovernor> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using GameCore::Unit::Operations::SpyBaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool TurnStartCheck(GameCore::Unit::Operations::Manager*) const override;
    Simulation::SpyOperations::Id GetTimeToComplete(const GameCore::Unit::Operations::Manager&) const override;
    void ResolveOperation(GameCore::Unit::Operations::Manager&) const;
    bool Deactivate(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&) const override;

    [[nodiscard]] const GameCore::Governor::Instance* GetEnemyGovernor(const GameCore::City::Instance*) const;
    [[nodiscard]] Simulation::SpyOperations::Id GetNeutralizationDuration(const GameCore::Unit::Operations::Manager&) const;
    const GameCore::Governor::Instance* NeutralizeGovernor(const GameCore::City::Instance*, const GameCore::Unit::Operations::Manager&, Simulation::SpyOperations::Id turns) const;

public:
    // XP2 declaration 0x2dbed80
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2dbee40
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    ~SpyNeutralizeGovernor() override;
};

struct SpyGainSources final : GameCore::Unit::Operations::SpyGainSources {
    explicit SpyGainSources(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyGainSources> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using GameCore::Unit::Operations::SpyBaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;

public:
    ~SpyGainSources() override;
};

struct SpyListeningPost final : GameCore::Unit::Operations::SpyListeningPost {
    explicit SpyListeningPost(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyListeningPost> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using GameCore::Unit::Operations::SpyBaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;

public:
    ~SpyListeningPost() override;
};

struct SpySabotageProduction final : GameCore::Unit::Operations::SpySabotageProduction {
    explicit SpySabotageProduction(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpySabotageProduction> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using GameCore::Unit::Operations::SpyBaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;

public:
    ~SpySabotageProduction() override;
};

struct SpyDisruptRocketry final : GameCore::Unit::Operations::SpyDisruptRocketry {
    explicit SpyDisruptRocketry(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyDisruptRocketry> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using GameCore::Unit::Operations::SpyBaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;

public:
    ~SpyDisruptRocketry() override;
};

struct SpyGreatWorkHeist final : GameCore::Unit::Operations::SpyGreatWorkHeist {
    explicit SpyGreatWorkHeist(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyGreatWorkHeist> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using GameCore::Unit::Operations::SpyBaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;

public:
    ~SpyGreatWorkHeist() override;
};

struct SpyRecruitPartisans final : GameCore::Unit::Operations::SpyRecruitPartisans {
    explicit SpyRecruitPartisans(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyRecruitPartisans> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using GameCore::Unit::Operations::SpyBaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void ResolveOperation(GameCore::Unit::Operations::Manager&) const override;
    void PillageAllBuildingsInTile(GameCore::Unit::Operations::Manager&) const override;

public:
    ~SpyRecruitPartisans() override;
};

struct SpySiphonFunds final : GameCore::Unit::Operations::SpySiphonFunds {
    explicit SpySiphonFunds(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpySiphonFunds> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using GameCore::Unit::Operations::SpyBaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;

public:
    ~SpySiphonFunds() override;
};

struct SpyStealTechBoost final : GameCore::Unit::Operations::SpyStealTechBoost {
    explicit SpyStealTechBoost(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyStealTechBoost> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using GameCore::Unit::Operations::SpyBaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    Simulation::SpyOperations::Id BestBoostToSteal(Simulation::SpyOperations::Id owner, Simulation::SpyOperations::Id target) const override;

public:
    ~SpyStealTechBoost() override;
};

struct SpyTravelNewCity final : GameCore::Unit::Operations::SpyTravelNewCity {
    explicit SpyTravelNewCity(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyTravelNewCity> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using GameCore::Unit::Operations::SpyBaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    bool IsValidTeleportDestination(const GameCore::Unit::Operations::Manager*, Simulation::PlotCoord) const override;

public:
    ~SpyTravelNewCity() override;
};

struct SpyCounterspy final : GameCore::Unit::Operations::SpyCounterspy {
    explicit SpyCounterspy(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyCounterspy> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using GameCore::Unit::Operations::SpyBaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;

public:
    ~SpyCounterspy() override;
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP2 {

struct SpyBreachDam final : GameCore::Unit::Operations::SpyBaseHandler {
    explicit SpyBreachDam(GameCore::Rules::Espionage::Shared::Instance&);
    static Simulation::SpyOperations::Hash GetOperationHash();
    static Simulation::SpyOperations::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static std::unique_ptr<SpyBreachDam> Create(GameCore::Rules::Espionage::Shared::Instance&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Rules::Espionage::Shared::Instance&);
    using GameCore::Unit::Operations::SpyBaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool TurnStartCheck(GameCore::Unit::Operations::Manager*) const override;
    Simulation::SpyOperations::Id GetTimeToComplete(const GameCore::Unit::Operations::Manager&) const override;
    void ResolveOperation(GameCore::Unit::Operations::Manager&) const;
    void ResolveBreachDam(GameCore::Unit::Operations::Manager&, const GameCore::City::Instance*) const;
    bool Deactivate(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&) const override;
    [[nodiscard]] bool HasDamToBreach(const GameCore::Unit::Operations::Manager&, const GameCore::City::Instance*) const;

public:
    // XP2 declaration 0x2dc9290
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2dc9350
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    ~SpyBreachDam() override;
};

} // namespace GameCore::Unit::Operations::XP2
