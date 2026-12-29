#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustDisableSettling.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_AllPlotYields.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableSettling>> autoregAdjustDisableSettling;
}
