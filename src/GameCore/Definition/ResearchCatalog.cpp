#include "GameCore/Definition/CivicCollectionBuilder.hpp"
#include "GameCore/Definition/CivicPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/CivicRandomCostCollectionBuilder.hpp"
#include "GameCore/Definition/Civic_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/TechnologyCollectionBuilder.hpp"
#include "GameCore/Definition/TechnologyPrereqCollectionBuilder.hpp"
#include "GameCore/Definition/TechnologyRandomCostCollectionBuilder.hpp"
#include "GameCore/Definition/Technology_XP2CollectionBuilder.hpp"
#include "GameCore/Definition/CivicPrereq.hpp"
#include "GameCore/Definition/CivicRandomCost.hpp"
#include "GameCore/Definition/Civic_XP2.hpp"
#include "GameCore/Definition/TechnologyPrereq.hpp"
#include "GameCore/Definition/TechnologyRandomCost.hpp"
#include "GameCore/Definition/Technology_XP2.hpp"
#include "GameCore/Definition/ResearchCatalog.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <charconv>
#include <map>
#include <memory>
#include <type_traits>
#include <set>
#include <stdexcept>

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef1a0
void Civic::SetCivicType(const char* name) {
    type_name = name ? name : "";
    hash = name ? GameCore::Utilities::MakeHash(type_name.c_str()) : 0;
}

// Linux XP2 RVA 0x2219620
void Technology::SetTechnologyType(const char* name) {
    type_name = name ? name : "";
    hash = name ? GameCore::Utilities::MakeHash(type_name.c_str()) : 0;
}

} // namespace GameCore::Definition

