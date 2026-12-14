#pragma once

#include <cstdint>
#include <iosfwd>

namespace GameCore::Map::Route { struct Builder; }

namespace Simulation {
namespace UnitOperations { struct Improvements; }
namespace TradeOperations { struct Resources; }
void WriteImprovement(std::ostream&, const UnitOperations::Improvements&, std::int32_t);
std::int32_t ReadImprovement(std::istream&, const UnitOperations::Improvements&);
void WriteRoute(std::ostream&, const GameCore::Map::Route::Builder&, std::int32_t);
std::int32_t ReadRoute(std::istream&, const GameCore::Map::Route::Builder&);
void WriteResource(std::ostream&, const TradeOperations::Resources&, std::int32_t);
std::int32_t ReadResource(std::istream&, const TradeOperations::Resources&);
} // namespace Simulation
