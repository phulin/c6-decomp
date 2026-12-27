#include "GameEffects/Effects/AdjustCityReligionOnCapture.hpp"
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
#include "au/GameEffects/Effects/AdjustCityReligionOnCapture.cpp.h"

// Linux XP2 RVA 0x2347b20
bool GameEffects::Effects::AdjustCityReligionOnCapture::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2347a60
const char * AdjustCityReligionOnCapture::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_ON_CAPTURE"; }

// Linux XP2 RVA 0x2347a70
void AdjustCityReligionOnCapture::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2347a80
bool AdjustCityReligionOnCapture::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bReligionCapture = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x2347b10
bool AdjustCityReligionOnCapture::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityReligionOnCapture.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture>> autoregAdjustCityReligionOnCapture;
}
