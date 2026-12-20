#pragma once

#include "GameCore/PlotCoord.hpp"
#include "Simulation/Diplomacy/Types.hpp"

#include <map>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace Simulation::Diplomacy {

// Statement variants retain insertion order. Action parameters use an unsigned
// key tree and can own the complete statement of a StatementResult.
// Deal maps contain scalar fields followed by the serialized deal bytes.
using DealFields = std::vector<std::pair<Id, std::variant<bool, Int, Id, std::string>>>;
struct Fields;
using ActionFields = std::map<Id, std::variant<bool, Int, Id, Fields>>;
using Variant = std::variant<bool, Int, Id, PlotCoord, DealFields, ActionFields>;
struct Fields : std::vector<std::pair<Id, Variant>> {
    using vector::vector;
};

} // namespace Simulation::Diplomacy
