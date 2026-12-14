#pragma once

#include "c6/modifiers/events/interfaces_objects.hpp"
#include "c6/ranged_operations/combat_results.hpp"

namespace c6::requirements { struct CombatConditions; }

namespace c6::modifiers::events {

struct CombatResultsInterface : ObjectInterface {
    virtual const ranged_operations::Results* GetCombatResults() const = 0;
};

// The caller keeps the combat record alive for the lifetime of the temporary object.
struct CombatResultsObject final : ModifierObject, CombatResultsInterface, PlotInterface, RandomInterface {
    CombatResultsObject(Objects& objects, const ranged_operations::Results* results);
    ObjectTypeId GetTypeId() const override;
    ObjectInterface* QueryInterface(const ObjectTypeId& type, bool report);
    bool IsTemporary() const;
    bool Less(const ModifierObject& other) const override;
    bool Equal(const ModifierObject& other) const override;
    const ranged_operations::Results* GetCombatResults() const override;
    const Map::Plot* GetPlot() const override;
    Id GetPlotIndex() const override;
    PlotCoord GetPlotLocation() const override;
    bool IsFixedLocation() const;
    Id GetRandomValue(Id index) const override;
private:
    Objects& objects;
    const ranged_operations::Results* results;
    std::array<Id, 3> rolls;
};

Object MakeObject(Objects& objects, const ranged_operations::Results* results);
void BindCombatResults(Objects&, requirements::CombatConditions&);

} // namespace c6::modifiers::events
