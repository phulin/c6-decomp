#pragma once

#include "GameCore/Definition/IProperties.hpp"

#include "XP2/Types.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/ParentPtr.hpp"
#include "Types/Vector.hpp"
#include <EASTL/vector.h>
#include <memory>
#include "GameCore/Player/ResourceSource.hpp"
#include "GameCore/Player/ResourceSourceSummary.hpp"

#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Player/ResourceEffects.hpp"
#include "Simulation/Economic.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace GameCore::City { struct Resources; }
namespace GameCore::Player { struct Instance; }
namespace Simulation::Initialization { struct Initializer; struct ResourcesStream; }
namespace Simulation::Influence { struct EnvoyOrders; }
namespace GameCore::Map::Improvement { struct Builder; }

namespace Simulation {
namespace PlotYield { struct Player; }
struct UnitActivation;

struct GrowthPlots;
struct PowerCity;
struct PowerNetwork;
struct PowerFuel;

struct ResourceStock {
    std::array<std::int32_t, 3> amounts{};
    std::int32_t reserved = 0;
    std::int32_t bans = 0;
    std::int32_t no_cap = 0;
};

// The stock API exposes rows over four independently archived columns.
struct ResourceStockView {
    struct Amounts {
        int* data;
        int& operator[](std::size_t i) const { return data[i]; }
        Amounts& operator=(std::array<int, 3> values) {
            std::copy(values.begin(), values.end(), data);
            return *this;
        }
    } amounts;
    int &reserved, &bans, &no_cap;
    ResourceStockView& operator=(const ResourceStock& row);
};

struct CityResource {
    std::uint32_t city;
    std::int32_t resource;  // Definition index.
    bool operator==(const CityResource&) const = default;
};

}

namespace GameCore::Definition {

struct Resource_Consumption : IProperties {
    bool accumulate{};
    std::int32_t base_rate{};
    std::int32_t improved_rate{};
    std::int32_t stockpile_cap{};
    std::optional<std::int32_t> obsolete_tech{};

    std::int32_t database_row_id = 0;
    std::uint32_t collection_index = 0;
    std::uint32_t type_hash = 0;
    std::string type_name{};
    std::optional<std::string> obsolete_tech_name{};
    std::int32_t co2_per_kwh = 0, power_provided = 0;
    const Resource* resource = nullptr;
    const Technology* technology = nullptr;

    [[nodiscard]] std::int32_t GetDatabaseRowId() const noexcept;
    void SetDatabaseRowId(std::int32_t value) noexcept;
    void SetCollectionIndex(std::uint32_t value) noexcept;
    [[nodiscard]] bool IsAccumulate() const noexcept;
    void SetIsAccumulate(bool value) noexcept;
    [[nodiscard]] std::int32_t GetBaseExtractionRate() const noexcept;
    void SetBaseExtractionRate(std::int32_t value) noexcept;
    [[nodiscard]] std::int32_t GetImprovedExtractionRate() const noexcept;
    void SetImprovedExtractionRate(std::int32_t value) noexcept;
    [[nodiscard]] std::int32_t GetCO2perkWh() const noexcept;
    void SetCO2perkWh(std::int32_t value) noexcept;
    [[nodiscard]] std::int32_t GetPowerProvided() const noexcept;
    void SetPowerProvided(std::int32_t value) noexcept;
    [[nodiscard]] std::int32_t GetStockpileCap() const noexcept;
    void SetStockpileCap(std::int32_t value) noexcept;
    [[nodiscard]] const Resource* GetResourceReference() const noexcept;
    void SetResourceReference(const Resource* value) noexcept;
    void SetTechnologyReference(const Technology* value) noexcept;
    void SetObsoleteTech(const char* value);
    [[nodiscard]] const char* GetTypeName() const noexcept;
    [[nodiscard]] std::uint32_t GetTypeHash() const noexcept;
    [[nodiscard]] std::uint32_t GetResourceTypeHash() const noexcept;
    void SetResourceType(const char* value);
    [[nodiscard]] const Technology* GetTechnologyReference() const noexcept;

public:
    // XP2 declaration 0x226c610
    Resource_Consumption();
    Resource_Consumption(bool accumulate, std::int32_t base, std::int32_t improved, std::int32_t cap,
                         std::optional<std::int32_t> obsolete = {});
    Resource_Consumption(const Resource_Consumption&) = default;
    Resource_Consumption& operator=(const Resource_Consumption&) = default;
    Resource_Consumption(Resource_Consumption&&) = default;
    Resource_Consumption& operator=(Resource_Consumption&&) = default;
    // XP2 declaration 0x227fdd0
    // XP2 declaration 0x227fe00
    ~Resource_Consumption() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Simulation {

struct ResourceCity;
struct ResourceTerrain {
    std::int32_t type = -1;
    const ResourceCity* owning_city = nullptr;
};

struct ResourcePlot {
    std::int32_t visible_resource = -1;
    bool compatible_improvement = false;
    bool improvement_pillaged = false;
    bool district = false;
    bool district_pillaged = false;
    std::int32_t specific_bonus = 0;  // City's modifier for this resource.
    std::int32_t terrain_percent = 0;  // Resolved modifier if terrain is omitted.
    std::optional<ResourceTerrain> terrain{};
};

struct ResourceCity {
    std::span<const ResourcePlot> purchased_plots;
    std::int32_t extra = 0;
    std::int32_t diversity_bonus = 0;
    // CountLocalResourceTypes(type, true) in resource definition order.
    std::span<const std::int32_t> local_counts{};
    const GrowthPlots* area = nullptr;  // Live diversity lookup overrides local_counts.
    std::span<const std::int32_t> specific_modifiers{};  // Overrides plot.specific_bonus.
    std::span<const std::int32_t> terrain_modifiers{};
    const GameCore::City::Resources* live = nullptr; // Overrides supplied city modifiers and local counts.

    [[nodiscard]] std::int32_t GetExtraAccumulationModifier() const noexcept;
    [[nodiscard]] std::int32_t GetExtraAccumulationSpecificResourceModifier(std::int32_t type) const noexcept;
    [[nodiscard]] std::int32_t GetExtraAccumulationForStrategicDiversityModifier() const noexcept;
    [[nodiscard]] std::int32_t GetExtraAccumulationTerrainModifier(std::int32_t terrain) const noexcept;
};

struct BuildingResourceCost {
    std::int32_t resource;
    std::int32_t maintenance;
    bool present;
    bool pillaged = false;
};

}

namespace GameCore {
template<>
struct IndexListStorage<FixedPointT<8>, Definition::ResourceCollection> {
    using type = ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>;
};
}

namespace GameCore::Player {

class Resources {
public:
    explicit Resources(const Instance*, Simulation::ArchiveSync* sync = nullptr);
    Resources& operator=(Resources&&);
    // Consumption and (when supplied) luxury definitions use the same resource indices.
    // A missing Resource_Consumption row is nullopt. Borrowed definitions must outlive the player.
    Resources(Simulation::Economic economic, std::vector<std::optional<GameCore::Definition::Resource_Consumption>> consumption,
                    std::span<const GameCore::Definition::Resource> definitions = {}, Simulation::ArchiveSync* sync = nullptr);
    explicit Resources(std::span<const GameCore::Definition::Resource> definitions, Simulation::ArchiveSync* sync = nullptr);

    void Initialize(Instance&, Simulation::PlotYield::Player&);
    void Reset();
    void Uninitialize();
    [[nodiscard]] const Instance& GetPlayer() const;
    [[nodiscard]] Instance& EditPlayer();
    std::uint32_t archive_id = UINT32_MAX;

    [[nodiscard]] std::span<Simulation::ResourceStockView> Stock() noexcept;
    [[nodiscard]] std::span<const Simulation::ResourceStockView> Stock() const noexcept;
    [[nodiscard]] std::span<const Simulation::CityResource> GetCityResourceAllocation() const noexcept;
    [[nodiscard]] std::span<const Simulation::CityResource> Assignments() const noexcept;
    [[nodiscard]] std::int32_t CalculateExcessLuxuries() const;

    std::int32_t extra_per_owned_luxury = 0;
    std::int32_t extra_per_owned_bonus = 0;

