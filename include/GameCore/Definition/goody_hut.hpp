#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GoodyHut : public IProperties {
public:
    std::string m_GoodyHutType{};
    std::string m_ImprovementType{};

    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x22945f0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2235810
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22cf410
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2235820
    void SetIsShowMoment(bool showMoment) { m_ShowMoment = showMoment; }
    // Linux XP2 RVA 0x2235830
    void SetWeight(std::int32_t weight) { m_Weight = weight; }
    // Linux XP2 RVA 0x2294610
    void SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }
    // Linux XP2 RVA 0x2294900
    void SetSubTypeGoodyHutCollection(GoodyHutSubTypeReferenceCollection&& subTypeGoodyHutCollection) { m_SubTypeGoodyHutCollection = std::move(subTypeGoodyHutCollection); }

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

    void SetGoodyHutType(const char * goodyHutType);
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x22357a0
    static void Construct();
    // XP2 declaration 0x227c320
    // XP2 declaration 0x227c360
    void Destruct();
    // XP2 declaration 0x231c1a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
