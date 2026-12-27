#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/Effects/AdjustTourismBombValueImprovement.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustTourismBombValueImprovement.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d74d0
const char * AdjustTourismBombValueImprovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_IMPROVEMENT"; }

// Linux XP2 RVA 0x23d74e0
void AdjustTourismBombValueImprovement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d74f0
bool AdjustTourismBombValueImprovement::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eImprovementType = GameCore::ImprovementTypes(args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), -1));
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d75b0
bool AdjustTourismBombValueImprovement::Apply(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedTourismBombValueImprovement(m_eImprovementType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d75d0
bool AdjustTourismBombValueImprovement::Remove(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedTourismBombValueImprovement(m_eImprovementType, static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustTourismBombValueImprovement.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombValueImprovement>> autoregAdjustTourismBombValueImprovement;
}
