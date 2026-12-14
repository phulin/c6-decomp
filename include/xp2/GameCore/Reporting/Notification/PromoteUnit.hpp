#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Instance.hpp"

namespace xp2::GameCore::Reporting::Notification {

class PromoteUnit : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d317b0
    PromoteUnit();
    // XP2 declaration 0x2d31df0
    // XP2 declaration 0x2d31e20
    virtual ~PromoteUnit();
private:
    xp2::Type<"Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::Default<1, 0> >"> m_aPromotableUnits;  // 0x1a0
};

} // namespace xp2::GameCore::Reporting::Notification
