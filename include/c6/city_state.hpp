#pragma once

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::CManager
namespace GameCore::City {
class CManager : public GameCore::City::IManager {
public:
    // XP2 declaration 0x286e4d0
    static const char * GetTypeName(const GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x286e520
    static const char * GetTypeName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x286e550
    static const char * GetOwnerName(const GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x286e650
    static const char * GetName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x286e680
    static const char * GetOwnerName(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x286e6c0
    static const char * GetOwnerName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x286e5d0
    static const char * GetOwnerCivilizationAdjective(const GameCore::Player::ComponentID & kID);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Instance::BuildingYields
namespace GameCore::City {
struct Instance::BuildingYields {
public:
    // XP2 declaration 0x2718770
    ~BuildingYields();
    // XP2 declaration 0x271bc90
    GameCore::City::Instance::BuildingYields & operator=(const GameCore::City::Instance::BuildingYields &);
    // XP2 declaration 0x271bcb0
    BuildingYields(const GameCore::City::Instance::BuildingYields &);
    // XP2 declaration 0x28b8980
    BuildingYields();
    GameCore::BuildingTypes m_eBuildingType;  // offset 0x0
    GameCore::YieldIndexList<GameCore::FixedPoint> m_axYields;  // offset 0x8
};
}
#endif // XP2 scaffold
