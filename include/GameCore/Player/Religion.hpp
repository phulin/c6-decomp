#pragma once

#include "Serialization/GlobalAiStream.hpp"

#include "FAutoArchive.hpp"
#include "GameCore/AI/IReligious.hpp"
#include "GameCore/AI/BeliefAnalysis.hpp"
#include "GameCore/AI/CityReligionAnalysis.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/Message/Handle.hpp"
#include <memory>
#include "FAutoVariable.hpp"
#include "Types/Vector.hpp"
#include "FixedPointT.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include <EASTL/vector.h>

#include "Simulation/Component.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/City/ReligionInCity.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <vector>

namespace Simulation { struct City; }
namespace GameCore::Player { struct Diplomacy; }
namespace Simulation::Deals { struct Treaties; }
namespace Simulation {
struct CityYields;
struct WorshipModifier {
    std::int32_t yield, percent;
    bool founder_only;
};
}
namespace Simulation::Initialization { struct Initializer; }
namespace GameCore::Player { struct Instance; }
namespace GameCore::Unit { struct Instance; }
namespace Simulation::RangedOperations { struct PromotionClasses; }
namespace Simulation::ReligiousActions { struct Rules; }
namespace Simulation::World { struct Religion; }

namespace Simulation::Religion {

using Id = std::int32_t;
using Q8 = std::int32_t;
inline constexpr Id none = -1;
inline constexpr std::uint32_t minor_level = 0xc2577075;

struct BeliefDefinitions;
struct FoundingEffects;

}

namespace GameCore::Game {

struct ReligionData {
    Simulation::Religion::Id type = Simulation::Religion::none;
    Simulation::Religion::Id founder = Simulation::Religion::none;
    Simulation::PlotCoord holy_city = Simulation::PlotCoord::Default();
    bool awards_envoy = false;
    Simulation::Religion::Id founded_turn = Simulation::Religion::none;
    std::string custom_name{};
    std::vector<Simulation::Religion::Id> beliefs{};
    std::vector<Simulation::Religion::Id> enabled_buildings{};

    Simulation::Religion::Id anyone_condemns_favor = 0;
    bool condemn_prohibited = false;
    bool auto_spreads = false;
    std::vector<Simulation::Religion::Id> enabled_units{};
    Simulation::Religion::Id envoy_pressure = 0;

    [[nodiscard]] static ReligionData Default();
    [[nodiscard]] static ReligionData Founded(Simulation::Religion::Id type, Simulation::Religion::Id founder, bool pantheon, Simulation::Religion::Id turn);
    [[nodiscard]] static ReligionData Copy(const ReligionData&);
    [[nodiscard]] static ReligionData Move(ReligionData&&);
    void SetAwardsEnvoyReligiousPressure(Simulation::Religion::Id delta);
    [[nodiscard]] Simulation::Religion::Id GetAwardsEnvoyReligiousPressure() const;
    [[nodiscard]] bool IsAutoSpreadsToNewCities() const;
    void SetAutoSpreadsToNewCities(bool);
    [[nodiscard]] bool IsAwardsEnvoy() const;
    void SetAwardsEnvoy(bool);
    [[nodiscard]] bool IsAnyoneCondemns() const;
    [[nodiscard]] Simulation::Religion::Id GetAnyoneCondemnsFavor() const;
    void ChangeAnyoneCondemnsFavor(Simulation::Religion::Id);
    [[nodiscard]] bool IsCondemnProhibited() const;
    void SetCondemnProhibited(bool);
    void SetCustomName(std::string name);
    [[nodiscard]] bool HasBelief(std::uint32_t index_or_hash, const Simulation::Religion::BeliefDefinitions&) const;
    [[nodiscard]] Simulation::Religion::Id GetNumBeliefs() const;

public:
    // XP2 declaration 0x28c56a0
    void Destruct();
    // XP2 declaration 0x2a159f0
    String::Basic GetName() const;
    // XP2 declaration 0x2a15b00
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2a19de0
    GameCore::Game::ReligionData & Assign(GameCore::Game::ReligionData &&);
    // XP2 declaration 0x2a1b070
    GameCore::Game::ReligionData & Assign(const GameCore::Game::ReligionData &);
};

} // namespace GameCore::Game

namespace Simulation::Religion {

// Existing read-only scenarios can borrow their initial rows. A game that
// starts editing takes its own copy so that additions preserve manager order.
class ReligionStore {
public:
    ReligionStore() = default;
    ReligionStore(std::span<const GameCore::Game::ReligionData> rows);
    ReligionStore(const GameCore::Game::ReligionData* rows, std::size_t count);
    template<std::size_t N>
    ReligionStore(const GameCore::Game::ReligionData (&rows)[N]) : initial(rows) {}
    [[nodiscard]] std::span<const GameCore::Game::ReligionData> Rows() const;
    std::vector<GameCore::Game::ReligionData>& Edit();

private:
    std::span<const GameCore::Game::ReligionData> initial{};
    std::vector<GameCore::Game::ReligionData> owned{};
};

}

