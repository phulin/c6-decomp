#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustUnitsReligiousStrengthByRelionType.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitsReligiousStrengthByRelionType.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d8740
const char * AdjustUnitsReligiousStrengthByRelionType::GetTypeName() { return "EFFECT_ADJUST_UNITS_RELIGIOUS_STRENGTH_BY_RELIGION_TYPE"; }

// Linux XP2 RVA 0x23d8750
void AdjustUnitsReligiousStrengthByRelionType::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d8760
bool AdjustUnitsReligiousStrengthByRelionType::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_eReligion = static_cast<GameCore::ReligionTypes>(
        args.GetDefinitionIndex("ReligionType", GameCore::Definitions::GetReligionDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d8820
bool AdjustUnitsReligiousStrengthByRelionType::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().ChangeUnitsReligionStrengthByReligion(m_eReligion, m_Amount);
    return false;
}

// Linux XP2 RVA 0x23d8840
bool AdjustUnitsReligiousStrengthByRelionType::Remove(GameEffects::PlayerReference object) {
    object->EditReligion().ChangeUnitsReligionStrengthByReligion(m_eReligion, static_cast<int>(0u - m_Amount));
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitsReligiousStrengthByRelionType.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>> autoregAdjustUnitsReligiousStrengthByRelionType;
}
