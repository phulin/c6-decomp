#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCitySettlerConsumePop.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCitySettlerConsumePop.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3a80
const char * AdjustCitySettlerConsumePop::GetTypeName() { return "EFFECT_ADJUST_CITY_SETTLER_CONSUME_POP"; }

// Linux XP2 RVA 0x23a3a90
void AdjustCitySettlerConsumePop::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a3aa0
bool AdjustCitySettlerConsumePop::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    b_Consume = args.GetBooleanValue("Enabled", false);
    return true;
}

// Linux XP2 RVA 0x23a3b00
bool AdjustCitySettlerConsumePop::Apply(GameEffects::CityReference object) {
    object->SetSettlerConsumePop(b_Consume);
    return true;
}

// Linux XP2 RVA 0x23a3b20
bool AdjustCitySettlerConsumePop::Remove(GameEffects::CityReference object) {
    object->SetSettlerConsumePop(!b_Consume);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySettlerConsumePop>> autoregAdjustCitySettlerConsumePop;
}