namespace GameCore::City { struct Religion; }
namespace GameCore::Game { struct Religion; }

namespace Simulation::Religion {

enum class BeliefYieldType : Id {
    cities, followers, foreign_cities, foreign_followers, districts, cities_with_wonders
};

struct BeliefYield {
    BeliefYieldType kind;
    Id yield;
    std::int32_t amount;
    std::int32_t divisor;
    Id district = none;
};

struct FaithCity {
    std::uint32_t id;
    Q8 yield = 0;
    const CityYields* rates = nullptr;
    // Borrowed owner record for queue eligibility and live Gold prices.
    const GameCore::City::Instance* record = nullptr;
};

struct FaithUnit {
    std::int32_t religious_strength;
    bool enabled_by_religion;
};

struct MajorDiplomacy {
    Id player;
    bool met;
    bool at_war_with_any_major;
};

// One player's inputs. Share the world turn manager's balance and pantheon
// state. City and major lists follow player and manager iteration order.
struct FaithInputs {
    World::Religion& world;
    bool is_human = false;
    bool accepts_notifications = false;
    bool in_anarchy = false;
    std::span<const FaithCity> cities{};
    std::span<const MajorDiplomacy> alive_majors{};
    // Indexed by definition ID.
    std::span<const FaithUnit> units{};
    std::span<const bool> buildings_enabled_by_religion{};
    Q8 tokens = 0;
    Q8 tributaries = 0;
    std::int32_t delegations = 0;
    std::int32_t embassies = 0;
    Q8 alliances = 0;
    Q8 unused_great_people_points = 0;
    Q8 tributaries_percent = 0;
    Q8 great_people_percent = 0;
};

struct FaithYield {
    Q8 base = 0;
    Q8 modifier_percent = 0;
};

enum class FaithItem { unit, building, district };
enum class FaithNotice : std::uint32_t {
    can_purchase = 0x0c0377c5, choose_pantheon = 0x9456ed4a,
    choose_religion = 0xa6fdd52e, choose_belief = 0x276cf66c
};
enum class FaithReport : std::uint32_t {
    balance = 0xbc4e7323, rate = 0x36053ec2
};

struct FaithEffects {
    virtual ~FaithEffects() = default;
    // Standalone cities without a bound record supply these queries. Costs are whole faith.
    virtual bool CanTrain(std::uint32_t city, Id unit) = 0;
    virtual bool CanConstruct(std::uint32_t city, Id building) = 0;
    virtual std::int32_t PurchaseCost(std::uint32_t city, FaithItem kind, Id type, Id formation) = 0;
    virtual void NotifyPurchase(Id player, FaithItem kind, Id type) = 0; // can_purchase
    virtual void Notify(Id player, FaithNotice) = 0;
    virtual void PurchaseSignal(Id player, Q8 projected, Q8 current) = 0;
    virtual void BalanceSignal(Id player, Q8 balance) = 0;
    virtual void Report(Id player, FaithReport) = 0; // Event group 0xb3495127
};

struct BeliefDefinitions {
    std::span<const std::uint32_t> hashes{};
    std::span<const std::uint32_t> class_hashes{}; // Indexed by belief.
    Id class_count = 0;
    [[nodiscard]] Id GetTypeIndex(std::uint32_t index_or_hash) const;
    [[nodiscard]] Id GetIndex(std::uint32_t index_or_hash) const;
};

struct PantheonEffects : FaithEffects {
    virtual void BeliefAdded(Id player, Id religion, Id belief) = 0;
    virtual void CityPantheonChanged(GameCore::City::Religion&, Id previous, Id belief) = 0;
    virtual void ReportPantheon(Id player, Id belief) = 0; // 0x565abe26
    virtual void PantheonFounded(Id player, Id belief) = 0;
};

}

namespace Simulation { template<class Receiver> struct UnitAiTurns; }

namespace GameCore::AI {

struct Religious : IReligious {
private:
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const Religious&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Religious&);
    void writeFields(Serialization::OStream&) const;
    void readFields(Serialization::IStream&);

