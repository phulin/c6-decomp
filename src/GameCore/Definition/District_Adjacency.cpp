#include "GameCore/Definition/District_Adjacency.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2230220
District_Adjacency::District_Adjacency() = default;

// Linux XP2 RVA 0x227b0f0
// Linux XP2 RVA 0x227b120
District_Adjacency::~District_Adjacency() = default;

// Linux XP2 RVA 0x21f5460
void District_Adjacency::SetDistrictType(const char* type) {
    m_DistrictType = type ? type : "";
}

// Linux XP2 RVA 0x21f5480
void District_Adjacency::SetYieldChangeId(const char* id) {
    m_YieldChangeId = id ? id : "";
}

// Linux XP2 RVA 0x2230280
void District_Adjacency::SetDatabaseRowId(std::int32_t id) {
    m_DatabaseRowId = id;
}

// Linux XP2 RVA 0x228d610
std::int32_t District_Adjacency::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x228faa0
void District_Adjacency::SetYieldChangeReference(const Adjacency_YieldChange* change) {
    m_YieldChangeReference = change;
}

// Linux XP2 RVA 0x22c3350
void District_Adjacency::SetCollectionIndex(std::uint32_t index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x231ba60
void District_Adjacency::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x21d5820
    [[nodiscard]] const Adjacency_YieldChange* District_Adjacency::GetYieldChangeReference() const { return m_YieldChangeReference; }

}
