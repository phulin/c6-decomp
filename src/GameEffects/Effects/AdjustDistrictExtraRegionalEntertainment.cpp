#include "FixedPointT.inl"
#include "GameCore/District/Instance.hpp"
#include "GameEffects/Effects/AdjustDistrictExtraRegionalEntertainment.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDistrictExtraRegionalEntertainment.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234a4a0
const char * AdjustDistrictExtraRegionalEntertainment::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_ENTERTAINMENT"; }

// Linux XP2 RVA 0x234a4b0
void AdjustDistrictExtraRegionalEntertainment::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234a4c0
bool AdjustDistrictExtraRegionalEntertainment::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234a540
bool AdjustDistrictExtraRegionalEntertainment::Apply(GameEffects::DistrictReference object) {
    object->ChangeExtraRegionalEntertainment(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a560
bool AdjustDistrictExtraRegionalEntertainment::Remove(GameEffects::DistrictReference object) {
    object->ChangeExtraRegionalEntertainment(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictExtraRegionalEntertainment.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>> autoregAdjustDistrictExtraRegionalEntertainment;
}
