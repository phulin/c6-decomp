#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
inline void GameCore::Definition::Map_GreatPersonClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Map_GreatPersonClass::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Map_GreatPersonClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Map_GreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
    } else {
        m_GreatPersonClassType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Map_GreatPersonClass::SetMapSizeType(const char * mapSizeType) {
    if (mapSizeType) {
        m_MapSizeType = mapSizeType;
    } else {
        m_MapSizeType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Map_GreatPersonClass::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }
}
namespace GameCore::Definition {
inline void Map_GreatPersonClass::SetMapSizeReference(const GameCore::Definition::Map * mapSizeReference) { m_MapSizeReference = mapSizeReference; }
}
namespace GameCore::Definition {
inline void Map_GreatPersonClass::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::GreatPersonClass * Map_GreatPersonClass::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Map_GreatPersonClass::GetMaxWorldInstances() const {
    return m_MaxWorldInstances;
}
}
namespace GameCore::Definition {
inline void Map_GreatPersonClass::SetMaxWorldInstances(const GameCore::Optional<int> & maxWorldInstances) {
    m_MaxWorldInstances = maxWorldInstances;
}
}
