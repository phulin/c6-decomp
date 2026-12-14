#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GoodyHut : public IProperties {
public:
    bool m_ShowMoment{};
    const Improvement* m_ImprovementReference{};
    DefinitionReferenceCollection<GoodyHutSubType> m_SubTypeGoodyHutCollection{};

    // Linux XP2 RVA 0x2b07a10
    [[nodiscard]] const Improvement* GetImprovementReference() const { return m_ImprovementReference; }
    // Linux XP2 RVA 0x2b07a30
    [[nodiscard]] const DefinitionReferenceCollection<GoodyHutSubType>& GetSubTypeGoodyHutCollection() const { return m_SubTypeGoodyHutCollection; }
    // Linux XP2 RVA 0x29eb690
    [[nodiscard]] bool IsShowMoment() const { return m_ShowMoment; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GoodyHutTypeHash{};
    std::int32_t m_Weight{};

    // Linux XP2 RVA 0x2b07e30
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22cf940
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GoodyHutTypeHash; }
    // Linux XP2 RVA 0x2b07a20
    [[nodiscard]] std::int32_t GetWeight() const { return m_Weight; }

};
}
