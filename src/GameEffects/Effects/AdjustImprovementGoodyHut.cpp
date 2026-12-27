#include "GameEffects/Effects/AdjustImprovementGoodyHut.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustImprovementGoodyHut.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234d620
const char * AdjustImprovementGoodyHut::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_GOODY_HUT"; }

// Linux XP2 RVA 0x234d630
void AdjustImprovementGoodyHut::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234d640
bool AdjustImprovementGoodyHut::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Improvement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    m_GoodyHutImprovement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("GoodyHutImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x234d6f0
bool AdjustImprovementGoodyHut::Apply(GameEffects::PlayerReference object) {
    object->SetModifiedGoody(m_Improvement, m_GoodyHutImprovement);
    return true;
}

// Linux XP2 RVA 0x234d710
bool AdjustImprovementGoodyHut::Remove(GameEffects::PlayerReference object) {
    object->RemoveModifiedGoody(m_Improvement);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustImprovementGoodyHut.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut>> autoregAdjustImprovementGoodyHut;
}