    FAutoArchiveClassContainer<Religious> m_syncArchive{*this, "AI::Religious"};
    Player::Instance* m_player{};
    FAutoVariable<bool, Religious> m_isInitialized{"m_isInitialized", m_syncArchive};
    FAutoVariable<Control::ControlPriority, Religious> m_priority{"m_priority", m_syncArchive, Control::ControlPriority{2}};
    FAutoVariable<ReligionTypes, Religious> m_favoredReligion{"m_favoredReligion", m_syncArchive, ReligionTypes{-1}};
    FAutoVariable<bool, Religious> m_mustFoundPantheon{"m_mustFoundPantheon", m_syncArchive};
    FAutoVariable<bool, Religious> m_isReligionComplete{"m_isReligionComplete", m_syncArchive};
    FAutoVariable<bool, Religious> m_onlyConvertOwnCities{"m_onlyConvertOwnCities", m_syncArchive};
    template<class T> using Values = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;
    FAutoVariable<Values<FixedPointT<8>>, Religious> m_yieldPriorityBoost{"m_yieldPriorityBoost", m_syncArchive};
    FAutoVariable<Values<BeliefAnalysis>, Religious> m_beliefAnalyzers{"m_beliefAnalyzers", m_syncArchive};
    FAutoVariable<Values<Control::Handle>, Religious> m_managedContracts{"m_managedContracts", m_syncArchive};
    FAutoVariable<Control::Handle, Religious> m_religiousUnitContract{"m_religiousUnitContract", m_syncArchive};
    FAutoVariable<Values<CityReligionAnalysis>, Religious> m_conversionInfo{"m_conversionInfo", m_syncArchive};
    std::unique_ptr<Simulation::UnitAiTurns<Religious>> turns_;
    Message::Handle m_turnActivatedSignal, m_doTurnSignal;
public:
    bool pantheonPending() const;
    Values<FixedPointT<8>>& yieldPriorityBoosts();
    void ChoosePantheon();
    GameCore::ReligionTypes GetFavoredReligion() const;
    FixedPointT<8> YieldBonus(GameCore::YieldTypes yield) const;
    bool Initialize(GameCore::Player::Instance * player);
    void InitializeBeliefAnalyzers();
    Religious();
    ~Religious() override;
    void InitializeArchive();
    void InitializeSignals();
    void InitializePostLoad();
    void Uninitialize();
    // XP2 declaration 0x21733a0
    GameCore::BeliefTypes ChoosePantheonBelief() const;
    // XP2 declaration 0x21734a0
    bool TryPurchaseUnit(GameCore::City::Instance * city, GameCore::UnitTypes unit, GameCore::MilitaryFormationTypes eMilitaryFormation);
    // XP2 declaration 0x2173700
    bool TryPurchaseBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building);
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x21738b0
    GameCore::PlotCoord GetBestCityForMissionary(const GameCore::Unit::Instance * missionary) const;
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x2174670
    void OnReligionCreated();
    // XP2 declaration 0x2174a00
    void OnReligiousBeliefAdded();
    // XP2 declaration 0x2174bb0
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x2174c30
    bool ClaimedHeroes(GameCore::UnitTypes unit);
    // XP2 declaration 0x2174c80
    void OnReligionFounded(GameCore::PlayerTypes founder, GameCore::ReligionTypes religion);
    // XP2 declaration 0x2174cc0
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x21758a0
    void CalculateMissionaryMoves();
    // XP2 declaration 0x2175d90
    void PurchaseGreatPeople();
    // XP2 declaration 0x21760c0
    void LogBeliefAnalyzers();
    // XP2 declaration 0x21761c0
    void PostAutoArchiveCreate(GameCore::Player::Instance * owner);
    FAutoArchive & GetAutoArchive();
    bool IsReligionComplete() const;
    void SetFavoredReligion(GameCore::ReligionTypes rel);
};

} // namespace GameCore::AI

namespace Simulation::Religion {

using GreatPersonActivated = Requirements::Signal<const GameCore::Unit::Instance*, Id>;

}

namespace GameCore::Player {

struct Religion {
    [[nodiscard]] static Religion Construct(Instance*);
    Simulation::Religion::Id id;
    std::uint32_t level = 0;
    bool is_major = true;
    Simulation::Religion::Id suzerain = Simulation::Religion::none;
    Simulation::Religion::Id adopts_ally_religions = 0;
    Simulation::Religion::Id ally_capital_as_holy_city = 0;
    Simulation::Religion::Id holy_sites_as_holy_cities = 0;
    std::int32_t spread_distance = 10;
    std::int32_t spread_modifier = 0;
    Simulation::Religion::Id spread_tech = Simulation::Religion::none;
    std::int32_t tech_modifier = 0;
    bool has_spread_tech = false;

    Simulation::Religion::Q8 faith_rate_change = 0;
    std::int32_t faith_per_peaceful_founder = 0;
    std::vector<Simulation::Religion::BeliefYield> belief_yields{};
    Simulation::PlotCoord holy_city{-9999, -9999};
    Simulation::Religion::Id great_person_founder = Simulation::Religion::none;
    Simulation::Religion::Id beliefs_earned = 0;
    using WallAttackClasses = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
    FAutoVariable<int, Religion> m_aiEnableWallAttackWholeGameSameReligion{};
    FAutoVariable<WallAttackClasses, Religion> m_aiEnableWallAttackWholeGameSameReligionPromotionClass{};

    Simulation::Religion::Id natural_wonder_relic = 0;
    Simulation::Religion::Id dispersal_faith = 0;
    Simulation::Religion::Id launched_inquisition = 0;
    Simulation::Religion::Id start_inquisition_charges = -1;
    Simulation::Religion::Id combat_loss = 0;
    std::vector<Simulation::Religion::Id> strength_by_religion{}; // Indexed by the religion definition collection.
    bool all_follower_beliefs = false;
    bool majority_founder_belief = false;
    Simulation::Religion::Id faith_harvest = 0, faith_chop = 0, faith_barbarian_plunder = 0;
    Simulation::Religion::Id building_discount = 0, trade_destination = 0, trade_origin = 0;
    Simulation::Religion::Id great_person_pressure = 0;
    std::vector<Simulation::WorshipModifier> worship_modifiers{};

