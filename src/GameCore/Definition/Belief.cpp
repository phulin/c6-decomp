#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eafe0
void Belief::SetBeliefClassType(const char* beliefClassType) {
    m_BeliefClassType = beliefClassType ? beliefClassType : "";
    m_BeliefClassTypeHash = beliefClassType ? GameCore::Utilities::MakeHash(beliefClassType) : 0;
}

// Linux XP2 RVA 0x21eb020
void Belief::SetBeliefType(const char* beliefType) {
    m_BeliefType = beliefType ? beliefType : "";
    m_BeliefTypeHash = beliefType ? GameCore::Utilities::MakeHash(beliefType) : 0;
}

// Linux XP2 RVA 0x21eb060
void Belief::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21eb080
void Belief::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2222f20
Belief::Belief() = default;

// Linux XP2 RVA 0x2278bc0
// Linux XP2 RVA 0x2278c00
Belief::~Belief() = default;

// Linux XP2 RVA 0x231ae70
void Belief::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2284080
    [[nodiscard]] std::int32_t Belief::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2222fb0
    void Belief::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ae880
    void Belief::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2179670
    [[nodiscard]] const BeliefClass* Belief::GetBeliefClassTypeReference() const { return m_BeliefClassTypeReference; }

    // Linux XP2 RVA 0x2284100
    void Belief::SetBeliefClassTypeReference(const BeliefClass* beliefClassTypeReference) { m_BeliefClassTypeReference = beliefClassTypeReference; }

    // Linux XP2 RVA 0x2179690
    [[nodiscard]] const char* Belief::GetBeliefType() const { return m_BeliefType.c_str(); }

    // Linux XP2 RVA 0x242fbe0
    [[nodiscard]] const char* Belief::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x231aea0
    [[nodiscard]] const char* Belief::GetTypeName() const { return m_BeliefType.c_str(); }

    // Linux XP2 RVA 0x29d4180
    [[nodiscard]] std::uint32_t Belief::GetBeliefClassTypeHash() const { return m_BeliefClassTypeHash; }

    // Linux XP2 RVA 0x20e9e70
    [[nodiscard]] std::uint32_t Belief::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x20e90f0
    [[nodiscard]] std::uint32_t Belief::GetTypeHash() const { return m_BeliefTypeHash; }

}
