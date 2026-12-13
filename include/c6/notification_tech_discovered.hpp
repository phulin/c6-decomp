#pragma once

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::TechDiscovered
namespace GameCore::Reporting::Notification {
class TechDiscovered : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d321e0
    virtual ~TechDiscovered();  // virtual slot 0
    // XP2 declaration 0x2d32070
    TechDiscovered();
    // XP2 declaration 0x2d32090  stock notification
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;  // virtual slot 11
    // XP2 declaration 0x2d32120
    static void Register();
    // XP2 declaration 0x2d32150
    static void Unregister();
protected:
    // XP2 declaration 0x2d32100
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold
