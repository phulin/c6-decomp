#pragma once
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWork.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GreatWork::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GreatWork::SetTourism(int32 tourism) {
    this->m_Tourism = tourism;
}
inline int32 GameCore::Definition::GreatWork::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GreatWork::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void GreatWork::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GreatWork::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }
}
namespace GameCore::Definition {
inline void GreatWork::SetGreatPersonReference(const GameCore::Definition::GreatPersonIndividual * greatPersonReference) { m_GreatPersonReference = greatPersonReference; }
}
namespace GameCore::Definition {
inline void GreatWork::SetGreatWorkObjectReference(const GameCore::Definition::GreatWorkObjectType * greatWorkObjectReference) { m_GreatWorkObjectReference = greatWorkObjectReference; }
}
namespace GameCore::Definition {
inline void GreatWork::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GreatWork::GetTypeName() const { return m_GreatWorkType.c_str(); }
}
namespace GameCore::Definition {
inline const char * GreatWork::GetGreatWorkType() const {
    return m_GreatWorkType.c_str();
}
}
namespace GameCore::Definition {
inline const char * GreatWork::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const char * GreatWork::GetGreatWorkObjectType() const { return m_GreatWorkObjectType.c_str(); }
}
namespace GameCore::Definition {
inline void GreatWork::SetBuildingCollection(BuildingReferenceCollection && buildingCollection) {
    m_BuildingCollection = std::move(buildingCollection);
}
}
namespace GameCore::Definition {
inline void GreatWork::SetYieldChanges(GreatWork_YieldChangeReferenceCollection && yieldChanges) {
    m_YieldChanges = std::move(yieldChanges);
}
}
