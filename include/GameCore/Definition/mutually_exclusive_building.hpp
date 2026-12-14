#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class MutuallyExclusiveBuilding : public IProperties {
public:
    const Building* m_MutuallyExclusiveBuildingReference{};

    // Linux XP2 RVA 0x1fe5320
    [[nodiscard]] const Building* GetMutuallyExclusiveBuildingReference() const { return m_MutuallyExclusiveBuildingReference; }

};
}
