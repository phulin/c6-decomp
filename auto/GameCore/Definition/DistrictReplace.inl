#pragma once
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/District.hpp"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::DistrictReplace::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::DistrictReplace::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DistrictReplace::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::DistrictReplace::GetTypeHash() const {
    return m_CivUniqueDistrictTypeHash;
}
inline uint32 GameCore::Definition::DistrictReplace::GetCivUniqueDistrictTypeHash() const {
    return m_CivUniqueDistrictTypeHash;
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * DistrictReplace::GetReplacementDistrictReference() const { return m_ReplacementDistrictReference; }
}
namespace GameCore::Definition {
inline void DistrictReplace::SetCivUniqueDistrictType(const char * civUniqueDistrictType) {
    if (civUniqueDistrictType) {
        m_CivUniqueDistrictType = civUniqueDistrictType;
        m_CivUniqueDistrictTypeHash = GameCore::Utilities::MakeHash(civUniqueDistrictType);
    } else {
        m_CivUniqueDistrictType.Empty();
        m_CivUniqueDistrictTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void DistrictReplace::SetReplacesDistrictType(const char * replacesDistrictType) {
    if (replacesDistrictType) {
        m_ReplacesDistrictType = replacesDistrictType;
    } else {
        m_ReplacesDistrictType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DistrictReplace::SetBaseDistrictReference(const GameCore::Definition::District * baseDistrictReference) { m_BaseDistrictReference = baseDistrictReference; }
}
namespace GameCore::Definition {
inline void DistrictReplace::SetReplacementDistrictReference(const GameCore::Definition::District * replacementDistrictReference) { m_ReplacementDistrictReference = replacementDistrictReference; }
}
namespace GameCore::Definition {
inline void DistrictReplace::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * DistrictReplace::GetReplacesDistrictType() const { return m_ReplacesDistrictType.c_str(); }
}
namespace GameCore::Definition {
inline DistrictReplace::~DistrictReplace() = default;
}
