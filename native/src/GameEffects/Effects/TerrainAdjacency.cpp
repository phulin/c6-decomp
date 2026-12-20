#include "GameEffects/Effects/TerrainAdjacency.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23af240
const char * TerrainAdjacency::GetTypeName() { return "EFFECT_TERRAIN_ADJACENCY"; }

// Linux XP2 RVA 0x23af250
void TerrainAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("Description")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("DistrictType")
        .ArgumentType("database")
        .DatabaseKind("KIND_DISTRICT")
        .IsRequired();
    info.Argument("TerrainType")
        .ArgumentType("database")
        .DatabaseKind("KIND_TERRAIN")
        .IsRequired();
    info.Argument("YieldType")
        .ArgumentType("database")
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
}

} // namespace GameEffects::Effects
