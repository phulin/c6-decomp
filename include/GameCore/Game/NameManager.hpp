#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/Components.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

#include <optional>

namespace GameCore::Unit { struct Experience; }
namespace GameCore::City { struct Placement; }
namespace Simulation::Rules { class Catalog; }

namespace Simulation::Components {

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

NameCatalog LoadNameCatalog(const Rules::Catalog&);

}

namespace GameCore::Game {

struct NameManager final : Simulation::Components::Component {
    using Names = std::vector<std::string>;
    using Key = Simulation::Components::NameCatalog::Key;

    NameManager(GameCore::City::Placement&, const Simulation::Components::NameCatalog&);
    std::uint64_t archive_id;
    GameCore::City::Placement& world;
    const Simulation::Components::NameCatalog& catalog;
    bool skip_continent_searches = false;
    Names used;
    std::vector<std::pair<Simulation::Components::Hash, std::string>> unit_parts;

    void Initialize() override;
    void Uninitialize() override;
    void Reset();
    // Both this manager and its catalog must outlive the founding callbacks.
    void BindFounding();
    void GenerateCityName(Simulation::Components::Id owner, bool capital, Simulation::PlotCoord location, std::string& name);
    bool GenerateCityName(const Key& civilization, const Key& leader, const Key& continent,
                          bool capital, Simulation::Components::Id depth, std::string& name);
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
    bool PickWeightedRandomName(Names&, Simulation::Components::Id depth, std::string& name);
    bool PickWeightedRandomName(const Names&, std::string& name);

    using Unit = GameCore::Unit::Instance;
    bool GetUnitNamePart(const Unit&, Simulation::Components::Hash part, std::string& out, Simulation::Weighted::Roll roll);
    Simulation::Components::Hash GetUnitNamePrefix(const Unit&);
    Simulation::Components::Hash GetUnitNameSuffix(const Unit&);
    bool GenerateUnitName(const Unit&, Simulation::Components::Hash prefix, Simulation::Components::Hash suffix, std::string& out, Simulation::Weighted::Roll roll);
    bool GenerateUnitName(const Unit&, std::string& out, Simulation::Weighted::Roll roll);
    // Shared by the AI naming sites after their respective eligibility checks.
    bool NameUnnamedVeteran(GameCore::Unit::Experience&);

    static const NameManager* Get(const Simulation::Components::Game&);
    static NameManager* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, Simulation::Components::Factory);
    static std::unique_ptr<NameManager> CreateComponent(GameCore::City::Placement&, const Simulation::Components::NameCatalog&);
    ~NameManager() override;
};

} // namespace GameCore::Game
