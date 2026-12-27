#pragma once
#include "GameCore/Definition/UnitAiType.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::UnitAiType::GetTypeHash() const {
    return m_AiTypeHash;
}
inline void GameCore::Definition::UnitAiType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitAiType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::UnitAiType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline void UnitAiType::SetAiType(const char * aiType) {
    if (aiType) {
        m_AiType = aiType;
        m_AiTypeHash = GameCore::Utilities::MakeHash(aiType);
    } else {
        m_AiType.Empty();
        m_AiTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void UnitAiType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline UnitAiType::~UnitAiType() = default;
}
namespace GameCore::Definition {
inline GameCore::Optional<bool> UnitAiType::IsPriority() const {
    return m_Priority;
}
}
namespace GameCore::Definition {
inline void UnitAiType::SetIsPriority(const GameCore::Optional<bool> & priority) {
    m_Priority = priority;
}
}
namespace GameCore::Definition {
inline void UnitAiType::SetTypeValue(const GameCore::Optional<int> & typeValue) {
    m_TypeValue = typeValue;
}
}
