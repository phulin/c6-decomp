#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Unit_RebellionTag : public IProperties {
public:
    std::string m_Tag{};
    std::optional<std::string> m_ForbiddenTag{};

    // Linux XP2 RVA 0x2879380
    [[nodiscard]] const char* GetForbiddenTag() const { return m_ForbiddenTag ? m_ForbiddenTag->c_str() : nullptr; }
    // Linux XP2 RVA 0x2879370
    [[nodiscard]] const char* GetTag() const { return m_Tag.c_str(); }

    std::int32_t m_NumCreated{};
    std::int32_t m_RebellionLevel{};

    // Linux XP2 RVA 0x2879360
    [[nodiscard]] std::int32_t GetNumCreated() const { return m_NumCreated; }
    // Linux XP2 RVA 0x2879350
    [[nodiscard]] std::int32_t GetRebellionLevel() const { return m_RebellionLevel; }

};
}
