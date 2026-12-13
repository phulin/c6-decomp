#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::District::PillagedHandler
namespace GameCore::WorldBuilder::District {
class PillagedHandler : public GameCore::WorldBuilder::District::DistrictValueHandler {
public:
    // XP2 declaration 0x2d5dfa0
    virtual ~PillagedHandler();  // virtual slot 0
private:
    // XP2 declaration 0x2d5dec0
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);  // virtual slot 2
    // XP2 declaration 0x2d5df30
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry);  // virtual slot 3
    // XP2 declaration 0x2d5deb0
    virtual bool Validate(const GameCore::Player::ComponentID & kID, uint uiType);  // virtual slot 1
public:
    // XP2 declaration 0x2d5a640
    PillagedHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
};
}
#endif // XP2 scaffold
