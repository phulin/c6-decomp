#pragma once

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::BoostCivic
namespace GameCore::Reporting::Notification {
class BoostCivic : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d291e0
    virtual ~BoostCivic();  // virtual slot 0
    // XP2 declaration 0x2d29070
    BoostCivic();
    // XP2 declaration 0x2d29090  stock notification
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;  // virtual slot 11
    // XP2 declaration 0x2d29120
    static void Register();
    // XP2 declaration 0x2d29150
    static void Unregister();
protected:
    // XP2 declaration 0x2d29100
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold
