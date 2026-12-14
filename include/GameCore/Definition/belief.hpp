#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Belief : public IProperties {
public:
    std::string m_BeliefType{};
    std::string m_Name{};

    // Linux XP2 RVA 0x2179690
    [[nodiscard]] const char* GetBeliefType() const { return m_BeliefType.c_str(); }
    // Linux XP2 RVA 0x242fbe0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x231aea0
    [[nodiscard]] const char* GetTypeName() const { return m_BeliefType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_BeliefClassTypeHash{};
    std::uint32_t m_BeliefTypeHash{};

    // Linux XP2 RVA 0x29d4180
    [[nodiscard]] std::uint32_t GetBeliefClassTypeHash() const { return m_BeliefClassTypeHash; }
    // Linux XP2 RVA 0x20e9e70
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x20e90f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_BeliefTypeHash; }

};
}
