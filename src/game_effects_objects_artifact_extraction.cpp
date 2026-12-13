#include "c6/game_effects_objects_artifact_extraction.hpp"

#include <bit>

namespace c6::modifiers::events {

// Linux XP2 RVA 0x23723d0
ArtifactExtractionObject::ArtifactExtractionObject(Objects& objects, PlotCoord location, Id turn)
    : ModifierObject(0), objects(objects), location(location), turn(turn),
      roll(objects.world.grants.game.GetRandNum(100)) {}

// Linux XP2 RVA 0x23724c0
ObjectTypeId ArtifactExtractionObject::GetTypeId() const {
    return std::bit_cast<ObjectTypeId>(std::array{0x4be91ded3cdd3a5cULL, 0xbb221a995c3eb5bfULL});
}

// Linux XP2 RVA 0x2372560
ObjectInterface* ArtifactExtractionObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == IPlotInterface::GetInterfaceTypeId()) return static_cast<PlotInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (type == IRandomInterface::GetInterfaceTypeId()) return static_cast<RandomInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23728e0
bool ArtifactExtractionObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23727b0
bool ArtifactExtractionObject::Less(const ModifierObject& other) const {
    if (other.GetTypeId() != GetTypeId()) return other.GetTypeId() < GetTypeId();
    const auto& rhs = static_cast<const ArtifactExtractionObject&>(other);
    if (turn != rhs.turn) return turn < rhs.turn;
    // XP2 compares the addresses from the implicit coordinate pointer conversion.
    return std::less<const Id*>{}(&location.x, &rhs.location.x);
}

// Linux XP2 RVA 0x2372860
bool ArtifactExtractionObject::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const ArtifactExtractionObject*>(&other);
    return rhs && turn == rhs->turn && location == rhs->location;
}

// Linux XP2 RVA 0x23728f0
Game* ArtifactExtractionObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x2372910
const Game* ArtifactExtractionObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x2372930
const Map::Plot* ArtifactExtractionObject::GetPlot() const {
    return objects.plots.map.GetPlot(location);
}

// Linux XP2 RVA 0x2372960
Id ArtifactExtractionObject::GetPlotIndex() const {
    const auto* plot = GetPlot();
    return plot ? plot->GetIndex(objects.plots.map) : -1;
}

// Linux XP2 RVA 0x2372990
PlotCoord ArtifactExtractionObject::GetPlotLocation() const { return location; }

// Linux XP2 RVA 0x23729d0
bool ArtifactExtractionObject::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x23729f0
Id ArtifactExtractionObject::GetRandomValue(Id index) const {
    return index == 0 ? roll : 100;
}

// Linux XP2 RVA 0x2372b60
Object MakeObject(Objects& objects, PlotCoord location, Id turn) {
    return objects.pool.Share(std::make_shared<ArtifactExtractionObject>(objects, location, turn));
}

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::ArtifactExtraction
// XP2 pending 0x23724a0
GameEffects::Objects::ArtifactExtraction::~ArtifactExtraction() {
    throw "TODO: reconstruct 0x23724a0";
}
// XP2 pending 0x2372650
std::__1::string GameEffects::Objects::ArtifactExtraction::ToString() const {
    throw "TODO: reconstruct 0x2372650";
}
// XP2 pending 0x23724e0
std::__1::string GameEffects::Objects::ArtifactExtraction::GetTypeName() const {
    throw "TODO: reconstruct 0x23724e0";
}
// XP2 pending 0x2372520
std::__1::string GameEffects::Objects::ArtifactExtraction::GetName() const {
    throw "TODO: reconstruct 0x2372520";
}
#endif // XP2 scaffold
