#include "GameCore/City/Culture.hpp"
#include "GameEffects/Effects/NoCultureBorderExpansion.hpp"
#include "GameCore/City/Instance.inl"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/NoCultureBorderExpansion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::NoCultureBorderExpansion>> autoregNoCultureBorderExpansion;
}
