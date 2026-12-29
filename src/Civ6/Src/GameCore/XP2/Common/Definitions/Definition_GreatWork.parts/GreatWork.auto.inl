#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void GreatWork::SetGreatWorkObjectType(const char * greatWorkObjectType) {
    if (greatWorkObjectType) {
        m_GreatWorkObjectType = greatWorkObjectType;
        m_GreatWorkObjectTypeHash = GameCore::Utilities::MakeHash(greatWorkObjectType);
    } else {
        m_GreatWorkObjectType.Empty();
        m_GreatWorkObjectTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GreatWork::SetGreatWorkType(const char * greatWorkType) {
    if (greatWorkType) {
        m_GreatWorkType = greatWorkType;
        m_GreatWorkTypeHash = GameCore::Utilities::MakeHash(greatWorkType);
    } else {
        m_GreatWorkType.Empty();
        m_GreatWorkTypeHash = 0;
    }
}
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
