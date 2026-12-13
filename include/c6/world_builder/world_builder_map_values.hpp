#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::PlotFeatureHandler
namespace GameCore::WorldBuilder::Map {
class PlotFeatureHandler : public GameCore::WorldBuilder::Map::PlotValueHandler {
public:
    // XP2 declaration 0x2d672f0
    virtual ~PlotFeatureHandler();  // virtual slot 0
private:
    // XP2 declaration 0x2d67180
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);  // virtual slot 2
    // XP2 declaration 0x2d67250
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry);  // virtual slot 3
    // XP2 declaration 0x2d67170
    virtual bool Validate(const GameCore::Player::ComponentID & kID, uint uiType);  // virtual slot 1
public:
    // XP2 declaration 0x2d61520
    PlotFeatureHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
};
}
#endif // XP2 scaffold
