#pragma once

#include "FAutoVariable.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/EventManager.hpp"
#include "GameCore/City/Instance/BuildingYields.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/City/Turn.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "Simulation/FoundCity/CInstance.hpp"
#include "Simulation/FoundCity/CityArchive.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "Simulation/FoundCity/Types.hpp"
#include "Simulation/PlotYield/CityState.hpp"
#include "Simulation/Religion/City.hpp"
#include "XP2/Types.hpp"

#include <array>
#include <functional>
#include <memory>
#include <new>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace GameEffects::Objects { struct ModifierObject; }
namespace Simulation::Initialization { struct Initializer; }
namespace Simulation::FoundCity {
[[nodiscard]] bool IsGameStateLocked(const Initialization::Initializer&);

// Addresses must remain stable. The city turn, identity and religion components
// borrow their owning city's population and the live player's religion.
struct LoadedCity;
struct CityConstruction;
struct Parameters;
}

namespace GameCore::City {

struct Instance : Simulation::FoundCity::CInstance {
    std::shared_ptr<Simulation::FoundCity::LoadedCity> loaded{}; // Owns production and tourism bindings for a loaded city.
    Citizens citizens{};
    Simulation::CityTurnState turn{city, queue, citizens};
    TurnManager turn_manager{};
    EventManager events{};
    Simulation::GrowthSources& growth = city.growth.sources;
    Simulation::Religion::CityView view;
    Religion faith{};
    GameCore::AI::CityBuild* m_pCityBuildAI{}; // Borrowed from CityManager.
    bool original_capital = false, center_complete = false, has_city_build_ai = true;
    Simulation::FoundCity::Id founded = -1;
    Simulation::FoundCity::Hash transfer = Simulation::Initialization::none;
    std::string name{};

    // Yield queries borrow this stable city state and the world's loaded rules.
    Simulation::PlotYield::CityState plot_state{key, -1, &buildings};
    std::optional<Simulation::CityYields> yields{};
    std::vector<Simulation::FoundCity::Id> per_unit{}, per_building{}, per_wonder{}, per_terrain_class{};
    std::vector<Simulation::FoundCity::Id> population_unit_created{};
    Simulation::FoundCity::Id max_unit_level = 2, unit_experience_q8 = 0, great_person_bonus_percent = 0;
    bool settler_consume_pop = true;
    Simulation::FoundCity::Id espionage_defense = 0, prevent_bypass = 0, prevent_melee = 0;
    Simulation::FoundCity::Id last_barbarian_invasion = -1, wonder_envoys = 0;
    Simulation::FoundCity::Hash city_build_ai_id = Simulation::Initialization::none;
    std::array<Simulation::FoundCity::Id, 64> last_warmonger_penalty{};

    Resources resources{key, yields, growth.amenities.extra_per_local_luxury};
    Gold gold = Gold::Construct();
    Simulation::FoundCity::Hash controller_id = Simulation::Initialization::none;
    mutable std::shared_ptr<GameEffects::Objects::ModifierObject> modifier{};
    std::array<std::function<void()>, 3> subscriptions{};
    std::function<void(Simulation::FoundCity::Hash, GameCore::Player::ComponentID, Simulation::FoundCity::Id)> yield_report{};
    std::function<void(Simulation::FoundCity::Hash, GameCore::Player::ComponentID, Simulation::FoundCity::Id)> population_report{};
    Simulation::CityYieldEffects fallback{};
    Simulation::FoundCity::Id per_unit_fallback = 0, per_building_fallback = 0, per_wonder_fallback = 0, per_terrain_class_fallback = 0;

