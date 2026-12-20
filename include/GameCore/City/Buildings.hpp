#pragma once

#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Simulation/BuildingName.hpp"
#include "Simulation/CityBuilding.hpp"
#include "Simulation/Relics/Extra.hpp"
#include "Simulation/UnitBuildingPrerequisite.hpp"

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

struct BuildingProduction;
struct BuildingDefinition;
struct CityYields;
namespace Relics { struct Buildings; struct Culture; }
namespace CityTransfer { struct BuildingEntry; }

} // namespace Simulation

namespace GameCore::City {

struct Buildings {
    Buildings() = default;
    Buildings(std::vector<Simulation::CityBuilding>);
    Buildings(const Buildings&);
    void RemoveAllBuildings();
    void Release();
    [[nodiscard]] static Buildings Construct() noexcept;
    std::vector<Simulation::CityBuilding> entries;  // One per building definition.
    std::vector<GreatWorkBuilding> works{};
    std::vector<Simulation::Relics::Extra> extra{};
    std::vector<Simulation::BuildingName> names{};
    Instance* parent = nullptr;
    // The archive's yield bindings stay local even when assignment changes the parent.
    Instance* archive_owner = nullptr;
    std::vector<Simulation::UnitBuildingPrerequisite> prerequisites{};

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
    ~Buildings();
    // XP2 declaration 0x2863c30
    Buildings& operator=(const Buildings&);
    // XP2 declaration 0x2864f30
    void RestoreVisualState();
    // XP2 declaration 0x2865260
    void RestoreVisibility();
    // XP2 declaration 0x28682c0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City
