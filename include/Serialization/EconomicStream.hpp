#pragma once

#include "GameCore/Game/Economic/Manager.hpp"

namespace c6::trade_operations { struct Resources; }

namespace c6::monopolies {

struct Archive {
    const trade_operations::Resources& resources;
    std::ostream& WriteSummary(std::ostream&, const ResourceMonopolySummary&) const;
    std::istream& ReadSummary(std::istream&, ResourceMonopolySummary&) const;
    std::ostream& WriteIndustry(std::ostream&, const Business&) const;
    std::istream& ReadIndustry(std::istream&, Business&) const;
    std::ostream& WriteCorporation(std::ostream&, const PlayerCorporation&) const;
    std::istream& ReadCorporation(std::istream&, PlayerCorporation&) const;

    using Counts = std::vector<std::vector<Int>>;
    std::ostream& WriteCounts(std::ostream&, const Counts&) const;
    std::istream& ReadCounts(std::istream&, Counts&) const;
    std::ostream& WriteSummaries(std::ostream&, const std::vector<ResourceMonopolySummary>&) const;
    std::istream& ReadSummaries(std::istream&, std::vector<ResourceMonopolySummary>&) const;
    std::ostream& WriteIndustries(std::ostream&, const std::vector<Business>&) const;
    std::istream& ReadIndustries(std::istream&, std::vector<Business>&) const;
    std::ostream& WriteCorporations(std::ostream&, const std::vector<PlayerCorporation>&) const;
    std::istream& ReadCorporations(std::istream&, std::vector<PlayerCorporation>&) const;
    std::ostream& WriteManager(std::ostream&, const Manager&) const;
    std::istream& ReadManager(std::istream&, Manager&) const;
};

} // namespace c6::monopolies
