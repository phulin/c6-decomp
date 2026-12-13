#pragma once

#include "c6/game_effects_interfaces_objects.hpp"
#include "c6/combat_results.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Objects::CombatResults
namespace GameEffects::Objects {
class CombatResults : public GameEffects::Objects::ModifierObject, public GameEffects::ICombatResultsInterface, public GameEffects::IPlotInterface, public GameEffects::IRandomInterface {
public:
    // XP2 declaration 0x2372c40
    virtual ~CombatResults();  // virtual slot 0
    // XP2 declaration 0x2372df0
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x2372c80
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x2372cc0
    virtual std::__1::string GetName() const;  // virtual slot 7
private:
    const GameCore::Combat::Results * m_CombatResults;  // offset 0x110
    enum RandNumber { size = 3, };
    int m_RandNumbers[3];  // offset 0x118
};
}
#endif // XP2 scaffold