    // Close the archive before its borrowed values leave scope, including on
    // failed construction. The transfer manager owns the three transfer fields.
    Simulation::FoundCity::CityArchive archive;
    Districts districts{queue.effects.districts};
    Simulation::FoundCity::CityArchive::Through district_fields{archive, &districts};
    Buildings buildings = Buildings::Construct();
    Simulation::FoundCity::CityArchive::Through building_fields{archive, &buildings};
    std::uint64_t& archive_id = archive.getHeader().m_id;
    FAutoVariable<Trade, Instance> m_kTrade;
    Simulation::FoundCity::CityArchive::Tail archive_tail{archive};
private:
    FAutoArchive& RegisterThroughResources(Simulation::WorkerCityID, const Simulation::FoundCity::CityConstruction&);
public:
    void MarkEdited(const void* field);
    bool ResetArchiveVariable(std::string_view name, Simulation::GoldResetScalars = {});

    Instance(Simulation::WorkerCityID, const GameCore::Player::Religion&, GameCore::Game::Signals* = nullptr);
    Instance(Simulation::WorkerCityID, const GameCore::Player::Religion&, const Simulation::FoundCity::CityConstruction&);
    virtual ~Instance();
    static void operator delete(Instance*, std::destroying_delete_t) noexcept;
    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;
    void Initialize(const Simulation::FoundCity::Parameters&);
    // Assign while constructing or loading a record, before roster insertion.
    void SetComponentID(Simulation::FoundCity::Id owner, Simulation::FoundCity::Hash id);
    [[nodiscard]] GameCore::Player::ComponentID GetComponentID() const;
    [[nodiscard]] Simulation::FoundCity::Id GetOwner() const;
    [[nodiscard]] Simulation::FoundCity::Hash GetID() const;
    [[nodiscard]] const Simulation::PlotCoord& GetLocation() const;
    [[nodiscard]] Simulation::FoundCity::Id GetLastBarbarianInvasionTurn() const;
    void SetLastBarbarianInvasionTurn(Simulation::FoundCity::Id);
    [[nodiscard]] Simulation::FoundCity::Id GetX() const;
    [[nodiscard]] Simulation::FoundCity::Id GetY() const;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* GetPlot(const GameCore::Map::IInstance&) const;
    [[nodiscard]] bool IsCapital() const;
    [[nodiscard]] bool IsCityState(const Simulation::Initialization::Initializer&) const;
    [[nodiscard]] bool IsHuman(const Simulation::Initialization::Initializer&) const;
    [[nodiscard]] bool IsAI(const Simulation::Initialization::Initializer&) const;
    [[nodiscard]] bool IsStateLocked(const Simulation::Initialization::Initializer&) const;
    [[nodiscard]] const BuildQueue& GetBuildQueue() const;
    [[nodiscard]] BuildQueue& EditBuildQueue();
    void AddDynamicAdjacencyBonus(DistrictTypes district, TerrainTypes terrain, FeatureTypes feature,
        bool river, int appeal, bool adjacentDistrict, YieldTypes yield, int tilesRequired,
        int amount, LocalizationString description);
    void RemoveDynamicAdjacencyBonus(DistrictTypes district, TerrainTypes terrain, FeatureTypes feature,
        bool river, int appeal, bool adjacentDistrict, YieldTypes yield);
    void AddImprovementAdjacencyBonus(DistrictTypes district, ImprovementTypes improvement, YieldTypes yield,
        int tilesRequired, int amount, LocalizationString description);
    void RemoveImprovementAdjacencyBonus(DistrictTypes district, ImprovementTypes improvement, YieldTypes yield);
    void AddYieldPerTerrainType(TerrainTypes terrain, YieldTypes yield, FixedPoint amount);
    void RemoveYieldPerTerrainType(TerrainTypes terrain, YieldTypes yield, FixedPoint amount);
    void AddCityAllowedImprovement(ImprovementTypes);
    void RemoveCityAllowedImprovement(ImprovementTypes);
    [[nodiscard]] bool GetCityAllowedImprovement(ImprovementTypes) const;
    [[nodiscard]] Districts& EditDistricts();
    [[nodiscard]] Simulation::DistrictWork* EditDistrict();
    [[nodiscard]] Religion& EditReligion();
    [[nodiscard]] Trade& EditTrade();
    void ChangeWonderGrantEnvoys(Simulation::FoundCity::Id delta);
    [[nodiscard]] Simulation::FoundCity::Id GetWonderGrantEnvoys() const;
    [[nodiscard]] CulturalIdentity& EditCulturalIdentity();
    [[nodiscard]] Power& EditPower();
    [[nodiscard]] const Districts& GetDistricts() const;
    [[nodiscard]] const Simulation::DistrictWork* GetDistrict() const;
    [[nodiscard]] const Buildings& GetBuildings() const;
    Buildings& EditBuildings();
    [[nodiscard]] const Growth& GetGrowth() const;
    [[nodiscard]] Growth& EditGrowth();
    [[nodiscard]] TurnManager& EditTurnManager();
    [[nodiscard]] bool IsDelayedDeath() const;
    [[nodiscard]] const Citizens& GetCitizens() const;
    Citizens& EditCitizens();
    [[nodiscard]] const Power& GetPower() const;
    [[nodiscard]] const CulturalIdentity& GetCulturalIdentity() const;
    [[nodiscard]] const Religion& GetReligion() const;
    [[nodiscard]] const Resources& GetResources() const;
    [[nodiscard]] Resources& EditResources();
    [[nodiscard]] const Gold& GetGold() const;
    [[nodiscard]] Gold& EditGold();
    [[nodiscard]] const Trade& GetTrade() const;
    [[nodiscard]] const Culture& GetCulture() const;
    [[nodiscard]] Culture& EditCulture();
    [[nodiscard]] const Combat& GetCombat() const;
    [[nodiscard]] Combat& EditCombat();
    [[nodiscard]] const Simulation::PlotYield::PropertyMap& GetDynamicProperties() const;
    [[nodiscard]] Simulation::PlotYield::PropertyMap& EditDynamicProperties();
    [[nodiscard]] std::shared_ptr<GameEffects::Objects::ModifierObject> GetModifierObject() const;
    void SetModifierObject(std::shared_ptr<GameEffects::Objects::ModifierObject>) const;
    void SubscribeToSignals(GameCore::Game::Signals*);
    void UnsubscribeFromSignals(bool has_game);
    void SetAiController(Simulation::FoundCity::Hash id);

