#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustDistrictWithinOneHexEspionageDefenseBonus.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustDistrictWithinOneHexEspionageDefenseBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234add0
const char * AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_WITHIN_ONE_HEX_ESPIONAGE_DEFENSE_BONUS"; }

// Linux XP2 RVA 0x234ade0
void AdjustDistrictWithinOneHexEspionageDefenseBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234adf0
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234ae70
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Apply(GameEffects::DistrictReference object) {
    object->ChangeWithinOneHexEspionageDefenseBonus(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x234ae90
bool AdjustDistrictWithinOneHexEspionageDefenseBonus::Remove(GameEffects::DistrictReference object) {
    object->ChangeWithinOneHexEspionageDefenseBonus(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictWithinOneHexEspionageDefenseBonus>> autoregAdjustDistrictWithinOneHexEspionageDefenseBonus;
}
