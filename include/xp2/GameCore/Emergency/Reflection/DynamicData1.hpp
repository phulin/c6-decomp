#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Emergency::Reflection {

class DynamicData1 {
public:
    // XP2 declaration 0x27297b0
    ~DynamicData1();
    // XP2 declaration 0x272ab30
    DynamicData1(GameCore::Emergency::Reflection::DynamicData1 &&);
    // XP2 declaration 0x272b690
    DynamicData1(const GameCore::Emergency::Reflection::DynamicData1 &);
    // XP2 declaration 0x272f070
    DynamicData1();
    // XP2 declaration 0x2786100
    GameCore::Emergency::Reflection::DynamicData1 & operator=(const GameCore::Emergency::Reflection::DynamicData1 &);
private:
    xp2::Type<"Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >"> m_eMembers;  // 0x0
    xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> m_sGoalNames;  // 0x18
    xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> m_sTargetGoalNames;  // 0x30
    xp2::Type<"Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >"> m_eCaresAbout;  // 0x48
    bool m_bStarted;  // 0x60
};

} // namespace xp2::GameCore::Emergency::Reflection