    Instance* parent = nullptr;
    const Simulation::ReligiousActions::Rules* actions = nullptr;
    std::uint64_t archive_id = UINT32_MAX;
    std::function<void()> unsubscribe{};

    // The player and its action world stay bound until Uninitialize.
    void Initialize(Instance&, const Simulation::ReligiousActions::Rules&, Simulation::Religion::GreatPersonActivated&,
                    std::size_t promotion_classes);
    void Uninitialize();
    void Reset(std::size_t promotion_classes);
    void ChangeEnableWallAttackWholeGameSameReligion(int delta);
    void ChangeEnableWallAttackWholeGameSameReligionPromotionClass(int delta, UnitPromotionClassTypes);
    [[nodiscard]] bool GetEnableWallAttackWholeGameSameReligion() const;
    [[nodiscard]] bool GetEnableWallAttackWholeGameSameReligionPromotionClass(
        UnitPromotionClassTypes, const Simulation::RangedOperations::PromotionClasses&) const;
    // Raw counters for the player religion stream, including nonpositive stacks.
    int& WallAttackCount();
    WallAttackClasses& WallAttackCountsByClass();
    [[nodiscard]] const Instance& GetPlayer() const;
    [[nodiscard]] Instance& EditPlayer();
    [[nodiscard]] bool HasReligiousFoundingUnit(std::span<const bool> can_found) const;
    [[nodiscard]] Simulation::Religion::Id GetGreatPersonFounder() const;
    void ChangeReligiousPressurePerGreatPersonActivated(Simulation::Religion::Id delta);
    [[nodiscard]] Simulation::Religion::Id GetReligiousPressurePerGreatPersonActivated() const;
    void OnGreatPersonActivated(const GameCore::Unit::Instance*, Simulation::Religion::Id person) const;

    void ChangeFaithFromDispersal(Simulation::Religion::Id delta);
    void ChangeFaithHarvestModifier(Simulation::Religion::Id delta);
    [[nodiscard]] Simulation::Religion::Id GetFaithHarvestModifier() const;
    void ChangeFaithChopModifier(Simulation::Religion::Id delta);
    void SetNaturalWonderRelic(Simulation::Religion::Id delta);
    void ChangeReligionBuildingDiscount(Simulation::Religion::Id delta);
    [[nodiscard]] Simulation::Religion::Id GetReligionBuildingDiscount() const;
    [[nodiscard]] Simulation::Religion::Id GetWorshipBuilding(const GameCore::Game::Religion&) const;
    void AddReligiousBuildingModifier(Simulation::Religion::Id yield, Simulation::Religion::Id percent, bool founder_only);
    void SetTreatHolySitesAsHolyCities(bool);
    [[nodiscard]] bool TreatHolySitesAsHolyCities() const;
    void SetTreatAllyCapitalAsHolyCity(bool);
    [[nodiscard]] bool TreatAllyCapitalAsHolyCity() const;
    void ChangeSpreadTradeRoutePressureDestinationModifier(Simulation::Religion::Id delta);
    void ChangeSpreadTradeRoutePressureOriginModifier(Simulation::Religion::Id delta);
    [[nodiscard]] Simulation::Religion::Id GetSpreadTradeRoutePressureDestinationModifier() const;
    [[nodiscard]] Simulation::Religion::Id GetSpreadTradeRoutePressureOriginModifier() const;
    [[nodiscard]] bool GainsAllFollowerBeliefs() const;
    void SetGainsAllFollowerBeliefs(bool);
    [[nodiscard]] bool GainsFounderBeliefOfMajorityReligion() const;
    void SetFounderBeliefOfMajorityReligion(bool);
    [[nodiscard]] bool AdoptsAllyFoundedReligions() const;
    void SetAdoptsAllyFoundedReligions(bool);
    [[nodiscard]] bool IsReligionCreatedBy(Simulation::Religion::Id type, Simulation::Religion::Id founder, const GameCore::Game::Religion&) const;
    void SetSpreadModifier(Simulation::Religion::Id amount, Simulation::Religion::Id technology, Simulation::Religion::Id extra);
    void ChangeSpreadDistance(Simulation::Religion::Id delta);
    [[nodiscard]] Simulation::Religion::Id GetSpreadDistance() const;
    void ChangeUnitsReligionStrengthByReligion(Simulation::Religion::Id index, Simulation::Religion::Id delta);
    [[nodiscard]] Simulation::Religion::Id GetUnitsReligionStrengthByReligion(Simulation::Religion::Id type, Simulation::Religion::Id index) const;
    [[nodiscard]] Simulation::Religion::Id GetCombatLoss() const;
    void ChangeCombatLoss(Simulation::Religion::Id);
    [[nodiscard]] bool HasLaunchedInquisition() const;
    void SetLaunchedInquisition(bool);
    [[nodiscard]] Simulation::Religion::Id GetStartInquisitionCharges() const;
    void SetStartInquisitionCharges(Simulation::Religion::Id);
    [[nodiscard]] Simulation::Religion::Id GetFaithFromDispersal() const;

