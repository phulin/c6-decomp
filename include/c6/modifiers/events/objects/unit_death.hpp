#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/events/interfaces_objects.hpp"
#include "c6/ranged_operations/combat_results.hpp"

namespace c6::modifiers::events {

struct UnitDeathInterface : ObjectInterface {
    virtual Id GetVictimUnitType() const = 0;
    virtual Id GetVictimPlayerType() const = 0;
    virtual Id GetKillerUnitType() const = 0;
    virtual Id GetKillerDistrictType() const = 0;
    virtual Id GetKillerPlayerType() const = 0;
    virtual Id GetTurnOfDeath() const = 0;
};

struct UnitDeathObject final : ModifierObject, PlotInterface, GameInterface, UnitDeathInterface, RandomInterface {
    UnitDeathObject(Objects& objects, const ranged_operations::Results* results, Id unique_id);
    ObjectTypeId GetTypeId() const override;
    ObjectInterface* QueryInterface(const ObjectTypeId& type, bool report);
    bool IsTemporary() const;
    bool Less(const ModifierObject& other) const override;
    bool Equal(const ModifierObject& other) const override;
    Game* EditGame() override;
    const Game* GetGame() const override;
    const Map::Plot* GetPlot() const override;
    Id GetPlotIndex() const override;
    PlotCoord GetPlotLocation() const override;
    bool IsFixedLocation() const;
    Id GetVictimUnitType() const override;
    Id GetVictimPlayerType() const override;
    Id GetKillerUnitType() const override;
    Id GetKillerDistrictType() const override;
    Id GetKillerPlayerType() const override;
    Id GetTurnOfDeath() const override;
    Id GetRandomValue(Id index) const override;
private:
    Objects& objects;
    Id unique_id;
    Id victim_unit = -1, victim_player = -1, killer_player = -1, killer_unit = -1, killer_district = -1;
    PlotCoord location = PlotCoord::Default();
    Id turn = -1;
    std::array<Id, 3> rolls{100, 100, 100};

public:
    // XP2 declaration 0x2373470
    void Destruct();
    // XP2 declaration 0x23734b0
    // DWARF: virtual std::__1::string GetTypeName() const;
    ::xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23734f0
    // DWARF: virtual std::__1::string GetName() const;
    ::xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x2373650
    // DWARF: virtual std::__1::string ToString() const;
    ::xp2::Type<"std::__1::string"> ToString() const;
};

Object MakeObject(Objects& objects, const ranged_operations::Results* results, Id unique_id);

} // namespace c6::modifiers::events
