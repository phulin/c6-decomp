#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Direction.auto.inl"

namespace GameCore::Map::Hexspace {

int Direction::ms_iHexDirectionX[6] = {0, 1, 1, 0, -1, -1};
int Direction::ms_iHexDirectionY[6] = {1, 0, -1, -1, 0, 1};
DirectionTypes Direction::ms_eTurnRightDirection[6] = {
    static_cast<DirectionTypes>(1), static_cast<DirectionTypes>(2), static_cast<DirectionTypes>(3),
    static_cast<DirectionTypes>(4), static_cast<DirectionTypes>(5), static_cast<DirectionTypes>(0)};
DirectionTypes Direction::ms_eTurnLeftDirection[6] = {
    static_cast<DirectionTypes>(5), static_cast<DirectionTypes>(0), static_cast<DirectionTypes>(1),
    static_cast<DirectionTypes>(2), static_cast<DirectionTypes>(3), static_cast<DirectionTypes>(4)};

} // namespace GameCore::Map::Hexspace

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"

namespace GameCore::Map {

// XP2's terrain class lookup table is process-global and initialized with the
// terrain definitions before map plots ask for their class.
static eastl::vector<GameCore::TerrainClassTypes, eastl::allocator> ms_aTerrainTypeToTerrainClassType;

// Linux XP2 RVA 0x2a4f620
GameCore::TerrainClassTypes GetTerrainClassType(GameCore::TerrainTypes eType) {
    const uint uiIndex = static_cast<uint>(eType);
    if (uiIndex < ms_aTerrainTypeToTerrainClassType.size())
        return ms_aTerrainTypeToTerrainClassType[uiIndex];
    return static_cast<GameCore::TerrainClassTypes>(-1);
}

// Linux XP2 RVA 0x2a4f650
void InitializeUtilities() {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>& kTerrainTypesDef =
        GameCore::Definitions::GetTerrainDefinitions();
    ms_aTerrainTypeToTerrainClassType.resize(kTerrainTypesDef.size());
    for (uint uiIndex = 0; uiIndex < ms_aTerrainTypeToTerrainClassType.size(); ++uiIndex) {
        const GameCore::Definition::Terrain* pTerrainDef = kTerrainTypesDef.At(uiIndex);
        const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>& kClassDefs =
            pTerrainDef->GetTerrainClasses();
        const uint uiClassDefCount = kClassDefs.GetCount();
        if (uiClassDefCount == true) {
            const GameCore::Definition::TerrainClass* const pClassDef = kClassDefs.At(0);
            ms_aTerrainTypeToTerrainClassType[uiIndex] = GameCore::Types::GetIndex(
                static_cast<GameCore::TerrainClassTypes>(pClassDef->GetTypeHash()));
        }
    }
}

} // namespace GameCore::Map

#include "Reconstruction/auto/GameCore/Map/Functions.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4f700
void UninitializeUtilities() {}

} // namespace GameCore::Map
