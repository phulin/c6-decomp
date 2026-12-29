#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerValidUnitBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerValidUnitBuild.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2352300
const char * AdjustPlayerValidUnitBuild::GetTypeName() { return "EFFECT_ADJUST_PLAYER_VALID_UNIT_BUILD"; }

// Linux XP2 RVA 0x2352310
void AdjustPlayerValidUnitBuild::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2352390
bool AdjustPlayerValidUnitBuild::Apply(GameEffects::PlayerReference object) {
    object->EditUnits().ChangeFreePass(m_Unit);
    return true;
}

// Linux XP2 RVA 0x23523b0
bool AdjustPlayerValidUnitBuild::Remove(GameEffects::PlayerReference object) {
    object->EditUnits().RemoveFreePass(m_Unit);
    return true;
}

// Linux XP2 RVA 0x2352320
bool AdjustPlayerValidUnitBuild::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Unit = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild>> autoregAdjustPlayerValidUnitBuild;
}
