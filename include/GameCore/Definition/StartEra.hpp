#pragma once

#include "GameCore/Definition/IProperties.hpp"

#include "Simulation/Initialization/Types.hpp"
#include "XP2/Types.hpp"

#include <cstdint>
#include <memory>
#include <string>

namespace GameCore::Definition {

struct StartEra : IProperties {
    Simulation::Initialization::Hash type{};
    Simulation::Initialization::Id year{};
    Simulation::Initialization::Id district_production_rate = 0;
    bool obsolete_religion = false;
    std::string era_type{};
    bool ignore_goody_hut_turn = false;
    Simulation::Initialization::Id faith = 0;
    Simulation::Initialization::Id gold = 0;
    Simulation::Initialization::Id growth_rate = 0;
    Simulation::Initialization::Id production_rate = 0;
    Simulation::Initialization::Id starting_amenities_capital = 0;
    Simulation::Initialization::Id starting_amenities_other_cities = 0;
    Simulation::Initialization::Id starting_housing_capital = 1;
    Simulation::Initialization::Id starting_housing_other_cities = 1;
    Simulation::Initialization::Id starting_melee_strength_major = 0;
    Simulation::Initialization::Id starting_melee_strength_minor = 0;
    Simulation::Initialization::Id starting_population_capital = 1;
    Simulation::Initialization::Id starting_population_other_cities = 1;
    Simulation::Initialization::Id starting_ranged_strength_major = 0;
    Simulation::Initialization::Id starting_ranged_strength_minor = 0;
    Simulation::Initialization::Id tiles = 0;

    [[nodiscard]] Simulation::Initialization::Hash GetTypeHash() const;
    [[nodiscard]] const char* GetEraType() const;
    [[nodiscard]] Simulation::Initialization::Hash GetEraTypeHash() const;
    [[nodiscard]] Simulation::Initialization::Id GetFaith() const;
    [[nodiscard]] Simulation::Initialization::Id GetGold() const;
    [[nodiscard]] Simulation::Initialization::Id GetGrowthRate() const;
    [[nodiscard]] bool IsIgnoreGoodyHutTurn() const;
    [[nodiscard]] bool IsObsoleteReligion() const;
    [[nodiscard]] Simulation::Initialization::Id GetProductionRate() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingAmenitiesCapital() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingAmenitiesOtherCities() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingHousingCapital() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingHousingOtherCities() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingMeleeStrengthMajor() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingMeleeStrengthMinor() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingPopulationCapital() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingPopulationOtherCities() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingRangedStrengthMajor() const;
    [[nodiscard]] Simulation::Initialization::Id GetStartingRangedStrengthMinor() const;
    [[nodiscard]] Simulation::Initialization::Id GetTiles() const;
    [[nodiscard]] Simulation::Initialization::Id GetYear() const;
    [[nodiscard]] Simulation::Initialization::Id GetDistrictProductionRate() const;

public:
    void SetEraType(const char * eraType);
    // XP2 declaration 0x226edf0
    StartEra();
    StartEra(std::uint32_t hash, std::int32_t year, std::int32_t rate = 0);
    StartEra(const StartEra&) = default;
    StartEra& operator=(const StartEra&) = default;
    StartEra(StartEra&&) = default;
    StartEra& operator=(StartEra&&) = default;
    static std::unique_ptr<StartEra> Create();
    void SetDatabaseRowId(std::int32_t value);
    void SetDistrictProductionRate(std::int32_t value);
    void SetFaith(std::int32_t value);
    void SetIsFirstTurnCivicChange(bool value);
    void SetGold(std::int32_t value);
    void SetGrowthRate(std::int32_t value);
    void SetIsIgnoreGoodyHutTurn(bool value);
    void SetIsObsoleteReligion(bool value);
    void SetProductionRate(std::int32_t value);
    void SetStartingAmenitiesCapital(std::int32_t value);
    void SetStartingAmenitiesOtherCities(std::int32_t value);
    void SetStartingHousingCapital(std::int32_t value);
    void SetStartingHousingOtherCities(std::int32_t value);
    void SetStartingMeleeStrengthMajor(std::int32_t value);
    void SetStartingMeleeStrengthMinor(std::int32_t value);
    void SetStartingPopulationCapital(std::int32_t value);
    void SetStartingPopulationOtherCities(std::int32_t value);
    void SetStartingRangedStrengthMajor(std::int32_t value);
    void SetStartingRangedStrengthMinor(std::int32_t value);
    void SetTiles(std::int32_t value);
    void SetYear(std::int32_t value);
    // XP2 declaration 0x2280590
    // XP2 declaration 0x22805c0
    ~StartEra() override;
    std::int32_t GetDatabaseRowId() const;
    void SetCollectionIndex(std::uint32_t value);
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const GameCore::Definition::Era* era_reference{};
    void SetEraReference(const GameCore::Definition::Era * eraReference);

    std::int32_t database_row_id{};
    bool first_turn_civic_change{};
    std::uint32_t collection_index{};
};

} // namespace GameCore::Definition
