#pragma once

// Run simulation-visible destructor work explicitly while borrowed services
// are still available. Ordinary C++ member destruction follows at slot erasure.
namespace c6::player_operations {
struct Archaeology;
void ReleaseArchaeology(Archaeology&);
}

namespace c6::initialization {
struct StartingUnit;
void ReleaseUnit(StartingUnit&);
}

namespace c6::found_city {
struct Record;
struct CityResources;
void UninitializeResources(CityResources&);
void ReleaseCity(Record&);
}
