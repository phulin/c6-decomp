#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200150
void Improvement_MODE::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
    m_ImprovementTypeHash = improvementType ? GameCore::Utilities::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x223c050
Improvement_MODE::Improvement_MODE() = default;

// Linux XP2 RVA 0x227d720
// Linux XP2 RVA 0x227d750
Improvement_MODE::~Improvement_MODE() = default;

// Linux XP2 RVA 0x231cab0
void Improvement_MODE::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cae0
const char* Improvement_MODE::GetTypeName() const {
    return m_ImprovementType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x223c090
    void Improvement_MODE::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22de9b0
    void Improvement_MODE::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x264cab0
    [[nodiscard]] bool Improvement_MODE::IsCorporation() const { return m_Corporation; }

    // Linux XP2 RVA 0x223c0a0
    void Improvement_MODE::SetIsCorporation(bool corporation) { m_Corporation = corporation; }

    // Linux XP2 RVA 0x223c0b0
    void Improvement_MODE::SetIsIndustry(bool industry) { m_Industry = industry; }

    // Linux XP2 RVA 0x264caa0
    [[nodiscard]] bool Improvement_MODE::IsIndustry() const { return m_Industry; }

    // Linux XP2 RVA 0x22deee0
    [[nodiscard]] std::uint32_t Improvement_MODE::GetTypeHash() const { return m_ImprovementTypeHash; }

}