    [[nodiscard]] Simulation::Religion::Id GetNaturalWonderRelic() const;

    [[nodiscard]] GameCore::City::Religion* GetHolyCity(const GameCore::Game::Religion&) const;
    void SetHolyCity(GameCore::City::Religion*, Simulation::Religion::FoundingEffects&);
    void SetGreatPersonFounder(Simulation::Religion::Id individual);
    [[nodiscard]] Simulation::Religion::Id GetNumBeliefsEarned() const;
    void ChangeNumBeliefsEarned(Simulation::Religion::Id delta, const GameCore::Game::Religion&, Simulation::Religion::FoundingEffects&);

    void DoReligion(const GameCore::Game::Religion&, const Simulation::Religion::FaithInputs&, Simulation::Religion::FaithEffects&);
    void SetFaithBalance(Simulation::Religion::Q8 balance, Simulation::World::Religion&, Simulation::Religion::FaithEffects&);
    void ChangeFaithBalance(Simulation::Religion::Q8 delta, Simulation::World::Religion&, Simulation::Religion::FaithEffects&);
    [[nodiscard]] Simulation::Religion::Q8 GetFaithRateChange() const;
    void SetFaithRateChange(Simulation::Religion::Q8 rate, Simulation::Religion::FaithEffects&);
    void ChangeFaithRateChange(Simulation::Religion::Q8 delta, Simulation::Religion::FaithEffects&);
    void SetPantheon(Simulation::Religion::Id belief, Simulation::World::Religion&);
    [[nodiscard]] bool CanCreatePantheon(bool check_faith, const GameCore::Game::Religion&,
        const Simulation::World::Religion&) const;
    void CheckNotifications(const GameCore::Game::Religion&, Simulation::Religion::FaithEffects&) const;
    void CheckNewPurchases(Simulation::Religion::Q8 delta, const Simulation::Religion::FaithInputs&, Simulation::Religion::FaithEffects&) const;
    [[nodiscard]] bool CanAffordUnit(std::uint32_t city, Simulation::Religion::Id unit, Simulation::Religion::Id formation,
        const Simulation::Religion::FaithInputs&, Simulation::Religion::FaithEffects&) const;
    [[nodiscard]] bool CanAffordBuilding(std::uint32_t city, Simulation::Religion::Id building,
        const Simulation::Religion::FaithInputs&, Simulation::Religion::FaithEffects&) const;
    [[nodiscard]] bool CanAffordDistrict(std::uint32_t city, Simulation::Religion::Id district,
        const Simulation::Religion::FaithInputs&, Simulation::Religion::FaithEffects&) const;
    [[nodiscard]] bool CanAffordPlot(std::uint32_t city, Simulation::PlotCoord&) const;
    [[nodiscard]] Simulation::Religion::FaithYield CalculateFaithYield(const GameCore::Game::Religion&, const Simulation::Religion::FaithInputs&) const;
    [[nodiscard]] Simulation::Religion::Q8 GetFaithYield(const GameCore::Game::Religion&, const Simulation::Religion::FaithInputs&) const;
    void AddBeliefYield(Simulation::Religion::BeliefYieldType, Simulation::Religion::Id yield, std::int32_t amount,
        std::int32_t divisor, Simulation::Religion::Id district = Simulation::Religion::none);
    [[nodiscard]] Simulation::Religion::Q8 GetYieldFromBeliefs(Simulation::Religion::Id yield, const GameCore::Game::Religion&) const;
    void ChangeFaithPerPeacefulReligionFounder(std::int32_t delta);
    [[nodiscard]] std::int32_t GetFaithFromPeacefulReligionFounders(
        const GameCore::Game::Religion&, std::span<const Simulation::Religion::MajorDiplomacy> alive_majors) const;
    [[nodiscard]] Simulation::Religion::Id GetReligionInMajorityOfCities(const GameCore::Game::Religion&) const;
    void SpreadReligionFromOneCity(Simulation::Religion::Id type, const GameCore::City::Religion* source, const GameCore::Game::Religion&) const;
    void SpreadMyReligion(const GameCore::Game::Religion&) const;

    [[nodiscard]] const GameCore::Game::ReligionData* GetReligionCreated(const GameCore::Game::Religion&) const;
    [[nodiscard]] bool HasCreatedReligion(const GameCore::Game::Religion&) const;
    [[nodiscard]] Simulation::Religion::Id GetReligionTypeCreated(const GameCore::Game::Religion&) const;
    [[nodiscard]] std::int32_t GetSpreadModifier() const;
    [[nodiscard]] Simulation::Religion::Q8 GetAdjacentCityReligiousPressure(Simulation::Religion::Id type, const GameCore::City::Religion& source,
        const GameCore::City::Religion& target, const GameCore::Game::Religion&) const;

public:
    // XP2 declaration 0x2b5e670
    void Destruct();
};

} // namespace GameCore::Player

