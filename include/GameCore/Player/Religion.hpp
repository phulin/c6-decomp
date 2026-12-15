#pragma once

#include "FAutoVariable.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "Simulation/Religion/Signals.hpp"
#include "Simulation/Religion/Types.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

#include <cstdint>
#include <functional>
#include <span>
#include <vector>

namespace GameCore::City { struct Religion; }
namespace GameCore::Game { struct Religion; struct ReligionData; }
namespace GameCore::Player { struct Instance; }
namespace GameCore::Unit { struct Instance; }
namespace Simulation::RangedOperations { struct PromotionClasses; }
namespace Simulation::ReligiousActions { struct Rules; }
namespace Simulation::World { struct Religion; }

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
