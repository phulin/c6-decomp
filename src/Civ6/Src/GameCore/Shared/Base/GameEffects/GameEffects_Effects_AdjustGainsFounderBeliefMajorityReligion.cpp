#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustGainsFounderBeliefMajorityReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustGainsFounderBeliefMajorityReligion.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234caa0
const char * AdjustGainsFounderBeliefMajorityReligion::GetTypeName() { return "EFFECT_ADJUST_GAINS_FOUNDER_BELIEF_MAJORITY_RELIGION"; }

// Linux XP2 RVA 0x234cab0
void AdjustGainsFounderBeliefMajorityReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234cac0
bool AdjustGainsFounderBeliefMajorityReligion::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x234cb20
bool AdjustGainsFounderBeliefMajorityReligion::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().SetFounderBeliefOfMajorityReligion(m_Enable);
    return true;
}

// Linux XP2 RVA 0x234cb40
bool AdjustGainsFounderBeliefMajorityReligion::Remove(GameEffects::PlayerReference object) {
    object->EditReligion().SetFounderBeliefOfMajorityReligion(!m_Enable);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>> autoregAdjustGainsFounderBeliefMajorityReligion;
}