namespace Simulation::Religion {

struct ReligionStats {
    const GameCore::Player::Religion& owner;
    const GameCore::Game::Religion& game;

    [[nodiscard]] Id GetNumBeliefsInReligion() const;
    [[nodiscard]] std::int32_t GetNumCitiesFollowingReligion(bool founded_only) const;
    [[nodiscard]] std::int32_t GetNumFollowers(bool founded_only, bool include_minorities) const;
    [[nodiscard]] std::int32_t GetNumForeignCitiesFollowingReligion(bool founded_only) const;
    [[nodiscard]] std::int32_t GetNumForeignFollowers(bool founded_only) const;
    [[nodiscard]] std::int32_t GetNumDistrictsFollowingReligion(Id district, bool founded_only) const;
    [[nodiscard]] std::int32_t GetNumCitiesFollowingReligionWithWonder(bool founded_only) const;
};

struct Site {
    bool allows_holy_city;
    bool present; // HasDistrict(type, true, false) or HasBuilding(type)
};

// The parent and its referenced city and player must outlive the component.
struct CityView {
    const City& city;
    const GameCore::Player::Religion& owner;
    PlotCoord location;
    std::span<const Site> districts{};
    std::span<const Site> buildings{};
    std::int32_t project_modifier = 0; // Active Project_XP2 row, zero if absent.
    // GetNumDistrictsOfType(type, true, true) by district ID. Missing means zero.
    std::span<const std::int32_t> district_counts{};
    bool has_wonder = false;
};

struct Effects {
    virtual ~Effects() = default;
    virtual void GiveFreeTokenToPlayer(Id sender, Id recipient) = 0;
    virtual void CityChangedReligion(GameCore::City::Religion&, Id previous, Id current) = 0;
    virtual void ReportReligion(const GameCore::City::Religion&, Id current) = 0; // 0x51c84cba
    virtual void PlayerSignal(Id responsible, Id owner, Id current) = 0;
    virtual void SetHasCityConvertedBy(Id owner, Id responsible, const GameCore::City::Religion&) = 0;
    virtual void ReportFollowers(const GameCore::City::Religion&) = 0; // 0x99e85ec6

    // True on a matching alliance definition (hash 0xd71225de) between founders.
    virtual bool ReligiousAlliance(Id first, Id second) const = 0;
    // Pressure from source to target. A reverse route originates at the target.
    // Return zero if the requested directed route does not exist.
    virtual Q8 TradePressure(const GameCore::City::Religion& source, const GameCore::City::Religion& target,
        Id type, bool reverse) const = 0;
};

struct Rules {
    std::int32_t atheism_per_pop = 50;
    std::int32_t holy_city_per_pop = 200;
    std::int32_t adjacent_per_turn = 1;
    std::int32_t holy_city_multiplier = 4;
    std::int32_t holy_site_multiplier = 2;
    std::int32_t adjacent_distance = 10;
    std::int32_t speed_percent = 100;
    bool found_pantheons = true;
    bool found_religions = true;
    Id faith_yield = 5;
    Id pantheon_min_faith = 25;

    [[nodiscard]] Q8 AdjustForGameSpeedInverted(Q8 amount) const;
};

}

namespace GameCore::Game {

struct Religion final : GameCore::Game::Component::IInstance {
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static std::unique_ptr<Religion> CreateComponent(const GameCore::Map::IInstance& map, Simulation::Religion::Effects& effects,
        Simulation::World::Religion& selector);
    static Religion* Edit(Simulation::Components::Game&);
    void Initialize(GameCore::Game::IInstance*) override;
    void DoTurn() override;
    ~Religion() override;

    const GameCore::Map::IInstance& map;
    Simulation::Religion::Effects& effects;
    Simulation::Religion::Rules rules{};
    Simulation::Religion::ReligionStore religions{};
    // Player order, then city order, for each manager query.
    std::span<GameCore::City::Religion* const> alive_cities{};
    std::span<GameCore::City::Religion* const> ever_alive_cities{};
    std::int32_t minimum_faith_next_pantheon = 25;
    std::span<const Simulation::Religion::Id> ever_alive_players{};
    Simulation::Religion::BeliefDefinitions beliefs{};
    std::span<const std::uint32_t> religion_hashes{};

