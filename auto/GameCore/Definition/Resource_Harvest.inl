#pragma once
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::Resource_Harvest::GetAmount() const {
    return m_Amount;
}
inline void GameCore::Definition::Resource_Harvest::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Resource_Harvest::SetAmount(int32 amount) {
    this->m_Amount = amount;
}
inline void GameCore::Definition::Resource_Harvest::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Resource_Harvest::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline uint32 GameCore::Definition::Resource_Harvest::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Resource_Harvest::GetYieldReference() const { return m_YieldReference; }
}
namespace GameCore::Definition {
inline void Resource_Harvest::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Resource_Harvest::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Resource_Harvest::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void Resource_Harvest::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void Resource_Harvest::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline Resource_Harvest::~Resource_Harvest() = default;
}
