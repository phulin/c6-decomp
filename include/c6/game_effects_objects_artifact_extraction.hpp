#pragma once

#include "c6/game_effects_interfaces_objects.hpp"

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
};

Object MakeObject(Objects& objects, PlotCoord location, Id turn);

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::ArtifactExtraction
namespace GameEffects::Objects {
class ArtifactExtraction : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface, public GameEffects::IPlotInterface, public GameEffects::IRandomInterface {
public:
    // XP2 declaration 0x23724a0
    virtual ~ArtifactExtraction();  // virtual slot 0
    // XP2 declaration 0x2372650
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23724e0
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x2372520
    virtual std::__1::string GetName() const;  // virtual slot 7
private:
    GameCore::PlotCoord m_PlotID;  // offset 0x110
    int m_Turn;  // offset 0x118
    enum RandNumber { size = 1, };
    int m_RandNumbers[1];  // offset 0x11c
};
}
#endif // XP2 scaffold
