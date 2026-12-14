#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ResolutionEffect : public IProperties {
public:
    std::string m_ModifierId{};

    // Linux XP2 RVA 0x2907880
    [[nodiscard]] const char* GetModifierId() const { return m_ModifierId.c_str(); }

    std::int32_t m_WhichEffect{};

    // Linux XP2 RVA 0x242c490
    [[nodiscard]] std::int32_t GetWhichEffect() const { return m_WhichEffect; }

};
}
