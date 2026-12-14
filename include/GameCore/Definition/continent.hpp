#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Continent : public IProperties {
public:
    std::string m_ContinentType{};
    std::optional<std::string> m_Description{};

    // Linux XP2 RVA 0x2907580
    [[nodiscard]] const char* GetContinentType() const { return m_ContinentType.c_str(); }
    // Linux XP2 RVA 0x295bd20
    [[nodiscard]] const char* GetDescription() const { return m_Description ? m_Description->c_str() : nullptr; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ContinentTypeHash{};

    // Linux XP2 RVA 0x295bd10
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22bacc0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ContinentTypeHash; }

};
}
