#pragma once

#if 0 // XP2 scaffold
// GameCore::DroughtID
namespace GameCore {
class DroughtID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x273bb30
    GameCore::DroughtID & operator=(const GameCore::DroughtID &);
    // XP2 declaration 0x273bc30
    DroughtID(const GameCore::DroughtID &);
    // XP2 declaration 0x273c5e0
    DroughtID(GameCore::DroughtID &&);
    // XP2 declaration 0x273c710
    GameCore::DroughtID & operator=(GameCore::DroughtID &&);
    // XP2 declaration 0x2973ff0
    DroughtID();
    // XP2 declaration 0x27306a0
    DroughtID(uint objectID);
    // No separate body
    void Set(const GameCore::Player::ComponentID &);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::NationalParkID
namespace GameCore {
class NationalParkID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2764800
    GameCore::NationalParkID & operator=(GameCore::NationalParkID &&);
    // XP2 declaration 0x2764b20
    GameCore::NationalParkID & operator=(const GameCore::NationalParkID &);
    // XP2 declaration 0x2764c90
    NationalParkID(const GameCore::NationalParkID &);
    // XP2 declaration 0x2765120
    NationalParkID(GameCore::NationalParkID &&);
    // XP2 declaration 0x2765280
    NationalParkID();
    // XP2 declaration 0x2a08fa0
    NationalParkID(GameCore::PlayerTypes playerID, uint objectID);
    // No separate body
    void Set(const GameCore::Player::ComponentID &);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::OneOffID
namespace GameCore {
class OneOffID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x29740d0
    OneOffID(const GameCore::OneOffID &);
    // XP2 declaration 0x29756e0
    OneOffID(GameCore::OneOffID &&);
    // XP2 declaration 0x2975810
    GameCore::OneOffID & operator=(GameCore::OneOffID &&);
    // No separate body
    OneOffID();
    // XP2 declaration 0x2973d80
    OneOffID(uint objectID);
    // No separate body
    void Set(const GameCore::Player::ComponentID &);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::StormID
namespace GameCore {
class StormID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x273b510
    GameCore::StormID & operator=(const GameCore::StormID &);
    // XP2 declaration 0x273b610
    StormID(const GameCore::StormID &);
    // XP2 declaration 0x273c1f0
    StormID(GameCore::StormID &&);
    // XP2 declaration 0x273c320
    GameCore::StormID & operator=(GameCore::StormID &&);
    // XP2 declaration 0x2973f20
    StormID();
    // XP2 declaration 0x2730490
    StormID(uint objectID);
    // No separate body
    void Set(const GameCore::Player::ComponentID &);
};
}
#endif // XP2 scaffold