    // Binds the pantheon selector owned by the world turn manager.
    Simulation::World::Religion* world = nullptr;
    Simulation::Requirements::Signal<Simulation::Religion::Id, Simulation::Religion::Id> pantheon_founded{};
    Simulation::Requirements::Signal<Simulation::Religion::Id, Simulation::Religion::Id, Simulation::Religion::Id> belief_added{};
    Simulation::Requirements::Signal<Simulation::Religion::Id, Simulation::Religion::Id> inquisition_launched{}, religion_founded{};
    Simulation::Requirements::Signal<const GameCore::City::Religion*, Simulation::Religion::Id, Simulation::Religion::Id> city_changed_religion{};
    std::uint64_t archive_id = UINT32_MAX;
    Religion(const GameCore::Map::IInstance&, Simulation::Religion::Effects&, Simulation::World::Religion&);
    Religion(const GameCore::Map::IInstance&, Simulation::Religion::Effects&, Simulation::Religion::Rules = {},
             Simulation::Religion::ReligionStore = {}, std::span<GameCore::City::Religion* const> = {},
             std::span<GameCore::City::Religion* const> = {});
    [[nodiscard]] static const Religion* Get(const Simulation::Components::Game&);
    void Initialize(Simulation::World::Religion&);
    void Reset();
    void Uninitialize() override;

    [[nodiscard]] std::span<const ReligionData> GetReligions() const;
    [[nodiscard]] ReligionData* EditReligionCreatedByPlayer(Simulation::Religion::Id player);
    void FoundReligion(const GameCore::Player::Religion&, std::uint32_t religion, const char* name,
                       Simulation::Religion::Id turn, Simulation::Religion::FoundingEffects&);
    void AddBelief(Simulation::Religion::Id player, std::uint32_t belief, Simulation::Religion::FoundingEffects&);
    void UpdateCitiesInReligion(Simulation::Religion::Id type) const;
    void AddBuilding(Simulation::Religion::Id type, Simulation::Religion::Id building);
    void AddUnit(Simulation::Religion::Id type, Simulation::Religion::Id unit);
    [[nodiscard]] bool IsEnabledByThisReligion(Simulation::Religion::Id type, Simulation::Religion::Id building) const;
    [[nodiscard]] bool IsUnitEnabledByThisReligion(Simulation::Religion::Id type, Simulation::Religion::Id unit) const;
    [[nodiscard]] bool IsInSomeReligion(Simulation::Religion::Id belief) const;
    [[nodiscard]] bool HasBeliefEachType(Simulation::Religion::Id type, const GameCore::Player::Religion&) const;
    [[nodiscard]] bool HasBeliefOfClass(std::uint32_t class_hash, Simulation::Religion::Id type) const;
    [[nodiscard]] bool IsNewTypeForReligion(Simulation::Religion::Id belief, Simulation::Religion::Id type) const;

    [[nodiscard]] bool IsInSomePantheon(Simulation::Religion::Id belief, const Simulation::World::Religion&) const;
    void UpdatePlayerCities(Simulation::Religion::Id player) const;
    void FoundPantheon(GameCore::Player::Religion&, std::uint32_t belief, Simulation::World::Religion&, Simulation::Religion::PantheonEffects&) const;

    [[nodiscard]] std::int32_t GetMinimumFaithNextPantheon() const;
    void UpdateNextReligionForCities() const;

    [[nodiscard]] ReligionData* EditReligion(Simulation::Religion::Id type);
    [[nodiscard]] const ReligionData* GetReligion(Simulation::Religion::Id type) const;
    [[nodiscard]] const ReligionData* GetReligionCreatedByPlayer(Simulation::Religion::Id player) const;
    void MarkNearbyCitiesDirty(Simulation::PlotCoord location) const;

    bool HasBeenFounded(GameCore::ReligionTypes eReligion) const;
    bool IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;
    int GetNumBeliefsOfClass(unsigned int uiClassHash, GameCore::ReligionTypes eReligion) const;
};

} // namespace GameCore::Game

namespace GameCore::City {

struct Religion {
    const Simulation::Religion::CityView* parent = nullptr;
    Simulation::Religion::Id majority = Simulation::Religion::none;
    ReligionInCityList entries{};
    Simulation::Religion::Id previous_majority = Simulation::Religion::none;
    Simulation::Religion::Id next = Simulation::Religion::none;
    std::int32_t turns = 0;
    std::int32_t pressure_modifier = 0;
    Simulation::Religion::Id religious_combat_bonus = 0;
    Simulation::Religion::Id extra_religious_heal = 0;
    bool ignore_pressure = false;
    bool ignore_combat = false;
    Simulation::Religion::Id extra_promotions = 0;
    void ChangeNumExtraPromotions(Simulation::Religion::Id delta);
    [[nodiscard]] Simulation::Religion::Id GetNumExtraPromotions() const;
    void ChangeExtraReligiousHeal(Simulation::Religion::Id delta);
    [[nodiscard]] Simulation::Religion::Id GetExtraReligiousHeal() const;
    void ChangeReligiousCombatBonus(Simulation::Religion::Id delta);
    [[nodiscard]] Simulation::Religion::Id GetReligiousCombatBonus() const;
    [[nodiscard]] bool IsReligionIgnoreCombat() const;
    void SetReligionIgnoreCombat(bool);