    void ChangePreventHarvestResource(std::int32_t delta) noexcept;
    [[nodiscard]] bool IsPreventHarvestResource() const noexcept;
    // Definition queries for effects that iterate over the player's resource indices.
    [[nodiscard]] bool Accumulates(std::int32_t id) const;
    [[nodiscard]] bool HasPositiveStockpileCap(std::int32_t id) const;
    void SetFullAccessOneStrategic(bool) noexcept;
    [[nodiscard]] bool IsFullAccessOneStrategic() const noexcept;
    [[nodiscard]] std::int32_t GetReservedResourceAmount(std::int32_t type) const noexcept;
    [[nodiscard]] std::int32_t GetResourceAmount(std::int32_t type, Simulation::ResourceOwnership ownership,
        bool subtract_reserved = true) const noexcept;
    [[nodiscard]] std::int32_t GetAvailableResourceAmount(
        std::int32_t type, bool subtract_reserved = true) const noexcept;
    [[nodiscard]] bool HasResource(std::int32_t type, Simulation::ResourceOwnership ownership) const noexcept;
    [[nodiscard]] std::vector<std::int32_t> GetAvailableResourceAmounts() const;
    [[nodiscard]] std::vector<std::int32_t> GetExportedResourceAmounts() const;
    [[nodiscard]] std::vector<std::int32_t> GetReservedResourceAmounts() const;
    [[nodiscard]] std::vector<std::int32_t> GetAccumulatedResourcesPerTurn() const;
    [[nodiscard]] std::vector<std::int32_t> GetImportedResourcesPerTurn() const;
    [[nodiscard]] std::vector<std::int32_t> GetBonusResourcesPerTurn() const;
    [[nodiscard]] std::vector<std::int32_t> GetResourceStockpileCaps() const;
    [[nodiscard]] std::vector<std::int32_t> GetCityStateResourcesPerTurn(
        const Simulation::Initialization::Initializer&, const Simulation::Influence::EnvoyOrders&) const;
    void GetResourcesExtractedByCity(const GameCore::Map::Improvement::Builder&, std::span<const std::int32_t> purchased,
                                     std::vector<ResourceSource>&) const;
    void GetResourcesExtractedByCity(const GameCore::Map::Improvement::Builder&, std::span<const std::int32_t> purchased,
                                     std::vector<ResourceSourceSummary>&) const;
    [[nodiscard]] std::int32_t GetUnitResourceDemandPerTurn(std::int32_t, const Simulation::UnitActivation&) const;
    [[nodiscard]] std::vector<std::int32_t> GetUnitResourceDemandsPerTurn(const Simulation::UnitActivation&) const;
    [[nodiscard]] std::vector<std::int32_t> GetPowerResourceDemandsPerTurn() const;
    void CheckNotifications(const Simulation::UnitActivation&, const Simulation::ResourceEffects& = {}) const;
    void ChangeResourceAmount(std::int32_t id, Simulation::ResourceOwnership kind, std::int32_t delta,
                              const Simulation::ResourceEffects& effects = {});
    void ChangeFreeResources(std::int32_t id, std::int32_t delta, const Simulation::ResourceEffects& effects = {});
    void ChangeReservedResourceAmount(std::int32_t id, std::int32_t delta);
    [[nodiscard]] std::int32_t GetResourceStockpileCap(std::int32_t id) const;
    void ChangeResourceStockpileCapModifier(std::int32_t id, std::int32_t delta);
    [[nodiscard]] std::int32_t GetExtraAccumulationModifier(std::int32_t id) const;
    void ChangeExtraAccumulationModifier(std::int32_t id, std::int32_t delta);
    [[nodiscard]] std::int32_t GetResourceImportedExtracted(std::int32_t id) const;
    [[nodiscard]] std::int32_t GetResourceExportedExtracted(std::int32_t id) const;
    void ChangeExportResourceExtracted(std::int32_t id, std::int32_t delta);
    void ChangeImportResourceExtracted(std::int32_t id, std::int32_t delta);
    [[nodiscard]] std::int32_t GetFreeResourcesExtracted(std::int32_t id) const;
    void ChangeFreeResourcesExtracted(std::int32_t id, std::int32_t delta);
    // The getter returns raw Q8. Changes take whole resources.
    [[nodiscard]] std::int32_t GetResourceAccumulationPerTurn(std::int32_t id) const;
    void ChangeAccumulatedResourcesPerTurn(std::int32_t id, std::int32_t delta);

