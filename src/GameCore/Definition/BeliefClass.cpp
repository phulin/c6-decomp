#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb1b0
void BeliefClass::SetBeliefClassType(const char* beliefClassType) {
    m_BeliefClassType = beliefClassType ? beliefClassType : "";
    m_BeliefClassTypeHash = beliefClassType ? GameCore::Utilities::MakeHash(beliefClassType) : 0;
}

// Linux XP2 RVA 0x21eb1f0
void BeliefClass::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22230c0
BeliefClass::BeliefClass() = default;

// Linux XP2 RVA 0x2278c20
// Linux XP2 RVA 0x2278c50
BeliefClass::~BeliefClass() = default;

// Linux XP2 RVA 0x231aed0
void BeliefClass::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231af00
const char* BeliefClass::GetTypeName() const {
    return m_BeliefClassType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22840f0
    [[nodiscard]] std::int32_t BeliefClass::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2223120
    void BeliefClass::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2179680
    [[nodiscard]] std::uint32_t BeliefClass::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22af090
    void BeliefClass::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22af5c0
    [[nodiscard]] std::uint32_t BeliefClass::GetTypeHash() const { return m_BeliefClassTypeHash; }

    // Linux XP2 RVA 0x2223130
    void BeliefClass::SetAdoptionOrder(std::int32_t adoptionOrder) { m_AdoptionOrder = adoptionOrder; }

    // Linux XP2 RVA 0x2a17d70
    [[nodiscard]] std::int32_t BeliefClass::GetMaxInReligion() const { return m_MaxInReligion; }

    // Linux XP2 RVA 0x2223140
    void BeliefClass::SetMaxInReligion(std::int32_t maxInReligion) { m_MaxInReligion = maxInReligion; }

}
