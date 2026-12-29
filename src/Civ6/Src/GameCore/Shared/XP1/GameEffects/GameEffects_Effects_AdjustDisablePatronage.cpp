#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustDisablePatronage.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisablePatronage>> autoregAdjustDisablePatronage;
}
