#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IGameHistoryManager1
namespace GameCore::Interfaces {
class IGameHistoryManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c886d0
    IGameHistoryManager1();
    // XP2 declaration 0x2c86ae0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetMajorMomentCountByPlayer(GameCore::PlayerTypes) const = 0;  // virtual slot 2
    // No separate body
    virtual int GetMinorMomentCountByPlayer(GameCore::PlayerTypes) const = 0;  // virtual slot 3
};
}
#endif // XP2 scaffold
