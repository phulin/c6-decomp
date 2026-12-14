#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class StartingBoostedCivic : public IProperties {
public:
    const Civic* m_CivicReference{};

    // Linux XP2 RVA 0x2b2c540
    [[nodiscard]] const Civic* GetCivicReference() const { return m_CivicReference; }

};
}
