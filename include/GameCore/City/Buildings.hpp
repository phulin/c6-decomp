#pragma once

#include "GameCore/PlotCoord.hpp"
#include "Serialization/SavedText.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <vector>

class AutoVariableString;
namespace GameCore::Map { struct IInstance; }
namespace GameCore::City { struct Instance; struct BuildQueue; }

namespace Simulation {

using GameCore::PlotCoord;

struct CityBuilding {
    std::int16_t location = -1;
    std::int16_t era_created = -1;
    bool pillaged = false;
    std::int16_t units_supported = -1;
};

struct BuildingProduction;
struct BuildingDefinition;
struct CityYields;
namespace Relics { struct Buildings; struct Culture; }
namespace CityTransfer { struct BuildingEntry; }

struct UnitBuildingPrerequisite {
    std::int32_t building = -1; // Missing reference.
    std::int32_t supported = -1;
};

struct BuildingName {
    std::int32_t building = -1;
    SavedText text{};
};

}

namespace GameCore::City {

struct Buildings {
    [[nodiscard]] static Buildings Construct() noexcept;
    std::vector<Simulation::CityBuilding> entries;  // One per building definition.
    std::vector<Simulation::BuildingName> names{};
    Instance* parent = nullptr;

    void Reset(std::size_t count, std::span<const Simulation::UnitBuildingPrerequisite> = {},
        Simulation::CityYields* = nullptr, Simulation::Relics::Buildings* = nullptr);
    void Initialize(Instance&, std::size_t count,
        std::span<const Simulation::UnitBuildingPrerequisite> = {}, Simulation::CityYields* = nullptr, Simulation::Relics::Buildings* = nullptr);
    [[nodiscard]] Instance& EditCity();
    [[nodiscard]] std::uint32_t GetNumBuildings(std::span<const Simulation::BuildingDefinition>) const;
    [[nodiscard]] const Instance& GetCity() const;
    void InitializePostLoad(Simulation::Relics::Buildings&, const Simulation::Relics::Culture*);
    void DoFoundCity();
    [[nodiscard]] bool HasAnyWonders(std::span<const Simulation::BuildingDefinition>) const;
    [[nodiscard]] std::int32_t GetNumWonders(std::span<const Simulation::BuildingDefinition>) const;
    void CopyBuildings(Simulation::CityTransfer::BuildingEntry&&, Simulation::Relics::Buildings&, Simulation::CityYields*);
    void SetEraCreated(std::int32_t index, std::int32_t era);

    [[nodiscard]] std::int32_t GetNumUnitsSupported(std::int32_t index) const;
    void ChangeNumUnitsSupported(std::int32_t index, std::int32_t delta);
    std::uint32_t GetBuildingsAtLocation(std::int32_t plot, std::vector<std::int32_t>& buildings) const;
    [[nodiscard]] std::int32_t GetBuildingLocation(std::int32_t index) const noexcept;
    void SetBuildingLocation(std::int32_t index, std::int32_t plot, const Simulation::BuildingProduction* = nullptr);
    void SetBuildingLocation(std::int32_t index, Simulation::PlotCoord location, const GameCore::Map::IInstance& map,
        const Simulation::BuildingProduction* = nullptr);
    void RemoveBuilding(std::int32_t index, const std::function<void(std::int32_t)>& remove = {},
        const BuildQueue* queue = nullptr);
    [[nodiscard]] bool HasBuilding(std::int32_t index) const noexcept;
    [[nodiscard]] bool IsPillaged(std::int32_t index) const noexcept;
    void SetPillaged(std::int32_t index, bool value, bool force, std::int32_t player,
        BuildQueue& queue, std::int32_t cost);
    [[nodiscard]] std::int32_t GetNumBuildingsAtLocation(std::int32_t plot) const noexcept;
    [[nodiscard]] std::int32_t GetEraCreated(std::int32_t index) const;
    void SetEraCreatedToGameEra(std::int32_t index, std::int32_t game_era);

public:
    // XP2 declaration 0x2863730
    void Destruct();
    // XP2 declaration 0x2863c30
    GameCore::City::Buildings & Assign(const GameCore::City::Buildings & source);
    // XP2 declaration 0x2864f30
    void RestoreVisualState();
    // XP2 declaration 0x2865260
    void RestoreVisibility();
    // XP2 declaration 0x28682c0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City
