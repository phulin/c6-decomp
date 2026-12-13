#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::CityID
namespace GameCore::Player {
class CityID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x1ff21d0
    CityID(GameCore::Player::CityID &&);
    // XP2 declaration 0x1ff21e0
    CityID(const GameCore::Player::CityID &);
    // XP2 declaration 0x2002e10
    GameCore::Player::CityID & operator=(GameCore::Player::CityID &&);
    // XP2 declaration 0x20b3ce0
    GameCore::Player::CityID & operator=(const GameCore::Player::CityID &);
    // XP2 declaration 0x2002820
    CityID();
    // XP2 declaration 0x1fe6b20
    CityID(GameCore::PlayerTypes playerID, uint objectID);
    // No separate body
    void Set(const GameCore::Player::ComponentID &);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::GovernorID
namespace GameCore::Player {
class GovernorID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x242fdb0
    GovernorID();
    // XP2 declaration 0x243d320
    GovernorID(GameCore::PlayerTypes playerID, uint objectID);
    // No separate body
    void Set(const GameCore::Player::ComponentID &);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::NotificationID
namespace GameCore::Player {
class NotificationID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2722e30
    NotificationID(const GameCore::Player::NotificationID &);
    // XP2 declaration 0x2d2e8a0
    GameCore::Player::NotificationID & operator=(const GameCore::Player::NotificationID &);
    // XP2 declaration 0x2ab70f0
    NotificationID();
    // XP2 declaration 0x2cd10c0
    NotificationID(GameCore::PlayerTypes playerID, uint objectID);
    // No separate body
    void Set(const GameCore::Player::ComponentID &);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::UnitID
namespace GameCore::Player {
class UnitID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x21a3ba0
    GameCore::Player::UnitID & operator=(GameCore::Player::UnitID &&);
    // XP2 declaration 0x21a7440
    UnitID(GameCore::Player::UnitID &&);
    // XP2 declaration 0x21a7630
    UnitID(const GameCore::Player::UnitID &);
    // XP2 declaration 0x21a7700
    GameCore::Player::UnitID & operator=(const GameCore::Player::UnitID &);
    // XP2 declaration 0x21a7450
    UnitID();
    // XP2 declaration 0x20bcfc0
    UnitID(GameCore::PlayerTypes playerID, uint objectID);
    // XP2 declaration 0x2d48240
    void Set(const GameCore::Player::ComponentID & kSource);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DistrictID
namespace GameCore::Player {
class DistrictID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x242fcc0
    DistrictID();
    // No separate body
    void Set(const GameCore::Player::ComponentID &);
};
}
#endif // XP2 scaffold
