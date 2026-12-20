#pragma once

#include "Simulation/PlotYield/Change.hpp"
#include <optional>
#include <string>
#include <vector>

namespace Simulation::PlotYield {

struct Condition {
    Hash resource;
    bool unlocks_from_effect;
};

struct AppealChange {
    Change change;
    Index minimum, maximum;
    Hash building;
    bool unimproved;
};

using CitizenChanges = std::vector<std::optional<NamedChange>>;

struct District {
    Hash hash;
    bool internal_only = false;
    CitizenChanges citizens{};
    std::vector<AppealChange> adjacent{};
    std::vector<Index> replaced_by{}; // -1 for a null row or reference.
    std::vector<Index> adjacency{}; // Indices in Definitions::adjacency, -1 for null.
    Index appeal = 0;
    [[nodiscard]] Index GetAppeal() const;
};

struct Building {
    Hash hash;
    CitizenChanges citizens{};
};

struct Bonus {
    Change change;
    Index tech = -1, civic = -1;
};

struct Adjacency {
    std::string id;
    Change change;
    Index tiles_required = 1;
    Index civic = -1, obsolete_civic = -1, tech = -1, obsolete_tech = -1;
    bool self = false, river = false, sea_resource = false, resource = false;
    std::string resource_class{};
    bool wonder = false, other_district = false, natural_wonder = false;
    Index feature = -1, improvement = -1, terrain = -1, district = -1;
};

struct AdjacencyReference {
    Index row;
    Hash id_hash; // MakeHash of the referencing row's yield change ID.
};

struct Exclusion {
    std::string id;
    Index trait;
};

struct Improvement {
    Hash hash;
    std::vector<Change> changes{};
    std::vector<AdjacencyReference> adjacency{};
    std::vector<std::optional<Bonus>> bonuses{};
    Hash appeal_yield = 0;
    Index appeal_percent = 0;
    bool goody = false, goody_notify = false;
    [[nodiscard]] bool IsGoody() const;
    Index appeal = 0;
    [[nodiscard]] Index GetAppeal() const;
};

struct DroughtRule {
    Hash type;
    bool prevents;
};

} // namespace Simulation::PlotYield
