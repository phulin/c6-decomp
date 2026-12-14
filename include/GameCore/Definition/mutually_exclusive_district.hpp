#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class MutuallyExclusiveDistrict : public IProperties {
public:
    const District* m_MutuallyExclusiveDistrictReference{};

    // Linux XP2 RVA 0x285fcd0
    [[nodiscard]] const District* GetMutuallyExclusiveDistrictReference() const { return m_MutuallyExclusiveDistrictReference; }

};
}
