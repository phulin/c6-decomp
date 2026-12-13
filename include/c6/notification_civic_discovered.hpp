#pragma once

#include "c6/blocking.hpp"

namespace c6::reporting {

struct CivicDiscovered {
    static bool IsDuplicate(const Notification& candidate, const Notification& other);
};

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::CivicDiscovered
namespace GameCore::Reporting::Notification {
class CivicDiscovered : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2a7f0
    virtual ~CivicDiscovered();  // virtual slot 0
    // XP2 declaration 0x2d2a680
    CivicDiscovered();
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
