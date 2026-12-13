#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::PopulationHandler
namespace GameCore::WorldBuilder::City {
class PopulationHandler : public GameCore::WorldBuilder::City::CityValueHandler {
public:
    // XP2 declaration 0x2d5ccf0
    virtual ~PopulationHandler();  // virtual slot 0
private:
    // XP2 declaration 0x2d5cc20
    virtual bool SetOriginal(const GameCore::Player::ComponentID & kID, GameCore::WorldBuilder::ValueEntry & kEntry);  // virtual slot 2
    // XP2 declaration 0x2d5cc80
    virtual bool SetTarget(const GameCore::Player::ComponentID & kID, const GameCore::WorldBuilder::ValueEntry & kEntry);  // virtual slot 3
    // XP2 declaration 0x2d5cc10
    virtual bool Validate(const GameCore::Player::ComponentID & kID, uint uiType);  // virtual slot 1
public:
    // XP2 declaration 0x2d5a620
    PopulationHandler(GameCore::WorldBuilder::ChangedObjects * pkChangedObjects);
};
}
#endif // XP2 scaffold
