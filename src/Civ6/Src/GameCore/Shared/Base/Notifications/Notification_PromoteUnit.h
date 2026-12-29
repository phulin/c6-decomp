#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Reporting::Notification {

class PromoteUnit : public GameCore::Reporting::Notification::Instance {
    ::Types::Vector<GameCore::Player::ComponentID, ::Types::LinearAlloc::Default<1, 0> > m_aPromotableUnits;
public:
    // XP2 declaration 0x2d317b0
    PromoteUnit();
    // XP2 declaration 0x2d31850
    virtual bool IsDuplicate(const GameCore::Reporting::Notification::Instance & kCompareTo) const;
    // XP2 declaration 0x2d31890
    virtual bool IsExpired() const;
    // XP2 declaration 0x2d318b0
    virtual bool IsValidForPhase() const;
    // XP2 declaration 0x2d31800
    virtual void Initialize(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
    // XP2 declaration 0x2d31c70
    static void Register();
    // XP2 declaration 0x2d31ca0
    static void Unregister();
    // XP2 declaration 0x2d318c0
    void AddPromotableUnit(const GameCore::Player::ComponentID & unitID);
    // XP2 declaration 0x2d31aa0
    void RemovePromotableUnit(const GameCore::Player::ComponentID & unitID);
protected:
    // XP2 declaration 0x2d31b70
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const ::Data::TypedVariantKeyedContainer * pkParameters);
};

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
namespace GameCore::Reporting::Notification {
inline PromoteUnit::PromoteUnit() : Instance(Notifications::Types::NOTIFICATION_UNIT_PROMOTION_AVAILABLE) {}
}
