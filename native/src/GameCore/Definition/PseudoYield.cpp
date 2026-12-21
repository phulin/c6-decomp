#include "String/BasicT.inl"
#include "GameCore/Definition/PseudoYield.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x1fe4ca0
uint32 GameCore::Definition::PseudoYield::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x1ff8340
uint32 GameCore::Definition::PseudoYield::GetTypeHash() const {
    return m_PseudoYieldTypeHash;
}

// Linux XP2 RVA 0x206f390
float GameCore::Definition::PseudoYield::GetDefaultValue() const {
    return m_DefaultValue;
}

// Linux XP2 RVA 0x210f090
int32 GameCore::Definition::PseudoYield::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22441f0
void GameCore::Definition::PseudoYield::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2244200
void GameCore::Definition::PseudoYield::SetDefaultValue(float defaultValue) {
    this->m_DefaultValue = defaultValue;
}

// Linux XP2 RVA 0x22f5130
void GameCore::Definition::PseudoYield::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22078c0
void PseudoYield::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) {
        m_PseudoYieldType = pseudoYieldType;
        m_PseudoYieldTypeHash = GameCore::Utilities::MakeHash(pseudoYieldType);
    } else {
        m_PseudoYieldType.Empty();
        m_PseudoYieldTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231d7e0
void PseudoYield::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d810
const char * PseudoYield::GetTypeName() const {
    return m_PseudoYieldType.c_str();
}

// Linux XP2 RVA 0x22441b0
PseudoYield::PseudoYield() = default;

// Linux XP2 RVA 0x227f000
// Linux XP2 RVA 0x227f030
PseudoYield::~PseudoYield() = default;

} // namespace GameCore::Definition
