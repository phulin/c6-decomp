#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Continent.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Continent::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Continent::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Continent::GetTypeHash() const {
    return m_ContinentTypeHash;
}
namespace GameCore::Definition {
inline void Continent::SetContinentType(const char * continentType) {
    if (continentType) {
        m_ContinentType = continentType;
        m_ContinentTypeHash = GameCore::Utilities::MakeHash(continentType);
    } else {
        m_ContinentType.Empty();
        m_ContinentTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Continent::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Continent::GetTypeName() const {
    return m_ContinentType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Continent::GetContinentType() const { return m_ContinentType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Continent::GetDescription() const { return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
}
