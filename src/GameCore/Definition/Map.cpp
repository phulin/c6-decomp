#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Map.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Map.cpp.h"



















































namespace GameCore::Definition {

// Linux XP2 RVA 0x2201e50
void Map::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x2201eb0
void Map::SetMapSizeType(const char * mapSizeType) {
    if (mapSizeType) {
        m_MapSizeType = mapSizeType;
        m_MapSizeTypeHash = GameCore::Utilities::MakeHash(mapSizeType);
    } else {
        m_MapSizeType.Empty();
        m_MapSizeTypeHash = 0;
    }
}

















} // namespace GameCore::Definition
