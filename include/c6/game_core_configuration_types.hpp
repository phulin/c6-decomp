#pragma once

#if 0 // XP2 scaffold
// GameCore::Configuration::MapParameterID
namespace GameCore::Configuration {
class MapParameterID : public GameCore::Player::ComponentID {
public:
    // No separate body
    MapParameterID();
    // XP2 declaration 0x2d5dcb0
    MapParameterID(uint objectID);
    // No separate body
    MapParameterID(GameCore::PlayerTypes, uint);
    // No separate body
    void Set(const GameCore::Player::ComponentID &);
};
}
#endif // XP2 scaffold
