#pragma once

#include "xp2/types.hpp"
#include <string>
#include <vector>

namespace GameCore::Emergency::Reflection {

class Constants1 {
public:
    // XP2 declaration 0x27297e0
    ~Constants1();
    // XP2 declaration 0x272a820
    Constants1(GameCore::Emergency::Reflection::Constants1 &&);
    // XP2 declaration 0x272b380
    Constants1(const GameCore::Emergency::Reflection::Constants1 &);
    // XP2 declaration 0x272ede0
    Constants1();
    // XP2 declaration 0x2785f90
    GameCore::Emergency::Reflection::Constants1 & operator=(const GameCore::Emergency::Reflection::Constants1 &);
private:
    GameCore::PlayerTypes m_eTarget;  // 0x0
    GameCore::EmergencyTypes m_eEmergency;  // 0x4
    std::vector<std::string> m_sMemberRewardText;  // 0x8
    std::vector<std::string> m_sMemberRewardTextFirst;  // 0x20
    std::vector<std::string> m_sMemberRewardTextTop;  // 0x38
    std::vector<std::string> m_sMemberRewardTextBottom;  // 0x50
    std::vector<std::string> m_sMemberRewardTextExtra;  // 0x68
    std::vector<std::string> m_sTargetRewardText;  // 0x80
    String::Basic m_sExtraRewards;  // 0x98
    std::vector<std::string> m_sBuffText;  // 0xa0
    String::Basic m_sExtraBuffs;  // 0xb8
    String::Basic m_sCrisisName;  // 0xc0
    String::Basic m_sFlavor;  // 0xc8
    String::Basic m_sTypeDescriptionTentative;  // 0xd0
    String::Basic m_sTypeDescription;  // 0xd8
    String::Basic m_sTypeDescriptionShort;  // 0xe0
    String::Basic m_sGoalDescription;  // 0xe8
    String::Basic m_sShortGoalDescription;  // 0xf0
    String::Basic m_sTargetShortGoalDescription;  // 0xf8
    String::Basic m_sCityName;  // 0x100
    std::vector<std::string> m_sScoreSourcesText;  // 0x108
};

} // namespace GameCore::Emergency::Reflection
