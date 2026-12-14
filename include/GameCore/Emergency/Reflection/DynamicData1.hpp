#pragma once

#include "xp2/types.hpp"
#include <string>
#include <vector>

namespace GameCore::Emergency::Reflection {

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
    std::vector<GameCore::PlayerTypes> m_eMembers;  // 0x0
    std::vector<std::string> m_sGoalNames;  // 0x18
    std::vector<std::string> m_sTargetGoalNames;  // 0x30
    std::vector<GameCore::PlayerTypes> m_eCaresAbout;  // 0x48
    bool m_bStarted;  // 0x60
};

} // namespace GameCore::Emergency::Reflection
