#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitOperation_XP2 : public IProperties {
public:
    bool m_IsDisabled{};

    // Linux XP2 RVA 0x2c2c270
    [[nodiscard]] bool IsIsDisabled() const { return m_IsDisabled; }

    std::uint32_t m_OperationTypeHash{};

    // Linux XP2 RVA 0x2c2c240
    [[nodiscard]] std::uint32_t GetOperationTypeHash() const { return m_OperationTypeHash; }

};
}
