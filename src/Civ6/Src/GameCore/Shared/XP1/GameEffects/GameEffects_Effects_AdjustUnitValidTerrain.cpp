#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitValidTerrain.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitValidTerrain.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9cd0
const char * AdjustUnitValidTerrain::GetTypeName() { return "EFFECT_ADJUST_UNIT_VALID_TERRAIN"; }

// Linux XP2 RVA 0x23a9d70
bool AdjustUnitValidTerrain::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Terrain = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));
    m_Valid = args.GetBooleanValue("Valid", false);
    return m_Terrain != GameCore::TerrainTypes(-1);
}

// Linux XP2 RVA 0x23a9ce0
void AdjustUnitValidTerrain::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Description("Adjusts whether a unit can move into that terraintype.");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Argument("TerrainType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_TERRAIN")
        .IsRequired();
    info.Argument("Valid")
        .Description("Whether or not the terrain type is valid to move into.")
        .ArgumentType("bool")
        .DefaultValue("False");
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitValidTerrain>> autoregAdjustUnitValidTerrain;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9e10
bool AdjustUnitValidTerrain::Apply(GameEffects::UnitReference object) {
    if (m_Valid) object->RemoveInvalidTerrain(m_Terrain);
    else object->SetInvalidTerrain(m_Terrain);
    return true;
}

// Linux XP2 RVA 0x23a9e30
bool AdjustUnitValidTerrain::Remove(GameEffects::UnitReference object) {
    if (object->GetInvalidTerrain(m_Terrain)) object->RemoveInvalidTerrain(m_Terrain);
    else object->SetInvalidTerrain(m_Terrain);
    return true;
}

} // namespace GameEffects::Effects
