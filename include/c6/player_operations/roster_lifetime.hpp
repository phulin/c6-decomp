#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>

// Run simulation-visible destructor work explicitly while borrowed services
// are still available. Ordinary C++ member destruction follows at slot erasure.
namespace c6::player_operations {
struct Archaeology;
void ReleaseArchaeology(Archaeology&);
}

namespace c6::movement { struct Unit; }
namespace c6::modifiers { class ObjectPool; struct ModifierObject; }

namespace c6::initialization {
struct StartingUnit;
struct StartingGrants;

struct UnitValidation {
    const modifiers::ObjectPool& objects;
    std::int32_t log_priority;
    std::function<void()> warning{};
    std::function<void(const std::shared_ptr<modifiers::ModifierObject>&)> log_references{};
    [[nodiscard]] std::uint32_t CheckNoUnitReferences(const StartingUnit*) const;

};

void ConstructUnitBase(StartingUnit&, movement::Unit&);
void ConstructUnitCommon(StartingUnit&, movement::Unit&);
void ConstructUnit(StartingUnit&, movement::Unit&, StartingGrants* = nullptr);
// Local adapters for the separate movement link and serialized key.
void AssignFormation(StartingUnit&, movement::Unit&, std::optional<std::uint32_t>);
void RestoreFormationLink(StartingUnit&, StartingGrants&, std::uint32_t);

void OnFormationIDChanged(StartingUnit&, StartingGrants&, std::uint32_t);
void ReleaseUnit(StartingUnit&, const UnitValidation* = nullptr);
}

namespace c6::found_city {
struct Record;
struct CityResources;
void UninitializeResources(CityResources&);
void ReleaseCity(Record&);
}