    [[nodiscard]] static Religion Default();
    [[nodiscard]] static Religion Copy(const Religion&);
    [[nodiscard]] GameCore::Player::Instance& EditPlayer(Simulation::Initialization::Initializer&);
    [[nodiscard]] Simulation::Religion::Id GetLastRealReligion() const;
    void Initialize(const Simulation::Religion::CityView&);
    void Uninitialize();
    [[nodiscard]] const Simulation::Religion::CityView& GetCity() const;
    [[nodiscard]] const GameCore::Player::Religion& GetPlayer() const;
    void DoConquest(Simulation::Religion::Id previous, Simulation::Religion::Id responsible, const Simulation::Religion::CityView&, const GameCore::Game::Religion&);
    [[nodiscard]] Simulation::Religion::Id GetActivePantheon(const Simulation::World::Religion&) const;
    [[nodiscard]] Simulation::Religion::Id GetMajorityReligion() const;
    void SetMajorityReligion(Simulation::Religion::Id type);
    [[nodiscard]] std::int32_t GetNumFollowers(Simulation::Religion::Id type) const;
    static bool MatchesInitiationQuery(Simulation::Religion::Id type, const ReligionInCity&);
    static bool MatchesInitiationUpdate(Simulation::Religion::Id type, const ReligionInCity&);
    [[nodiscard]] bool HasBeenInitiated(Simulation::Religion::Id type) const;
    void SetInitiated(Simulation::Religion::Id type, bool initiated);
    [[nodiscard]] bool CanConvert(const GameCore::Game::Religion&) const;
    [[nodiscard]] Simulation::Religion::Id ComputeReligiousMajority(const GameCore::Game::Religion&, const ReligionInCityList* list = nullptr) const;
    // The population on parent->city must already include the change.
    void DoPopulationChange(std::int32_t delta, const GameCore::Game::Religion&);
    void RecomputeFollowers(Simulation::Religion::Id previous, Simulation::Religion::Id responsible, const GameCore::Game::Religion&);
    void OnPlayerGaveInfluenceToken(const GameCore::Game::Religion&);
    static void AddReligiousPressureToList(Simulation::Religion::Id type, Simulation::Religion::Q8 amount, ReligionInCityList&);
    static void RemoveOtherReligionsFromList(Simulation::Religion::Id keep, std::int32_t percent, ReligionInCityList&);
    void AddReligiousPressure(Simulation::Religion::Id type, Simulation::Religion::Q8 amount, Simulation::Religion::Id responsible, const GameCore::Game::Religion&);
    void RemoveOtherReligions(Simulation::Religion::Id keep, std::int32_t percent);
    void RemovePressureOneReligion(Simulation::Religion::Id type, Simulation::Religion::Q8 amount, Simulation::Religion::Id responsible, const GameCore::Game::Religion&);
    [[nodiscard]] Simulation::Religion::Q8 PressureNeededForMajority(Simulation::Religion::Id type) const;
    void DoReligionFounded(Simulation::Religion::Id type, const GameCore::Game::Religion&);
    void AddOneFollower(Simulation::Religion::Id type, const GameCore::Game::Religion&);
    void SetAllCityToReligion(Simulation::Religion::Id type, const GameCore::Game::Religion&);
    void RecomputeFollowersForList(ReligionInCityList&) const;
    void SimulateSpreadReligion(Simulation::Religion::Id type, std::int32_t remove_percent, Simulation::Religion::Q8 amount,
        Simulation::Religion::Id& projected_majority, std::int32_t& followers, const GameCore::Game::Religion&) const;

    void ChangePressureModifier(std::int32_t delta);
    void SetReligionIgnorePressure(bool value);
    [[nodiscard]] bool IsReligionIgnorePressure() const;
    [[nodiscard]] bool HasHolySite() const;
    [[nodiscard]] Simulation::Religion::Q8 GetPressureFromCity(const GameCore::Game::Religion&) const;
    [[nodiscard]] Simulation::Religion::Q8 GetTotalPressureOnCity(Simulation::Religion::Id type, const GameCore::Game::Religion&) const;
    void SetNextReligionDirty();
    void RecomputeNextReligion(const GameCore::Game::Religion&);

public:
    GameCore::ReligionTypes GetNextReligion() const;
    int GetTurnsToNextReligion() const;
    // Linux XP2 RVA 0x28af250
    Religion& operator=(const Religion&) = default;
    // Linux XP2 RVA 0x28c2c50
    ~Religion() = default;
    void DoFoundCity();

    Simulation::Religion::Q8 GetAdjacentCityReligiousPressure(Simulation::Religion::Id type, const Religion& source, const GameCore::Game::Religion& game,
        std::span<const GameCore::Player::Diplomacy> players, const Simulation::Deals::Treaties* treaties) const;

    void GetReligiousPressureBreakdown(eastl::vector<GameCore::City::CityReligiousPressure>& sources, const GameCore::Game::Religion& game,
        std::span<const GameCore::Player::Diplomacy> players, const Simulation::Deals::Treaties* treaties) const;
    // XP2 declaration 0x28c4dc0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City
