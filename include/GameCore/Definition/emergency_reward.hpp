#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class EmergencyReward : public IProperties {
public:
    std::string m_ModifierID{};
    bool m_OnSuccess{};

    // Linux XP2 RVA 0x2939120
    [[nodiscard]] const char* GetModifierID() const { return m_ModifierID.c_str(); }
    // Linux XP2 RVA 0x272e9b0
    [[nodiscard]] bool IsOnSuccess() const { return m_OnSuccess; }

};
}
