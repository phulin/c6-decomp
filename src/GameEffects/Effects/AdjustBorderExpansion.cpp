#include "FixedPointT.inl"
#include "GameCore/City/Culture.hpp"
#include "GameEffects/Effects/AdjustBorderExpansion.hpp"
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
#include "au/GameEffects/Effects/AdjustBorderExpansion.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344dc0
const char * AdjustBorderExpansion::GetTypeName() { return "EFFECT_ADJUST_CITY_CULTURE_BORDER_EXPANSION"; }

// Linux XP2 RVA 0x2344dd0
void AdjustBorderExpansion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2344de0
bool AdjustBorderExpansion::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2344e60
bool AdjustBorderExpansion::Apply(GameEffects::CityReference object) {
    object->EditCulture().ChangeBorderExpansionModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2344e80
bool AdjustBorderExpansion::Remove(GameEffects::CityReference object) {
    object->EditCulture().ChangeBorderExpansionModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustBorderExpansion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBorderExpansion>> autoregAdjustBorderExpansion;
}
