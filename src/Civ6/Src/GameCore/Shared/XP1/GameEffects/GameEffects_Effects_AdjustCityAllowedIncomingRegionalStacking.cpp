#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityAllowedIncomingRegionalStacking.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityAllowedIncomingRegionalStacking.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2810
const char * AdjustCityAllowedIncomingRegionalStacking::GetTypeName() { return "EFFECT_ADJUST_CITY_ALLOWED_INCOMING_REGIONAL_STACKING"; }

// Linux XP2 RVA 0x23a2820
void AdjustCityAllowedIncomingRegionalStacking::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a2830
bool AdjustCityAllowedIncomingRegionalStacking::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eYield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23a28a0
bool AdjustCityAllowedIncomingRegionalStacking::Apply(GameEffects::CityReference object) {
    object->ChangeAllowIncomingRegionalStackingCount(m_eYield, 1);
    return true;
}

// Linux XP2 RVA 0x23a28c0
bool AdjustCityAllowedIncomingRegionalStacking::Remove(GameEffects::CityReference object) {
    object->ChangeAllowIncomingRegionalStackingCount(m_eYield, -1);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking>> autoregAdjustCityAllowedIncomingRegionalStacking;
}
