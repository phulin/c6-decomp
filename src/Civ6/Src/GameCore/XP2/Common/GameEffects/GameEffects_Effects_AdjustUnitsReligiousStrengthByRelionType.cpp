#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitsReligiousStrengthByRelionType.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType>> autoregAdjustUnitsReligiousStrengthByRelionType;
}
