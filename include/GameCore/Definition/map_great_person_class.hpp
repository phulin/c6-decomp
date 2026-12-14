#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Map_GreatPersonClass : public IProperties {
public:
    std::optional<std::int32_t> m_MaxWorldInstances{};
    const GreatPersonClass* m_GreatPersonClassReference{};

    // Linux XP2 RVA 0x29d4170
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }
    // Linux XP2 RVA 0x29d4150
    [[nodiscard]] std::optional<std::int32_t> GetMaxWorldInstances() const { return m_MaxWorldInstances; }

};
}
