#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa0e0
void GoodyHut::SetGoodyHutType(const char* goodyHutType) {
    m_GoodyHutType = goodyHutType ? goodyHutType : "";
    m_GoodyHutTypeHash = goodyHutType ? GameCore::Utilities::MakeHash(goodyHutType) : 0;
}

// Linux XP2 RVA 0x21fa120
void GoodyHut::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x22357a0
GoodyHut::GoodyHut() = default;

// Linux XP2 RVA 0x227c320
// Linux XP2 RVA 0x227c360
GoodyHut::~GoodyHut() = default;

// Linux XP2 RVA 0x231c1a0
void GoodyHut::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c1d0
const char* GoodyHut::GetTypeName() const {
    return m_GoodyHutType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22945f0
    [[nodiscard]] std::int32_t GoodyHut::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2235810
    void GoodyHut::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22cf410
    void GoodyHut::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2235820
    void GoodyHut::SetIsShowMoment(bool showMoment) { m_ShowMoment = showMoment; }

    // Linux XP2 RVA 0x2235830
    void GoodyHut::SetWeight(std::int32_t weight) { m_Weight = weight; }

    // Linux XP2 RVA 0x2294610
    void GoodyHut::SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }

    // Linux XP2 RVA 0x2294900
    void GoodyHut::SetSubTypeGoodyHutCollection(GoodyHutSubTypeReferenceCollection&& subTypeGoodyHutCollection) { m_SubTypeGoodyHutCollection = std::move(subTypeGoodyHutCollection); }

    // Linux XP2 RVA 0x2b07a10
    [[nodiscard]] const Improvement* GoodyHut::GetImprovementReference() const { return m_ImprovementReference; }

    // Linux XP2 RVA 0x2b07a30
    [[nodiscard]] const DefinitionReferenceCollection<GoodyHutSubType>& GoodyHut::GetSubTypeGoodyHutCollection() const { return m_SubTypeGoodyHutCollection; }

    // Linux XP2 RVA 0x29eb690
    [[nodiscard]] bool GoodyHut::IsShowMoment() const { return m_ShowMoment; }

    // Linux XP2 RVA 0x2b07e30
    [[nodiscard]] std::uint32_t GoodyHut::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22cf940
    [[nodiscard]] std::uint32_t GoodyHut::GetTypeHash() const { return m_GoodyHutTypeHash; }

    // Linux XP2 RVA 0x2b07a20
    [[nodiscard]] std::int32_t GoodyHut::GetWeight() const { return m_Weight; }

}
