#pragma once

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::PrideMomentRecorded
namespace GameCore::Reporting::Notification {
class PrideMomentRecorded : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d31790
    virtual ~PrideMomentRecorded();  // virtual slot 0
    // XP2 declaration 0x2d31620
    PrideMomentRecorded();
    // XP2 declaration 0x2d31640  stock notification
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;  // virtual slot 11
    // XP2 declaration 0x2d316b0
    static void Register();
    // XP2 declaration 0x2d31700
    static void Unregister();
protected:
    // XP2 declaration 0x2d316e0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold
