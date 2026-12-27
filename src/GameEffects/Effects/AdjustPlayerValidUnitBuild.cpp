#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameEffects/Effects/AdjustPlayerValidUnitBuild.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerValidUnitBuild.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidUnitBuild>> autoregAdjustPlayerValidUnitBuild;
}
