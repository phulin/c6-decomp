#pragma once

#include "xp2/types.hpp"

#include "c6/components/game_components.hpp"
#include "c6/geometry.hpp"

#include <optional>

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

public:
    // XP2 declaration 0x29ff870
    static const GameCore::Game::NameManager & Get();
    // XP2 declaration 0x29ff890
    static GameCore::Game::NameManager & Edit();
    // XP2 declaration 0x29ff8b0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x29ff930
    static GameCore::Game::NameManager * CreateComponent();
    // XP2 declaration 0x2a00c30
    // DWARF: bool GetUnitNamePart(const GameCore::Unit::Instance &, uint uiPart, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn);
    bool GetUnitNamePart(const GameCore::Unit::Instance &, unsigned int uiPart, GameCore::LocalizationString & out, ::xp2::Type<"GameCore::Random::RandomNumberDelegate"> rndFcn);
    // XP2 declaration 0x2a00d20
    unsigned int GetUnitNamePrefix(const GameCore::Unit::Instance & unit);
    // XP2 declaration 0x2a00da0
    unsigned int GetUnitNameSuffix(const GameCore::Unit::Instance & unit);
    // XP2 declaration 0x2a00eb0
    // DWARF: bool GenerateUnitName(const GameCore::Unit::Instance & unit, uint uiUnitNamePrefix, uint uiUnitNameSuffix, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn);
    bool GenerateUnitName(const GameCore::Unit::Instance & unit, unsigned int uiUnitNamePrefix, unsigned int uiUnitNameSuffix, GameCore::LocalizationString & out, ::xp2::Type<"GameCore::Random::RandomNumberDelegate"> rndFcn);
    // XP2 declaration 0x2a01040
    // DWARF: bool GenerateUnitName(const GameCore::Unit::Instance & unit, GameCore::LocalizationString & out, GameCore::Random::RandomNumberDelegate rndFcn);
    bool GenerateUnitName(const GameCore::Unit::Instance & unit, GameCore::LocalizationString & out, ::xp2::Type<"GameCore::Random::RandomNumberDelegate"> rndFcn);
    // XP2 declaration 0x2a02570
    // XP2 declaration 0x2a025b0
    void Destruct();
};

} // namespace c6::components
