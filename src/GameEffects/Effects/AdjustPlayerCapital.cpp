#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerCapital.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerCapital.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d3180
const char * AdjustPlayerCapital::GetTypeName() { return "EFFECT_ADJUST_PLAYER_CAPITAL"; }

// Linux XP2 RVA 0x23d3190
void AdjustPlayerCapital::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d31a0
bool AdjustPlayerCapital::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_MoveCapitalDistrict = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_MoveCapitalProject = GameCore::ProjectTypes(
        args.GetDefinitionIndex("ProjectType", GameCore::Definitions::GetProjectDefinitions(), UINT32_MAX));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerCapital.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCapital>> autoregAdjustPlayerCapital;
}
