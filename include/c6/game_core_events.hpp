#pragma once

#if 0 // XP2 scaffold
// GameCore::Events::BuildingEvent::BuildingVisState1
namespace GameCore::Events::BuildingEvent {
struct BuildingVisState1 {
public:
    GameCore::BuildingTypes eBuilding;  // offset 0x0
    GameCore::RevealedState eVisState;  // offset 0x4
    int iPercentComplete;  // offset 0x8
    bool bPillaged;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Events::CacheEventData
namespace GameCore::Events {
struct CacheEventData {
public:
    uint hType;  // offset 0x0
    uint hSubType;  // offset 0x4
    GameCore::Events::CacheEventStreamID kStreamID;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Events::CacheEventStreamID
namespace GameCore::Events {
struct CacheEventStreamID {
public:
    uint hType;  // offset 0x0
    uint uiID;  // offset 0x4
    // No separate body
    CacheEventStreamID();
    // XP2 declaration 0x2707010
    CacheEventStreamID(uint hTypeIn, uint uiIDIn);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Events::EventData
namespace GameCore::Events {
struct EventData {
public:
    // No separate body
    EventData();
    // XP2 declaration 0x27248c0
    EventData(uint hWantType);
    // No separate body
    uint GetType();
    uint hType;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Events::EventData1
namespace GameCore::Events {
struct EventData1 : public GameCore::Events::EventData {
public:
    enum Types { Type = 1682424637, };
    // XP2 declaration 0x2724670
    EventData1();
    uint hSubType;  // offset 0x4
    GameCore::Player::UnitID kUnit1;  // offset 0x8
    GameCore::Player::UnitID kUnit2;  // offset 0x10
    GameCore::Player::CityID kCity1;  // offset 0x18
    GameCore::Player::CityID kCity2;  // offset 0x20
    GameCore::Player::DistrictID kDistrict1;  // offset 0x28
    GameCore::Player::DistrictID kDistrict2;  // offset 0x30
    GameCore::Player::ComponentID kComponentID1;  // offset 0x38
    GameCore::Player::ComponentID kComponentID2;  // offset 0x40
    GameCore::PlotCoord kLocation;  // offset 0x48
    int iData1;  // offset 0x50
    int iData2;  // offset 0x54
    int iData3;  // offset 0x58
    float fData1;  // offset 0x5c
    float fData2;  // offset 0x60
    float fData3;  // offset 0x64
    const char * pszMessage;  // offset 0x68
};
}
#endif // XP2 scaffold
