#include "String/BasicT.inl"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x216a5e0
uint32 GameCore::Definition::UnitAiInfo::GetAiTypeHash() const {
    return m_AiTypeHash;
}

// Linux XP2 RVA 0x22754e0
void GameCore::Definition::UnitAiInfo::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2312870
void GameCore::Definition::UnitAiInfo::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2323900
int32 GameCore::Definition::UnitAiInfo::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21c0ff0
const GameCore::Definition::UnitAiType * UnitAiInfo::GetUnitAiTypeReference() const { return m_UnitAiTypeReference; }

// Linux XP2 RVA 0x221c520
void UnitAiInfo::SetAiType(const char * aiType) {
    m_AiType = aiType ? aiType : "";
    m_AiTypeHash = aiType ? GameCore::Utilities::MakeHash(aiType) : 0;
}

// Linux XP2 RVA 0x221c560
void UnitAiInfo::SetUnitType(const char * unitType) {
    m_UnitType = unitType ? unitType : "";
}

// Linux XP2 RVA 0x231eef0
void UnitAiInfo::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2324da0
void UnitAiInfo::SetUnitAiTypeReference(const GameCore::Definition::UnitAiType * unitAiTypeReference) { m_UnitAiTypeReference = unitAiTypeReference; }

// Linux XP2 RVA 0x2702be0
const char * UnitAiInfo::GetUnitType() const {
    return m_UnitType.c_str();
}

// Linux XP2 RVA 0x2275480
UnitAiInfo::UnitAiInfo() = default;

// Linux XP2 RVA 0x2281530
// Linux XP2 RVA 0x2281560
UnitAiInfo::~UnitAiInfo() = default;

} // namespace GameCore::Definition
