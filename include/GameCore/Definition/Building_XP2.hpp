#pragma once

#include "GameCore/Definition/IProperties.hpp"

#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <string>

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; class IProperties; struct Resource; }

namespace Simulation {

// Borrowed query data. One row per building definition with local ownership
// and, for regional entertainment, all copies in the owner's cities.
struct DistrictWork;
struct RegionalBuilding {
    std::int32_t distance;
    std::int32_t extra_range = 0;
    std::int32_t extra_entertainment = 0;
    bool fully_powered = false;
    bool pillaged = false;
    bool present = true;
    bool has_district = true;
    const DistrictWork* instance = nullptr;
    [[nodiscard]] std::int32_t GetExtraRegionalRange() const noexcept;
    [[nodiscard]] std::int32_t GetExtraRegionalEntertainment() const noexcept;
};

// Whole-food rows and effects for a single local building type.
struct BuildingFood {
    std::int32_t base = 0;
    std::span<const std::int32_t> powered_changes{};
    std::int32_t per_era = 0;
    std::int32_t era_created = 0;
    std::int32_t adjustment = 0;
    std::int32_t feature = 0;  // Zero for a missing plot or feature.
    std::int32_t modifier_percent = 0;
    std::int32_t city_states = 0;
};

}

namespace GameCore::Definition {

struct Building_XP2 : IProperties {
    std::int32_t housing = 0;
    std::int32_t entertainment = 0;
    bool present = false;
    bool pillaged = false;
    std::int32_t power_bonus = 0;
    std::int32_t regional_range = 0;
    std::span<const Simulation::RegionalBuilding> regional_copies{};
    Simulation::BuildingFood food{};

    // Building_XP2 definition flags are independent of local damage.
    std::uint32_t building_type_hash = 0;
    bool blocks_coastal_flooding = false, bridge = false, canal_wonder = false;
    bool nuclear_reactor = false, pillage = false, prevents_floods = false;
    std::int32_t cost_per_sea_level = 0, cost_per_tile = 0, required_power = 0;
    const Resource* resource_converted_to_power = nullptr;

    [[nodiscard]] std::int32_t GetEntertainmentBonusWithPower() const noexcept;
    [[nodiscard]] std::uint32_t GetTypeHash() const noexcept;
    [[nodiscard]] bool IsBlocksCoastalFlooding() const noexcept;
    [[nodiscard]] bool IsBridge() const noexcept;
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const noexcept;
    [[nodiscard]] bool IsCanalWonder() const noexcept;
    [[nodiscard]] std::int32_t GetCostMultiplierPerSeaLevel() const noexcept;
    [[nodiscard]] std::int32_t GetCostMultiplierPerTile() const noexcept;
    [[nodiscard]] bool IsNuclearReactor() const noexcept;
    [[nodiscard]] bool IsPillage() const noexcept;
    [[nodiscard]] bool IsPreventsFloods() const noexcept;
    [[nodiscard]] std::int32_t GetRequiredPower() const noexcept;
    [[nodiscard]] const GameCore::Definition::Resource* GetResourceTypeConvertedToPowerReference() const noexcept;

public:
    // XP2 declaration 0x20a12b0
    const GameCore::Definition::Building * GetBuildingReference() const;
    void SetBuildingType(const char * buildingType);
    void SetResourceTypeConvertedToPower(const char* value);
    // XP2 declaration 0x2227980
    Building_XP2();
    Building_XP2(std::int32_t housing, std::int32_t entertainment, bool present, bool pillaged = false,
                 std::int32_t bonus = 0, std::int32_t range = 0, std::span<const Simulation::RegionalBuilding> copies = {});
    Building_XP2(const Building_XP2&) = default;
    Building_XP2& operator=(const Building_XP2&) = default;
    Building_XP2(Building_XP2&&) = default;
    Building_XP2& operator=(Building_XP2&&) = default;
    void SetDatabaseRowId(std::int32_t value);
    void SetIsBlocksCoastalFlooding(bool value);
    void SetIsBridge(bool value);
    void SetIsCanalWonder(bool value);
    void SetCostMultiplierPerSeaLevel(std::int32_t value);
    void SetCostMultiplierPerTile(std::int32_t value);
    void SetEntertainmentBonusWithPower(std::int32_t value);
    void SetIsNuclearReactor(bool value);
    void SetIsPillage(bool value);
    void SetIsPreventsDrought(bool value);
    void SetIsPreventsFloods(bool value);
    void SetRequiredPower(std::int32_t value);
    // XP2 declaration 0x22796d0
    // XP2 declaration 0x2279700
    ~Building_XP2() override;
    std::int32_t GetDatabaseRowId() const;
    const GameCore::Definition::Building* building_reference{};
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    void SetResourceTypeConvertedToPowerReference(const GameCore::Definition::Resource * resourceTypeConvertedToPowerReference);
    void SetCollectionIndex(std::uint32_t value);
    std::string m_BuildingType{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;

    std::int32_t database_row_id{};
    bool prevents_drought{};
    std::optional<std::string> resource_type_converted_to_power{};
    std::uint32_t collection_index{};
};

} // namespace GameCore::Definition