    void ChangeHousingPerDistrict(Simulation::FoundCity::Id delta);
    [[nodiscard]] Simulation::FoundCity::Id GetHousingPerDistrict() const;
    void ChangeEspionageDefenseBonus(Simulation::FoundCity::Id delta);
    [[nodiscard]] Simulation::FoundCity::Id GetEspionageDefenseBonus() const;
    void SetSettlerConsumePop(bool value);
    [[nodiscard]] bool GetSettlerConsumePop() const;
    void ChangePopulationUnitCreated(Simulation::FoundCity::Id delta, Simulation::FoundCity::Id unit);
    void SetPreventBypassOuterDefenses();
    void RemovePreventBypassOuterDefenses();
    void SetPreventMeleeAttackOuterDefenses();
    void RemovePreventMeleeAttackOuterDefenses();

    void ChangeBuildingProductionBonus(Simulation::FoundCity::Id delta);
    void ChangeDistrictProductionBonus(Simulation::FoundCity::Id delta);
    void ChangeUnitProductionBonus(Simulation::FoundCity::Id delta);
    [[nodiscard]] Simulation::FoundCity::Id GetBuildingProductionBonus() const;
    [[nodiscard]] Simulation::FoundCity::Id GetDistrictProductionBonus() const;
    [[nodiscard]] Simulation::FoundCity::Id GetUnitProductionBonus() const;
    void ChangeYieldModifierFromFaithCity(GameCore::YieldTypes type, int delta);
    void ChangeYieldPerTerrainClassCities(GameCore::YieldTypes type, int delta);
    void ChangeYieldPerDistrict(GameCore::YieldTypes type, int delta);
    void ChangeYieldPerBuildingComplete(GameCore::YieldTypes, int);
    void ChangeYieldPerWonderComplete(GameCore::YieldTypes, int);
    [[nodiscard]] int GetYieldPerBuildingComplete(GameCore::YieldTypes);
    [[nodiscard]] int GetYieldPerWonderComplete(GameCore::YieldTypes);
    void ChangeYieldPerFlood(GameCore::YieldTypes type, int delta);
    [[nodiscard]] int GetYieldPerFlood(GameCore::YieldTypes type) const;
    void ChangeYieldPerUnitComplete(GameCore::YieldTypes type, int delta);
    [[nodiscard]] int GetYieldPerUnitComplete(GameCore::YieldTypes type);
    void ChangeExtraYieldPerPopulation(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id delta_q8);
    [[nodiscard]] Simulation::FoundCity::Id GetExtraYieldPerPopulation(Simulation::FoundCity::Id yield) const;
    void ChangeYieldChangesBonusWithPowerModifier(GameCore::YieldTypes type, int delta);
    [[nodiscard]] Simulation::FoundCity::Id GetYieldChangesBonusWithPowerModifier(Simulation::FoundCity::Id yield) const;
    [[nodiscard]] Simulation::FoundCity::Id GetYieldModifierFromFaithCity(Simulation::FoundCity::Id yield) const;
    void ChangeAllowIncomingRegionalStackingCount(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id delta);
    void SetYieldModifier(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id value);
    void SetFollowerYieldModifier(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id value);
    void SetYieldModifierPerGovernorTitle(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id value_q8);
    void SetYieldChange(Simulation::FoundCity::Id yield, Simulation::FoundCity::Id value);
    Simulation::FoundCity::Id GetYieldModifier(Simulation::FoundCity::Id yield) const;
    void ChangeFollowerYieldModifier(GameCore::YieldTypes type, int delta);
    void ChangeYieldChange(GameCore::YieldTypes yield, int delta);
    void ChangeYieldModifier(GameCore::YieldTypes yield, int delta);
    void GetCityYields(std::vector<Simulation::GameAttribute>&) const;
    void GetCityBuildingYields(std::vector<Simulation::FoundCity::BuildingYieldRow>&) const;
    void GetCityBuildingPotentialYields(std::vector<Simulation::FoundCity::BuildingYieldRow>&, bool powered) const;
    void ChangeGreatPersonPointBonusPercent(int delta);
    int GetGreatPersonPointBonusPercent() const;
    void ChangeHousingFromStartingEraModifier(Simulation::FoundCity::Id delta);
    void ChangeAmenitiesFromStartingEra(Simulation::FoundCity::Id delta);

public:
    using BuildingYields = Simulation::FoundCity::BuildingYieldRow;
    const GameCore::AI::CityBuild & GetCityBuildAI() const;
    void SetCityBuildAI(GameCore::AI::CityBuild * ai);
    Simulation::FoundCity::Hash GetAiController() const;
    GameCore::AI::CityBuild & EditCityBuildAI();
    void ChangeMaxUnitLevel(int iDelta);
    bool HasCityBuildAI() const;
    // XP2 declaration 0x2894350
    bool IsKindOf(unsigned int uiType) const;
    bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2894b30
    const char * GetName() const;
    // XP2 declaration 0x2894b40
    const GameCore::LocalizationString & GetLocalizedName() const;
    void SetLocalizedName(const GameCore::LocalizationString & szName);
    // XP2 declaration 0x2898500
    bool RestoreVisualState();
    // XP2 declaration 0x2898630
    bool RestoreVisibility();
    void ReleaseCityBuildAI();
    void RestoreCityBuildAI();
    void PostAutoArchiveCreate();
    FAutoArchive& GetAutoArchive();
};

} // namespace GameCore::City
