#include "String/BasicT.inl"
#include "GameCore/Definition/StartBiasRiver.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x226ea50
void GameCore::Definition::StartBiasRiver::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226ea60
void GameCore::Definition::StartBiasRiver::SetTier(int32 tier) {
    this->m_Tier = tier;
}

// Linux XP2 RVA 0x228a920
int32 GameCore::Definition::StartBiasRiver::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2305ac0
void GameCore::Definition::StartBiasRiver::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2305ff0
uint32 GameCore::Definition::StartBiasRiver::GetTypeHash() const {
    return m_CivilizationTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217e80
void StartBiasRiver::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231e4b0
void StartBiasRiver::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e4e0
const char * StartBiasRiver::GetTypeName() const {
    return m_CivilizationType.c_str();
}

// Linux XP2 RVA 0x2321050
void StartBiasRiver::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) { m_CivilizationReference = civilizationReference; }

// Linux XP2 RVA 0x226ea10
StartBiasRiver::StartBiasRiver() = default;

// Linux XP2 RVA 0x22804f0
// Linux XP2 RVA 0x2280520
StartBiasRiver::~StartBiasRiver() = default;

} // namespace GameCore::Definition
