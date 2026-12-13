#pragma once

#include "c6/blocking.hpp"

namespace c6::reporting {

struct BoostTech {
    static bool IsDuplicate(const Notification& candidate, const Notification& other);
};

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::BoostTech
namespace GameCore::Reporting::Notification {
class BoostTech : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d29380
    virtual ~BoostTech();  // virtual slot 0
    // XP2 declaration 0x2d29210
    BoostTech();
    // XP2 declaration 0x2d292c0
    static void Register();
    // XP2 declaration 0x2d292f0
    static void Unregister();
protected:
    // XP2 declaration 0x2d292a0
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold
