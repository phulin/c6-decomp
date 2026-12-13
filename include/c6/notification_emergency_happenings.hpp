#pragma once

#include "c6/blocking.hpp"

namespace c6::reporting {

struct EmergencyHappenings {
    static bool IsDuplicate(const Notification& candidate, const Notification& other);
};

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::EmergencyHappenings
namespace GameCore::Reporting::Notification {
class EmergencyHappenings : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2c8d0
    virtual ~EmergencyHappenings();  // virtual slot 0
    // XP2 declaration 0x2d2c6d0
    EmergencyHappenings();
    // XP2 declaration 0x2d2c7d0
    static void Register();
    // XP2 declaration 0x2d2c840
    static void Unregister();
protected:
    // XP2 declaration 0x2d2c7b0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold
