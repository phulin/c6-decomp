#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameEffects/Effects/AdjustDisablePatronage.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDisablePatronage.cpp.h"

// Linux XP2 RVA 0x23a4920
bool GameEffects::Effects::AdjustDisablePatronage::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a4810
const char * AdjustDisablePatronage::GetTypeName() { return "EFFECT_ADJUST_DISABLE_PATRONAGE"; }

// Linux XP2 RVA 0x23a4820
void AdjustDisablePatronage::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a48d0
bool AdjustDisablePatronage::Apply(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().SetNoPatronageWith(m_Yield, m_bDisable);
    return true;
}

// Linux XP2 RVA 0x23a48f0
bool AdjustDisablePatronage::Remove(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().SetNoPatronageWith(m_Yield, !m_bDisable);
    return true;
}

// Linux XP2 RVA 0x23a4830
bool AdjustDisablePatronage::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bDisable = args.GetBooleanValue("Disable", false);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDisablePatronage.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage>> autoregAdjustDisablePatronage;
}
