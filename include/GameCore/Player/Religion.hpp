#pragma once

#include "FAutoArchive.hpp"
#include "GameCore/ParentPtr.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Message/Handle.hpp"
#include <memory>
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
    bool has_spread_tech = false;
    const Simulation::ReligiousActions::Rules* actions = nullptr;
    std::uint64_t archive_id = UINT32_MAX;
    Religion(int id = -1, std::uint32_t level = 0, bool major = true, Simulation::ArchiveSync* sync = nullptr);
    explicit Religion(Instance* owner, int id);

    using WallAttackClasses = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
    FAutoArchiveClassContainer<Religion> m_syncArchive;
    ParentPtr<Instance> parent;
    Game::Religion* m_pGameReligion = nullptr;
    FAutoVariable<FixedPointT<8>, Religion> m_xFaithBalance{"m_xFaithBalance", m_syncArchive};
    FAutoVariable<FixedPointT<8>, Religion> m_xFaithRateChange{"m_xFaithRateChange", m_syncArchive};
    FAutoVariable<BeliefTypes, Religion> m_ePantheonType{"m_ePantheonType", m_syncArchive};
    FAutoVariable<int, Religion> m_iNumBeliefsEarned{"m_iNumBeliefsEarned", m_syncArchive};
    FAutoVariable<int, Religion> m_eGreatPersonFounder{"m_eGreatPersonFounder", m_syncArchive, -1};
    FAutoVariable<Simulation::PlotCoord, Religion> m_kHolyCityCoord{"m_kHolyCityCoord", m_syncArchive, Simulation::PlotCoord{-9999, -9999}};
    FAutoVariable<std::vector<Simulation::Religion::BeliefYield>, Religion> m_BeliefYields{"m_BeliefYields", m_syncArchive};
    FAutoVariable<std::vector<Simulation::WorshipModifier>, Religion> m_BuildingYieldModifiers{"m_BuildingYieldModifiers", m_syncArchive};
    FAutoVariable<int, Religion> m_iReligionBuildingDiscount{"m_iReligionBuildingDiscount", m_syncArchive};
    FAutoVariable<int, Religion> m_iSpreadDistance{"m_iSpreadDistance", m_syncArchive, 10};
    FAutoVariable<int, Religion> m_iCombatLoss{"m_iCombatLoss", m_syncArchive};
    FAutoVariable<int, Religion> m_bInquisition{"m_bInquisition", m_syncArchive};
    FAutoVariable<bool, Religion> m_bGainsAllFollowerBeliefs{"m_bGainsAllFollowerBeliefs", m_syncArchive};
    FAutoVariable<bool, Religion> m_bFounderBeliefOfMajorityReligion{"m_bFounderBeliefOfMajorityReligion", m_syncArchive};
    FAutoVariable<int, Religion> m_iFaithPerPeacefulReligionFounder{"m_iFaithPerPeacefulReligionFounder", m_syncArchive};
    FAutoVariable<int, Religion> m_iSpreadMultiplier{"m_iSpreadMultiplier", m_syncArchive};
    FAutoVariable<int, Religion> m_eSpreadEnhancingTech{"m_eSpreadEnhancingTech", m_syncArchive, -1};
    FAutoVariable<int, Religion> m_iTechEnabledSpreadMultiplier{"m_iTechEnabledSpreadMultiplier", m_syncArchive};
    FAutoVariable<int, Religion> m_iNaturalWonderRelic{"m_iNaturalWonderRelic", m_syncArchive};
    FAutoVariable<int, Religion> m_iFaithFromDispersal{"m_iFaithFromDispersal", m_syncArchive};
    FAutoVariable<int, Religion> m_iReligiousPressurePerGreatPersonActivated{"m_iReligiousPressurePerGreatPersonActivated", m_syncArchive};
    FAutoVariable<int, Religion> m_aiEnableWallAttackWholeGameSameReligion{"m_aiEnableWallAttackWholeGameSameReligion", m_syncArchive};
    FAutoVariable<WallAttackClasses, Religion> m_aiEnableWallAttackWholeGameSameReligionPromotionClass{"m_aiEnableWallAttackWholeGameSameReligionPromotionClass", m_syncArchive};
    FAutoVariable<int, Religion> m_iStartInquisitionCharges{"m_iStartInquisitionCharges", m_syncArchive, -1};
    FAutoVariable<int, Religion> m_iSpreadTradeRoutePressureDestinationModifier{"m_iSpreadTradeRoutePressureDestinationModifier", m_syncArchive};
    FAutoVariable<int, Religion> m_iSpreadTradeRoutePressureOriginModifier{"m_iSpreadTradeRoutePressureOriginModifier", m_syncArchive};
    FAutoVariable<int, Religion> m_iAddFaithHarvestModifier{"m_iAddFaithHarvestModifier", m_syncArchive};
    FAutoVariable<int, Religion> m_iAddFaithChopModifier{"m_iAddFaithChopModifier", m_syncArchive};
    FAutoVariable<int, Religion> m_iAddFaithBarbarianPlunderModifier{"m_iAddFaithBarbarianPlunderModifier", m_syncArchive};
    FAutoVariable<int, Religion> m_bAdoptsAllyFoundedReligions{"m_bAdoptsAllyFoundedReligions", m_syncArchive};
    FAutoVariable<int, Religion> m_bTreatAllyCapitalAsHolyCity{"m_bTreatAllyCapitalAsHolyCity", m_syncArchive};
    FAutoVariable<int, Religion> m_bTreatHolySitesAsHolyCity{"m_bTreatHolySitesAsHolyCity", m_syncArchive};
    FAutoVariable<WallAttackClasses, Religion> m_aUnitsReligionStrengthByReligion{"m_aUnitsReligionStrengthByReligion", m_syncArchive};
    std::shared_ptr<Message::ISignal> activation_endpoint;
    Message::Handle m_kGreatPersonActivatedHandle;

    int& faith_rate_change = m_xFaithRateChange.m_value.raw;
    int& beliefs_earned = m_iNumBeliefsEarned.m_value;
    int& great_person_founder = m_eGreatPersonFounder.m_value;
    Simulation::PlotCoord& holy_city = m_kHolyCityCoord.m_value;
    std::vector<Simulation::Religion::BeliefYield>& belief_yields = m_BeliefYields.m_value;
    std::vector<Simulation::WorshipModifier>& worship_modifiers = m_BuildingYieldModifiers.m_value;
    int& building_discount = m_iReligionBuildingDiscount.m_value;
    int& spread_distance = m_iSpreadDistance.m_value;
    int& combat_loss = m_iCombatLoss.m_value;
    int& launched_inquisition = m_bInquisition.m_value;
    bool& all_follower_beliefs = m_bGainsAllFollowerBeliefs.m_value;
    bool& majority_founder_belief = m_bFounderBeliefOfMajorityReligion.m_value;
    int& faith_per_peaceful_founder = m_iFaithPerPeacefulReligionFounder.m_value;
    int& spread_modifier = m_iSpreadMultiplier.m_value;
    int& spread_tech = m_eSpreadEnhancingTech.m_value;
    int& tech_modifier = m_iTechEnabledSpreadMultiplier.m_value;
    int& natural_wonder_relic = m_iNaturalWonderRelic.m_value;
    int& dispersal_faith = m_iFaithFromDispersal.m_value;
    int& great_person_pressure = m_iReligiousPressurePerGreatPersonActivated.m_value;
    int& start_inquisition_charges = m_iStartInquisitionCharges.m_value;
    int& trade_destination = m_iSpreadTradeRoutePressureDestinationModifier.m_value;
    int& trade_origin = m_iSpreadTradeRoutePressureOriginModifier.m_value;
    int& faith_harvest = m_iAddFaithHarvestModifier.m_value;
    int& faith_chop = m_iAddFaithChopModifier.m_value;
    int& faith_barbarian_plunder = m_iAddFaithBarbarianPlunderModifier.m_value;
    int& adopts_ally_religions = m_bAdoptsAllyFoundedReligions.m_value;
    int& ally_capital_as_holy_city = m_bTreatAllyCapitalAsHolyCity.m_value;
    int& holy_sites_as_holy_cities = m_bTreatHolySitesAsHolyCity.m_value;
    WallAttackClasses& strength_by_religion = m_aUnitsReligionStrengthByReligion.m_value;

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
    ~Religion();
};

} // namespace GameCore::Player
