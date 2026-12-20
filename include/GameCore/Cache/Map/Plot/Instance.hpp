#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "Simulation/PlotYield/Plot.hpp"
#include <array>
#include <cstdint>
#include <memory>
#include <utility>

namespace Simulation::Builder { struct Area; }

namespace GameCore::Cache::Map::Plot {

struct Instance : Simulation::PlotYield::Plot {
    GameCore::Map::IInstance::Plot plot{-1, Simulation::PlotCoord::Default()};
    // The host cache binds the owning map in place of Cache::Context::EditMap.
    GameCore::Cache::Map::Instance* parent = nullptr;
    const std::pair<const int, Simulation::Builder::Area>* area = nullptr;
    const GameCore::Map::Landmass::Instance* landmass = nullptr;
    const GameCore::Map::Region::Instance* region = nullptr;
    std::uint16_t resource_count = 0, layout = 0;
    std::int8_t units = 0, improvement_owner = -1, route = -1, route_era = -1;
    bool route_pillaged = false, bridged = false, starting = false, added = false;
    bool hills = false, adjacent_to_land = false;
    std::int8_t river_count = 0, river_crossings = 0, cliff_crossings = 0;
    std::array<std::int8_t, 3> flow{};
    std::uint8_t rivers = 0, cliffs = 0;
    GameCore::Map::Plot::Reflection::CacheVariants1 cache_variants{};
    std::uint16_t city_attribute_index = 0;
    std::unique_ptr<Simulation::PlotYield::PropertyMap> cached_properties;
    explicit Instance(GameCore::Map::IInstance::Plot identity);
    [[nodiscard]] static bool IsFinalKindOf(Simulation::PlotYield::Hash type);

public:
    bool IsValidFoundLocation() const;
    Instance();
    virtual ~Instance();
    bool IsKindOf(unsigned int uiType) const;
    void Initialize(const GameCore::Map::Plot::Instance * pkPlot, bool bInitailizeChildObjects);
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Constants1 * pkData);
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged);
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CacheVariants1 * pkData);
    void Update(const GameCore::Map::Plot::Instance * pkPlot, bool bUpdateChildObjects);
    void Update(const GameCore::Cache::Map::EventStream::PlotEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27f82e0
    void Update(const GameCore::Cache::Map::EventStream::PlotPropertiesEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27f8300
    void SetCachedProperties(unsigned int hKey, const ::Data::VariantContainer & kContainer);
    void ClearCachedProperties(unsigned int hKey);
    // XP2 declaration 0x27f8460
    void Update(const GameCore::Cache::Map::EventStream::PlotAppealEntryValue & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27f8470
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::TerrainVis1 * pkData);
    static void Fill(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27f8690
    void Fill(GameCore::Map::Plot::Reflection::TerrainVis1 * pkData) const;
    // XP2 declaration 0x27f8890
    void Fill(GameCore::Map::Plot::Reflection::Constants1 * pkData) const;
    // XP2 declaration 0x27f8990
    void Fill(GameCore::Map::Plot::Reflection::Variants1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x27f8a40
    void Fill(GameCore::Map::Plot::Reflection::CityAttributes1 * pkData, bool bOnlyChanged) const;
    // XP2 declaration 0x27f8a60
    void Fill(GameCore::Map::Plot::Reflection::CacheVariants1 * pkData) const;
    const GameCore::Cache::Map::Plot::CityAttributes & GetCityAttributes() const;
    GameCore::Cache::Map::Plot::CityAttributes & EditCityAttributes();
    void ClearCityAttributes();
    void InitializeCityAttributes();
    // XP2 declaration 0x27f8b90
    // DWARF: virtual const GameCore::Map::Plot::Instance::PropertyMap & GetDynamicProperties() const;
    const ::Data::TypedVariantKeyedContainer & GetDynamicProperties() const;
    // XP2 declaration 0x27f8bd0
    const GameCore::Map::IInstance & GetMap() const;
    // XP2 declaration 0x27f8be0
    GameCore::Map::IInstance & EditMap();
    // DWARF: const GameCore::Map::Plot::Instance::PropertyMap & GetCachedProperties() const;
    const ::Data::TypedVariantKeyedContainer & GetCachedProperties() const;
    // DWARF: const GameCore::Map::Plot::Instance::PropertyMap & GetCachedProperties(uint hKey) const;
    const ::Data::TypedVariantKeyedContainer & GetCachedProperties(unsigned int hKey) const;
    int GetWorkerCount() const;
    bool IsForcedWorkedState() const;
    int GetMovementCost() const;
    int GetDefenseModifier() const;
    int GetAppeal() const;
    bool IsChokepoint() const;
};

} // namespace GameCore::Cache::Map::Plot
