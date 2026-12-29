#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerAlwaysFullReligiousTourism.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerAlwaysFullReligiousTourism.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234e0a0
const char * AdjustPlayerAlwaysFullReligiousTourism::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALWAYS_FULL_RELIGIOUS_TOURISM"; }

// Linux XP2 RVA 0x234e0b0
void AdjustPlayerAlwaysFullReligiousTourism::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234e0c0
bool AdjustPlayerAlwaysFullReligiousTourism::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bEnable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x234e120
bool AdjustPlayerAlwaysFullReligiousTourism::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().SetAlwaysFullReligiousTourism(m_bEnable);
    return true;
}

// Linux XP2 RVA 0x234e140
bool AdjustPlayerAlwaysFullReligiousTourism::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().SetAlwaysFullReligiousTourism(!m_bEnable);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>> autoregAdjustPlayerAlwaysFullReligiousTourism;
}
