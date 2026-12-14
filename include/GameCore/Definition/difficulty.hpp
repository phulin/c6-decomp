#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Difficulty : public IProperties {
public:
    std::string m_DifficultyType{};

    // Linux XP2 RVA 0x231b7b0
    [[nodiscard]] const char* GetTypeName() const { return m_DifficultyType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DifficultyTypeHash{};

    // Linux XP2 RVA 0x20e9eb0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x20e9360
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DifficultyTypeHash; }

};
}
