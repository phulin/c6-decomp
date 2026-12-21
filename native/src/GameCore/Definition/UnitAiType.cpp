#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/UnitAiType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x214f220
uint32 GameCore::Definition::UnitAiType::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2159a40
uint32 GameCore::Definition::UnitAiType::GetAiTypeHash() const {
    return m_AiTypeHash;
}

// Linux XP2 RVA 0x21a6270
uint32 GameCore::Definition::UnitAiType::GetTypeHash() const {
    return m_AiTypeHash;
}

// Linux XP2 RVA 0x2275650
void GameCore::Definition::UnitAiType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2312b80
void GameCore::Definition::UnitAiType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2324d90
int32 GameCore::Definition::UnitAiType::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c640
void UnitAiType::SetAiType(const char * aiType) {
    if (aiType) {
        m_AiType = aiType;
        m_AiTypeHash = GameCore::Utilities::MakeHash(aiType);
    } else {
        m_AiType.Empty();
        m_AiTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231ef20
void UnitAiType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ef50
const char * UnitAiType::GetTypeName() const {
    return m_AiType.c_str();
}

// Linux XP2 RVA 0x22755f0
UnitAiType::UnitAiType() = default;

// Linux XP2 RVA 0x2281580
// Linux XP2 RVA 0x22815b0
UnitAiType::~UnitAiType() = default;

// Linux XP2 RVA 0x21c1410
GameCore::Optional<bool> UnitAiType::IsPriority() const {
    return m_Priority;
}

// Linux XP2 RVA 0x2275660
void UnitAiType::SetIsPriority(const GameCore::Optional<bool> & priority) {
    m_Priority = priority;
}

// Linux XP2 RVA 0x2275670
void UnitAiType::SetTypeValue(const GameCore::Optional<int> & typeValue) {
    m_TypeValue = typeValue;
}

} // namespace GameCore::Definition
