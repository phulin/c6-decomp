#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x21fa0e0
    void SetGoodyHutType(const char * goodyHutType);
    // XP2 declaration 0x21fa120
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x22357a0
    static void Construct();
    // XP2 declaration 0x2235810
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2235820
    void SetIsShowMoment(bool showMoment);
    // XP2 declaration 0x2235830
    void SetWeight(int32_t weight);
    // XP2 declaration 0x227c320
    // XP2 declaration 0x227c360
    void Destruct();
    // XP2 declaration 0x22945f0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2294610
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2294900
    void SetSubTypeGoodyHutCollection(GameCore::Definition::GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection);
    // XP2 declaration 0x22cf410
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c1a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c1d0
    const char * GetTypeName() const;
};
}
