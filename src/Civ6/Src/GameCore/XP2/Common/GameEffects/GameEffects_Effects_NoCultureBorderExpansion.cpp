#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_NoCultureBorderExpansion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_AllPlotYields.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/NoCultureBorderExpansion.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dd460
const char * NoCultureBorderExpansion::GetTypeName() { return "EFFECT_ADJUST_CITY_NO_CULTURE_BORDER_EXPANSION"; }

// Linux XP2 RVA 0x23dd470
void NoCultureBorderExpansion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dd480
bool NoCultureBorderExpansion::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    return true;
}

// Linux XP2 RVA 0x23dd4a0
bool NoCultureBorderExpansion::Apply(GameEffects::CityReference object) {
    object->EditCulture().SetNoCultureBorderExpansion(true);
    return true;
}

// Linux XP2 RVA 0x23dd4c0
bool NoCultureBorderExpansion::Remove(GameEffects::CityReference object) {
    object->EditCulture().SetNoCultureBorderExpansion(false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion>> autoregNoCultureBorderExpansion;
}
