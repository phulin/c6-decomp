#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/Components.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

#include <optional>

namespace c6 { struct UnitExperience; }
namespace c6::found_city { struct World; }
namespace c6::rules { class Catalog; }

namespace c6::components {

struct NameCatalog {
    using Key = std::optional<std::string>;
    struct City {
        Key civilization, leader, continent;
        std::string name;
    };
    struct Capital {
        std::string civilization, leader, name;
    };
    struct Civilization {
        std::string type;
        Id random_depth;
    };
    std::vector<City> cities; // SortIndex order, including ties in query order.
    std::vector<Capital> capitals;
    std::vector<Civilization> civilizations; // Definition order.
    std::vector<std::string> continents; // Indexed by plot continent.
    std::vector<std::pair<Key, Key>> unit_names; // ID order.
};

NameCatalog LoadNameCatalog(const rules::Catalog&);

struct NameManager final : Component {
    using Names = std::vector<std::string>;
    using Key = NameCatalog::Key;

    NameManager(found_city::World&, const NameCatalog&);
    std::uint64_t archive_id;
    found_city::World& world;
    const NameCatalog& catalog;
    bool skip_continent_searches = false;
    Names used;
    std::vector<std::pair<Hash, std::string>> unit_parts;

    void Initialize() override;
    void Uninitialize() override;
    void Reset();
    // Both this manager and its catalog must outlive the founding callbacks.
    void BindFounding();
    void GenerateCityName(Id owner, bool capital, PlotCoord location, std::string& name);
    bool GenerateCityName(const Key& civilization, const Key& leader, const Key& continent,
                          bool capital, Id depth, std::string& name);
    bool FindCapitalCityName(bool capital, const Key& civilization, const Key& leader,
                             std::string& name) const;
    void GetPossibleCityNames(const Key& civilization, const Key& leader, const Key& continent,
                              Names& names) const;
    bool GetFirstUnusedCivilizationCityName(const Key& continent, std::string& name) const;
    bool CanUseUnusedCivilizationCityNames() const;
    void MarkCityNamedAsUsed(const std::string& name);
    void MarkCityNamedAsUnused(const std::string& name);
    bool CityNameWasUsed(const std::string& name) const;
    void RemoveDuplicates(Names&) const;
    void RemoveCityNamesInUse(Names&) const;
    bool PickWeightedRandomName(Names&, Id depth, std::string& name);
    bool PickWeightedRandomName(const Names&, std::string& name);

    using Unit = GameCore::Unit::Instance;
    bool GetUnitNamePart(const Unit&, Hash part, std::string& out, weighted::Roll roll);
    Hash GetUnitNamePrefix(const Unit&);
    Hash GetUnitNameSuffix(const Unit&);
    bool GenerateUnitName(const Unit&, Hash prefix, Hash suffix, std::string& out, weighted::Roll roll);
    bool GenerateUnitName(const Unit&, std::string& out, weighted::Roll roll);
    // Shared by the AI naming sites after their respective eligibility checks.
    bool NameUnnamedVeteran(UnitExperience&);

    static const NameManager* Get(const Game&);
    static NameManager* Edit(Game&);
    static void RegisterComponent(Game&, const char*, Factory);
    static std::unique_ptr<NameManager> CreateComponent(found_city::World&, const NameCatalog&);
    ~NameManager() override;
};

} // namespace c6::components
