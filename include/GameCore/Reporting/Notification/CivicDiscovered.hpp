#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class CivicDiscovered : public GameCore::Reporting::Notification::Instance {
public:
    static bool IsDuplicate(const Instance& candidate, const Instance& other);
    // XP2 declaration 0x2d2a680
    CivicDiscovered();
protected:
    // XP2 declaration 0x2d2a710
    // DWARF: static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
public:
    // XP2 declaration 0x2d2a730
    static void Register();
    // XP2 declaration 0x2d2a7f0
    virtual ~CivicDiscovered();
};

} // namespace GameCore::Reporting::Notification
