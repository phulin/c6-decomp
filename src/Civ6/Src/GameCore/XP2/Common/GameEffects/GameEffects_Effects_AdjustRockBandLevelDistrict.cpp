#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustRockBandLevelDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelDistrict>> autoregAdjustRockBandLevelDistrict;
}
