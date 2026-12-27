#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/TerrainClass.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/TerrainClass.cpp.h"











namespace GameCore::Definition {

// Linux XP2 RVA 0x2219e90
void TerrainClass::SetName(const char * name) {
    if (name) {
        m_Name = name;
        m_NameHash = GameCore::Utilities::MakeHash(name);
    } else {
        m_Name.Empty();
        m_NameHash = 0;
    }
}

// Linux XP2 RVA 0x2219ed0
void TerrainClass::SetTerrainClassType(const char * terrainClassType) {
    if (terrainClassType) {
        m_TerrainClassType = terrainClassType;
        m_TerrainClassTypeHash = GameCore::Utilities::MakeHash(terrainClassType);
    } else {
        m_TerrainClassType.Empty();
        m_TerrainClassTypeHash = 0;
    }
}











} // namespace GameCore::Definition
