#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_PillagedImprovement : public IProperties {
public:
    std::string m_ImprovementType{};

    // Linux XP2 RVA 0x29740b0
    [[nodiscard]] const char* GetImprovementType() const { return m_ImprovementType.c_str(); }

};
}
