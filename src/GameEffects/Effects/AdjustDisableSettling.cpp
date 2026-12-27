#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameEffects/Effects/AdjustDisableSettling.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Collections/AllPlotYields.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDisableSettling.cpp.h"

// Linux XP2 RVA 0x23a4a00
bool GameEffects::Effects::AdjustDisableSettling::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a4930
const char * AdjustDisableSettling::GetTypeName() { return "EFFECT_ADJUST_DISABLE_SETTLING"; }

// Linux XP2 RVA 0x23a4940
void AdjustDisableSettling::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a4950
bool AdjustDisableSettling::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bDisable = args.GetBooleanValue("Disabled", false);
    return true;
}

// Linux XP2 RVA 0x23a49b0
bool AdjustDisableSettling::Apply(GameEffects::PlayerReference object) {
    object->EditUnits().SetSettlingDisabled(m_bDisable);
    return true;
}

// Linux XP2 RVA 0x23a49d0
bool AdjustDisableSettling::Remove(GameEffects::PlayerReference object) {
    object->EditUnits().SetSettlingDisabled(!m_bDisable);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDisableSettling.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling>> autoregAdjustDisableSettling;
}
