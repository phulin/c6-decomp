#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::GreatWorkObjectType::GetTypeHash() const {
    return m_GreatWorkObjectTypeHash;
}
inline void GameCore::Definition::GreatWorkObjectType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GreatWorkObjectType::SetValue(int32 value) {
    this->m_Value = value;
}
inline int32 GameCore::Definition::GreatWorkObjectType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GreatWorkObjectType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GreatWorkObjectType::GetGreatWorkObjectTypeHash() const {
    return m_GreatWorkObjectTypeHash;
}
namespace GameCore::Definition {
inline const GameCore::Definition::PseudoYield * GreatWorkObjectType::GetPseudoYieldReference() const { return m_PseudoYieldReference; }
}
namespace GameCore::Definition {
inline const char * GreatWorkObjectType::GetTypeName() const { return m_GreatWorkObjectType.c_str(); }
}
namespace GameCore::Definition {
inline void GreatWorkObjectType::SetGreatWorkObjectType(const char * greatWorkObjectType) {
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
inline void GreatWorkObjectType::SetIconString(const char * iconString) {
    if (iconString) {
        m_IconString = iconString;
    } else {
        m_IconString.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GreatWorkObjectType::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GreatWorkObjectType::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) {
        m_PseudoYieldType = pseudoYieldType;
    } else {
        m_PseudoYieldType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GreatWorkObjectType::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }
}
namespace GameCore::Definition {
inline void GreatWorkObjectType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GreatWorkObjectType::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const char * GreatWorkObjectType::GetIconString() const { return m_IconString.c_str(); }
}
namespace GameCore::Definition {
inline const char * GreatWorkObjectType::GetGreatWorkObjectType() const { return m_GreatWorkObjectType.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline const BuildingReferenceCollection & GreatWorkObjectType::GetBuildingCollection() const {
    return m_BuildingCollection;
}
}
namespace GameCore::Definition {
inline void GreatWorkObjectType::SetBuildingCollection(BuildingReferenceCollection && buildingCollection) {
    m_BuildingCollection = std::move(buildingCollection);
}
}
