#include "String/BasicT.inl"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x222b7b0
void GameCore::Definition::DeforestationLevel::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222b7c0
void GameCore::Definition::DeforestationLevel::SetDeforestationPointsPerTurn(int32 deforestationPointsPerTurn) {
    this->m_DeforestationPointsPerTurn = deforestationPointsPerTurn;
}

// Linux XP2 RVA 0x222b7d0
void GameCore::Definition::DeforestationLevel::SetMaxDeforestationPercent(int32 maxDeforestationPercent) {
    this->m_MaxDeforestationPercent = maxDeforestationPercent;
}

// Linux XP2 RVA 0x22bcb50
void GameCore::Definition::DeforestationLevel::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22bd080
uint32 GameCore::Definition::DeforestationLevel::GetTypeHash() const {
    return m_DeforestationTypeHash;
}

// Linux XP2 RVA 0x295e420
uint32 GameCore::Definition::DeforestationLevel::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2974500
int32 GameCore::Definition::DeforestationLevel::GetMaxDeforestationPercent() const {
    return m_MaxDeforestationPercent;
}

// Linux XP2 RVA 0x2974510
int32 GameCore::Definition::DeforestationLevel::GetDeforestationPointsPerTurn() const {
    return m_DeforestationPointsPerTurn;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f20e0
void DeforestationLevel::SetDeforestationType(const char * deforestationType) {
    if (deforestationType) {
        m_DeforestationType = deforestationType;
        m_DeforestationTypeHash = GameCore::Utilities::MakeHash(deforestationType);
    } else {
        m_DeforestationType.Empty();
        m_DeforestationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f2120
void DeforestationLevel::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x21f2140
void DeforestationLevel::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x231b720
void DeforestationLevel::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b750
const char * DeforestationLevel::GetTypeName() const {
    return m_DeforestationType.c_str();
}

// Linux XP2 RVA 0x295e590
const char * DeforestationLevel::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x222b730
DeforestationLevel::DeforestationLevel() = default;

// Linux XP2 RVA 0x227a580
// Linux XP2 RVA 0x227a5c0
DeforestationLevel::~DeforestationLevel() = default;

} // namespace GameCore::Definition
