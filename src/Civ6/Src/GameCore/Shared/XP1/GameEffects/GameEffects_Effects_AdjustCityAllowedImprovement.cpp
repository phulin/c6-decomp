#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityAllowedImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityAllowedImprovement.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2740
const char * AdjustCityAllowedImprovement::GetTypeName() { return "EFFECT_ADJUST_CITY_ALLOWED_IMPROVEMENT"; }

// Linux XP2 RVA 0x23a2750
void AdjustCityAllowedImprovement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a2760
bool AdjustCityAllowedImprovement::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eImprovement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23a27d0
bool AdjustCityAllowedImprovement::Apply(GameEffects::CityReference object) {
    object->AddCityAllowedImprovement(m_eImprovement);
    return true;
}

// Linux XP2 RVA 0x23a27f0
bool AdjustCityAllowedImprovement::Remove(GameEffects::CityReference object) {
    object->RemoveCityAllowedImprovement(m_eImprovement);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAllowedImprovement>> autoregAdjustCityAllowedImprovement;
}