namespace Simulation::Research {

namespace {

// Local adapter for the export's unique, non-null type keys. Keep the row
// order for all one-to-many relationships, including random cost candidates.
using Index = std::map<std::string, std::int32_t>;

std::int32_t resolve(const Index& index, const std::string& type) {
    const auto found = index.find(type);
    if (found == index.end()) throw std::runtime_error("unknown research reference " + type);
    return found->second;
}

template<class Builder, class Fn>
void read_rows(const Rules::Catalog& db, Fn consume) {
    Rules::Query query(db, Builder::GetBuilderSql());
    while (query.Next()) {
        using Row = std::remove_pointer_t<decltype(Builder::BuildDefinition(&query))>;
        std::unique_ptr<Row> row(Builder::BuildDefinition(&query));
        consume(std::move(row));
    }
}

template<class Base, class Extension, class Prerequisite, class Cost, class Definition, class Era>
void load(const Rules::Catalog& db, const Index& eras, std::vector<Definition>& rows,
          auto& links, std::vector<Era>& groups, std::vector<std::int32_t> Era::* members,
          auto type, auto prerequisite, auto required, auto cost_type) {
    Index by_name;
    std::set<std::uint32_t> hashes;
    read_rows<Base>(db, [&](auto row) {
        auto& definition = *row;
        const auto id = static_cast<std::int32_t>(rows.size());
        if (definition.type_name.empty() || !by_name.emplace(definition.type_name, id).second ||
            !hashes.insert(definition.hash).second)
            throw std::runtime_error("invalid or ambiguous research type " + definition.type_name);
        // This adapter leaves Boosts to the host. Derive references from its live rows.
        definition.boost_refs.reset();
        definition.SetCollectionIndex(static_cast<std::uint32_t>(id));
        definition.SetEraReference(resolve(eras, definition.era_type));
        (groups[definition.GetEraReference()].*members).push_back(id);
        rows.push_back(std::move(definition));
    });
    if (rows.empty()) throw std::runtime_error("empty research definition table");

    std::set<std::uint32_t> extended;
    read_rows<Extension>(db, [&](const auto& row) {
        const auto& entry = *row;
        auto& definition = rows[resolve(by_name, entry.*type)];
        if (!extended.insert(entry.GetTypeHash()).second)
            throw std::runtime_error("duplicate research extension " + (entry.*type));
        definition.hidden_until_prereq_complete = entry.IsHiddenUntilPrereqComplete();
        definition.random_prereqs = entry.IsRandomPrereqs();
    });
    read_rows<Prerequisite>(db, [&](auto link) {
        auto& owner = rows[resolve(by_name, (*link).*prerequisite)];
        const auto& target = rows[resolve(by_name, (*link).*required)];
        link->SetCollectionIndex(static_cast<std::uint32_t>(links.size()));
        if constexpr (std::is_same_v<Definition, GameCore::Definition::Technology>) {
            link->SetTechnologyReference(&owner);
            link->SetPrereqTechReference(&target);
        } else {
            link->SetCivicReference(&owner);
            link->SetPrereqCivicReference(&target);
        }
        owner.prerequisites.push_back(link.get());
        links.push_back(std::move(link));
    });
    read_rows<Cost>(db, [&](const auto& row) {
        const auto& entry = *row;
        rows[resolve(by_name, entry.*cost_type)].random_costs.push_back(entry.GetCost());
    });
}

Index parameters(const Rules::Catalog& db) {
    Rules::Query rows(db, "SELECT Name, Value FROM GlobalParameters WHERE Name IN ("
                          "'TECH_COST_PERCENT_CHANGE_BEFORE_GAME_ERA','TECH_COST_PERCENT_CHANGE_AFTER_GAME_ERA',"
                          "'CIVIC_COST_PERCENT_CHANGE_BEFORE_GAME_ERA','CIVIC_COST_PERCENT_CHANGE_AFTER_GAME_ERA')");
    Index result;
    while (rows.Next()) {
        const auto key = rows.Text(0);
        const auto value = rows.Text(1);
        std::int32_t number;
        const auto end = value.data() + value.size();
        const auto parsed = std::from_chars(value.data(), end, number);
        if (parsed.ec != std::errc{} || parsed.ptr != end || !result.emplace(key, number).second)
            throw std::runtime_error("invalid research parameter " + key);
    }
    if (result.size() != 4) throw std::runtime_error("missing research cost parameter");
    return result;
}

} // namespace

void LoadResearchCatalog(const std::filesystem::path& file, GameCore::Game::Techs& techs, GameCore::Game::Culture& culture) {
    if (!techs.nodes.empty() || !techs.iteration.empty() || !culture.nodes.empty() || !culture.iteration.empty())
        throw std::logic_error("load research definitions before building graphs");

    Rules::Catalog db(file);
    Index eras;
    std::vector<Era> tech_eras;
    std::vector<Simulation::Civics::Era> civic_eras;
    Rules::Query era(db, "SELECT EraType, ChronologyIndex FROM Eras ORDER BY rowid");
    while (era.Next()) {
        const auto type = era.Text(0);
        if (type.empty() || !eras.emplace(type, eras.size()).second)
            throw std::runtime_error("invalid research era " + type);
        tech_eras.push_back({era.Integer(1)});
        civic_eras.push_back({era.Integer(1)});
    }

    using namespace GameCore::Definition;
    std::vector<GameCore::Definition::Technology> technologies;
    decltype(techs.prerequisite_rows) tech_links;
    load<TechnologyCollectionBuilder, Technology_XP2CollectionBuilder,
         TechnologyPrereqCollectionBuilder, TechnologyRandomCostCollectionBuilder>(
        db, eras, technologies, tech_links, tech_eras, &Simulation::Research::Era::technologies, &Technology_XP2::m_TechnologyType,
        &TechnologyPrereq::m_Technology, &TechnologyPrereq::m_PrereqTech, &TechnologyRandomCost::m_TechnologyType);

    std::vector<GameCore::Definition::Civic> civic_rows;
    decltype(culture.prerequisite_rows) civic_links;
    load<CivicCollectionBuilder, Civic_XP2CollectionBuilder, CivicPrereqCollectionBuilder, CivicRandomCostCollectionBuilder>(
        db, eras, civic_rows, civic_links, civic_eras, &Simulation::Civics::Era::civics, &Civic_XP2::m_CivicType,
        &CivicPrereq::m_Civic, &CivicPrereq::m_PrereqCivic, &CivicRandomCost::m_CivicType);

    const auto costs = parameters(db);
    const auto tech_before = costs.at("TECH_COST_PERCENT_CHANGE_BEFORE_GAME_ERA");
    const auto tech_after = costs.at("TECH_COST_PERCENT_CHANGE_AFTER_GAME_ERA");
    const auto civic_before = costs.at("CIVIC_COST_PERCENT_CHANGE_BEFORE_GAME_ERA");
    const auto civic_after = costs.at("CIVIC_COST_PERCENT_CHANGE_AFTER_GAME_ERA");

    techs.before_era_percent_change = tech_before;
    techs.after_era_percent_change = tech_after;
    culture.before_era_percent_change = civic_before;
    culture.after_era_percent_change = civic_after;
    techs.definitions = std::move(technologies);
    techs.prerequisite_rows = std::move(tech_links);
    techs.eras = std::move(tech_eras);
    culture.definitions = std::move(civic_rows);
    culture.prerequisite_rows = std::move(civic_links);
    culture.eras = std::move(civic_eras);
}

} // namespace Simulation::Research
