#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Government_SlotCount : public IProperties {
public:
    const GovernmentSlot* m_SlotReference{};

    // Linux XP2 RVA 0x21d5bb0
    [[nodiscard]] const GovernmentSlot* GetSlotReference() const { return m_SlotReference; }

    std::int32_t m_NumSlots{};

    // Linux XP2 RVA 0x21d5ba0
    [[nodiscard]] std::int32_t GetNumSlots() const { return m_NumSlots; }

};
}
