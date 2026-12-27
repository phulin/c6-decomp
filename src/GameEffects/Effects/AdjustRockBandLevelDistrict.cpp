#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/Effects/AdjustRockBandLevelDistrict.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustRockBandLevelDistrict.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d6660
const char * AdjustRockBandLevelDistrict::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_LEVEL_DISTRICT"; }

// Linux XP2 RVA 0x23d6670
void AdjustRockBandLevelDistrict::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d6680
bool AdjustRockBandLevelDistrict::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eDistrictType = GameCore::DistrictTypes(args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d6740
bool AdjustRockBandLevelDistrict::Apply(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedRockbandLevelDistrict(m_eDistrictType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d6760
bool AdjustRockBandLevelDistrict::Remove(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedRockbandLevelDistrict(m_eDistrictType, static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustRockBandLevelDistrict.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict>> autoregAdjustRockBandLevelDistrict;
}
