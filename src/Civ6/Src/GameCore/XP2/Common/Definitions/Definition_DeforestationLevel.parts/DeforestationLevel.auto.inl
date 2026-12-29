#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationLevel.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::DeforestationLevel::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DeforestationLevel::SetDeforestationPointsPerTurn(int32 deforestationPointsPerTurn) {
    this->m_DeforestationPointsPerTurn = deforestationPointsPerTurn;
}
inline void GameCore::Definition::DeforestationLevel::SetMaxDeforestationPercent(int32 maxDeforestationPercent) {
    this->m_MaxDeforestationPercent = maxDeforestationPercent;
}
inline void GameCore::Definition::DeforestationLevel::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::DeforestationLevel::GetTypeHash() const {
    return m_DeforestationTypeHash;
}
inline uint32 GameCore::Definition::DeforestationLevel::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline int32 GameCore::Definition::DeforestationLevel::GetMaxDeforestationPercent() const {
    return m_MaxDeforestationPercent;
}
inline int32 GameCore::Definition::DeforestationLevel::GetDeforestationPointsPerTurn() const {
    return m_DeforestationPointsPerTurn;
}
namespace GameCore::Definition {
inline void DeforestationLevel::SetDeforestationType(const char * deforestationType) {
    if (deforestationType) {
        m_DeforestationType = deforestationType;
        m_DeforestationTypeHash = GameCore::Utilities::MakeHash(deforestationType);
    } else {
        m_DeforestationType.Empty();
        m_DeforestationTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void DeforestationLevel::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DeforestationLevel::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DeforestationLevel::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * DeforestationLevel::GetTypeName() const {
    return m_DeforestationType.c_str();
}
}
namespace GameCore::Definition {
inline const char * DeforestationLevel::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
}
