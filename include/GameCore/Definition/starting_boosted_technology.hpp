#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class StartingBoostedTechnology : public IProperties {
public:
    const Technology* m_TechnologyReference{};

    // Linux XP2 RVA 0x2b2c580
    [[nodiscard]] const Technology* GetTechnologyReference() const { return m_TechnologyReference; }

};
}