    [[nodiscard]] bool IsObsolete(std::int32_t id) const;
    void IncrementAccumulatedResources(std::span<const Simulation::ResourceCity> cities, const Simulation::ResourceEffects& effects = {});
    void DoTurnActivate(std::span<const Simulation::ResourceCity> cities, const Simulation::ResourceEffects& effects = {});
    // Ordered by city, then by Building_ResourceCost row.
    void PayResourceMaintenanceCosts(std::span<const Simulation::BuildingResourceCost> costs,
        const Simulation::ResourceEffects& effects = {}, const Simulation::PowerNetwork* power = nullptr);
    void DoTurnResourceMaintenance(std::span<const Simulation::BuildingResourceCost> costs,
        const Simulation::ResourceEffects& effects = {}, const Simulation::PowerNetwork* power = nullptr);
    void DoTurnDeactivate(const Simulation::ResourceEffects& effects = {});

    // Demand is stored in raw Q8. The change takes whole resource units.
    [[nodiscard]] std::int32_t GetPowerResourceDemandPerTurn(std::int32_t id) const;
    void ChangePowerResourceDemandPerTurn(std::int32_t id, std::int32_t delta);
    [[nodiscard]] bool PreferPowerFuel(Simulation::PowerFuel first, Simulation::PowerFuel second) const;
    struct ConvertResourceResults;
    [[nodiscard]] ConvertResourceResults ConvertAvailableResourceToPowerCity(
        const Simulation::PowerCity& target, const Simulation::PowerCity& generator, Simulation::PlotCoord plot,
        std::int32_t resource, std::int32_t surplus_q8, const Simulation::PowerNetwork& power,
        const Simulation::ResourceEffects& effects = {});
    void SupplementCityPowerWithResources(const Simulation::PowerNetwork& power, const Simulation::ResourceEffects& effects = {});

    [[nodiscard]] bool IsBannedResource(std::int32_t type) const noexcept;
    [[nodiscard]] bool IsNoCapResource(std::int32_t type) const noexcept;
    void ChangeBannedResource(std::int32_t type, std::int32_t delta) noexcept;
    void ChangeNoCapResource(std::int32_t type, std::int32_t delta) noexcept;
    [[nodiscard]] std::int32_t GetExtraAmenitiesPerOwnedLuxuryResource() const noexcept;
    [[nodiscard]] std::int32_t GetExtraAmenitiesPerOwnedBonusResource() const noexcept;
    void ChangeExtraAmenitiesPerOwnedLuxuryResource(std::int32_t delta);
    void ChangeExtraAmenitiesPerOwnedBonusResource(std::int32_t delta);
    [[nodiscard]] bool CanAccessResourceForAmenities(std::int32_t type) const noexcept;
    [[nodiscard]] std::int32_t GetNumOwnedLuxuries() const noexcept;
    [[nodiscard]] std::int32_t GetLuxuries(std::uint32_t city) const noexcept;

    // Supply owned cities in player iterator order. Previous assignments are discarded.
    void AllocateLuxuries(std::span<const Simulation::LuxuryCity> cities, const Simulation::Economic& economic,
        std::optional<std::int32_t> chronology = std::nullopt, const Simulation::ResourceEffects& effects = {});

private:
    friend struct Simulation::Initialization::ResourcesStream;
    template<class T>
    using List = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;
    using Rates = GameCore::IndexList<FixedPointT<8>, Definition::ResourceCollection, &Definitions::GetResourceDefinitions>;
    friend struct Instance;
    Simulation::Economic economic_;
    std::vector<std::optional<GameCore::Definition::Resource_Consumption>> consumption_;
    std::span<const GameCore::Definition::Resource> definitions_;
    std::vector<Simulation::ResourceStockView> stock_;
    std::shared_ptr<List<bool>> visibility_ = std::make_shared<List<bool>>();
    bool full_access_one_strategic_ = false;
    std::int32_t prevent_harvest_ = 0;
    List<List<int>> ownership_;
    Rates accumulated_, unit_demand_, power_demand_;
    List<Simulation::CityResource> assignments_;
    List<int> reserved_, bans_, no_cap_;
    eastl::vector<int> exported_, imported_, free_, extra_, cap_modifier_;
    FAutoArchiveClassContainer<Resources> m_syncArchive;
    ParentPtr<Instance> player_;
    void BindStock();
    void RefreshLuxuries(const Simulation::ResourceEffects& effects);
    [[nodiscard]] bool Valid(std::int32_t id) const noexcept;
    [[nodiscard]] bool HasDefinition(std::int32_t id) const noexcept;
    [[nodiscard]] std::int32_t Extraction(const Simulation::ResourceCity& city, const Simulation::ResourcePlot& plot) const;

public:
    // XP2 declaration 0x2b6c440
    ~Resources();
};

} // namespace GameCore::Player
