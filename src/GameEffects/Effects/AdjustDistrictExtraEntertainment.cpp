#include "FixedPointT.inl"
#include "GameCore/District/Instance.hpp"
#include "GameEffects/Effects/AdjustDistrictExtraEntertainment.hpp"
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
#include "au/GameEffects/Effects/AdjustDistrictExtraEntertainment.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234a3c0
const char * AdjustDistrictExtraEntertainment::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_EXTRA_ENTERTAINMENT"; }

// Linux XP2 RVA 0x234a3d0
void AdjustDistrictExtraEntertainment::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234a3e0
bool AdjustDistrictExtraEntertainment::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234a460
bool AdjustDistrictExtraEntertainment::Apply(GameEffects::DistrictReference object) {
    object->ChangeExtraEntertainment(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a480
bool AdjustDistrictExtraEntertainment::Remove(GameEffects::DistrictReference object) {
    object->ChangeExtraEntertainment(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictExtraEntertainment.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictExtraEntertainment>> autoregAdjustDistrictExtraEntertainment;
}
