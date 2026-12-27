#include "FixedPointT.inl"
#include "GameCore/City/Growth.hpp"
#include "GameEffects/Effects/AdjustWaterHousing.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.inl"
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
#include "au/GameEffects/Effects/AdjustWaterHousing.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235c620
const char * AdjustWaterHousing::GetTypeName() { return "EFFECT_ADJUST_WATER_HOUSING"; }

// Linux XP2 RVA 0x235c630
void AdjustWaterHousing::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235c640
bool AdjustWaterHousing::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235c6c0
bool AdjustWaterHousing::Apply(GameEffects::CityReference object) {
    object->EditGrowth().ChangeHousingFromWaterModifer(m_Amount);
    return true;
}

// Linux XP2 RVA 0x235c6e0
bool AdjustWaterHousing::Remove(GameEffects::CityReference object) {
    object->EditGrowth().ChangeHousingFromWaterModifer(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustWaterHousing.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWaterHousing>> autoregAdjustWaterHousing;
}
