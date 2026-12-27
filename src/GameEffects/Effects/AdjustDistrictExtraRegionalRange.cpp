#include "FixedPointT.inl"
#include "GameCore/District/Instance.hpp"
#include "GameEffects/Effects/AdjustDistrictExtraRegionalRange.hpp"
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
#include "au/GameEffects/Effects/AdjustDistrictExtraRegionalRange.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234a580
const char * AdjustDistrictExtraRegionalRange::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_RANGE"; }

// Linux XP2 RVA 0x234a590
void AdjustDistrictExtraRegionalRange::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234a5a0
bool AdjustDistrictExtraRegionalRange::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234a620
bool AdjustDistrictExtraRegionalRange::Apply(GameEffects::DistrictReference object) {
    object->ChangeExtraRegionalRange(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a640
bool AdjustDistrictExtraRegionalRange::Remove(GameEffects::DistrictReference object) {
    object->ChangeExtraRegionalRange(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictExtraRegionalRange.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraRegionalRange>> autoregAdjustDistrictExtraRegionalRange;
}
