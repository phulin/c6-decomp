#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/events/interfaces_objects.hpp"

namespace c6::modifiers::events {

struct ArtifactExtractionObject final : ModifierObject, PlotInterface, GameInterface, RandomInterface {
    ArtifactExtractionObject(Objects& objects, PlotCoord location, Id turn);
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
    Id GetRandomValue(Id index) const override;
private:
    Objects& objects;
    PlotCoord location;
    Id turn, roll;

public:
    // XP2 declaration 0x23724a0
    void Destruct();
    // XP2 declaration 0x23724e0
    // DWARF: virtual std::__1::string GetTypeName() const;
    ::xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x2372520
    // DWARF: virtual std::__1::string GetName() const;
    ::xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x2372650
    // DWARF: virtual std::__1::string ToString() const;
    ::xp2::Type<"std::__1::string"> ToString() const;
};

Object MakeObject(Objects& objects, PlotCoord location, Id turn);

} // namespace c6::modifiers::events
