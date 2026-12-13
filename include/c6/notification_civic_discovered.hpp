#pragma once

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CivicDiscovered
namespace GameCore::Reporting::Notification {
class CivicDiscovered : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2a7f0
    virtual ~CivicDiscovered();  // virtual slot 0
    // XP2 declaration 0x2d2a680
    CivicDiscovered();
    // XP2 declaration 0x2d2a6a0  stock notification
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;  // virtual slot 11
    // XP2 declaration 0x2d2a730
    static void Register();
    // XP2 declaration 0x2d2a760
    static void Unregister();
protected:
    // XP2 declaration 0x2d2a710
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold
