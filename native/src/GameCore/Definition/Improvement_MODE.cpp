#include "String/BasicT.inl"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x223c090
void GameCore::Definition::Improvement_MODE::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x223c0a0
void GameCore::Definition::Improvement_MODE::SetIsCorporation(bool corporation) {
    this->m_Corporation = corporation;
}

// Linux XP2 RVA 0x223c0b0
void GameCore::Definition::Improvement_MODE::SetIsIndustry(bool industry) {
    this->m_Industry = industry;
}

// Linux XP2 RVA 0x22de9b0
void GameCore::Definition::Improvement_MODE::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22deee0
uint32 GameCore::Definition::Improvement_MODE::GetTypeHash() const {
    return m_ImprovementTypeHash;
}

// Linux XP2 RVA 0x264caa0
bool GameCore::Definition::Improvement_MODE::IsIndustry() const {
    return m_Industry;
}

// Linux XP2 RVA 0x264cab0
bool GameCore::Definition::Improvement_MODE::IsCorporation() const {
    return m_Corporation;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200150
void Improvement_MODE::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231cab0
void Improvement_MODE::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cae0
const char * Improvement_MODE::GetTypeName() const {
    return m_ImprovementType.c_str();
}

// Linux XP2 RVA 0x223c050
Improvement_MODE::Improvement_MODE() = default;

// Linux XP2 RVA 0x227d720
// Linux XP2 RVA 0x227d750
Improvement_MODE::~Improvement_MODE() = default;

} // namespace GameCore::Definition
