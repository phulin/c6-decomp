#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }

#include "GameCore/Notifications/Types.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"

namespace GameCore::Reporting::Notification {

class TechDiscovered : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d32070
    TechDiscovered();
    // XP2 declaration 0x2d32090
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;
    // XP2 declaration 0x2d32120
    static void Register();
    // XP2 declaration 0x2d32150
    static void Unregister();
protected:
    // XP2 declaration 0x2d32100
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification
