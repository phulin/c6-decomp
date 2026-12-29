#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustIgnoreIdentityPressure.h"
#include "au/GameEffects/Effects/GovernorModifiers.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "au/GameEffects/Effects/AdjustIgnoreIdentityPressure.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d1af0
const char * AdjustIgnoreIdentityPressure::GetTypeName() { return "EFFECT_ADJUST_IGNORE_IDENTITY_PRESSURE"; }

// Linux XP2 RVA 0x23d1b00
void AdjustIgnoreIdentityPressure::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d1b10
bool AdjustIgnoreIdentityPressure::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bIgnoreIdentityPressure = args.GetBooleanValue("Ignore", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustIgnoreIdentityPressure>> autoregAdjustIgnoreIdentityPressure;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d1b70
bool AdjustIgnoreIdentityPressure::Apply(GameEffects::GovernorReference object) {
    if (m_bIgnoreIdentityPressure) object->ChangeIgnoreIdentityPressure(1);
    else object->ChangeIgnoreIdentityPressure(-1);
    return true;
}

// Linux XP2 RVA 0x23d1ba0
bool AdjustIgnoreIdentityPressure::Remove(GameEffects::GovernorReference object) {
    if (m_bIgnoreIdentityPressure) object->ChangeIgnoreIdentityPressure(-1);
    else object->ChangeIgnoreIdentityPressure(1);
    return true;
}

} // namespace GameEffects::Effects
