#pragma once

#include "c6/blocking.hpp"

namespace c6::reporting {

struct TechDiscovered {
    static bool IsDuplicate(const Notification& candidate, const Notification& other);
};

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::TechDiscovered
namespace GameCore::Reporting::Notification {
class TechDiscovered : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d321e0
    virtual ~TechDiscovered();  // virtual slot 0
    // XP2 declaration 0x2d32070
    TechDiscovered();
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
