#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPreventStructuralDamage.h"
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
#include "au/GameEffects/Effects/AdjustPreventStructuralDamage.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d61d0
const char * AdjustPreventStructuralDamage::GetTypeName() { return "EFFECT_ADJUST_PREVENT_STRUCTURAL_DAMAGE"; }

// Linux XP2 RVA 0x23d61e0
void AdjustPreventStructuralDamage::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d61f0
bool AdjustPreventStructuralDamage::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bPreventStructuralDamage = args.GetBooleanValue("Prevent", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage>> autoregAdjustPreventStructuralDamage;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d6250
bool AdjustPreventStructuralDamage::Apply(GameEffects::GovernorReference object) {
    if (m_bPreventStructuralDamage) object->ChangePreventStructuralDamage(1);
    else object->ChangePreventStructuralDamage(-1);
    return true;
}

// Linux XP2 RVA 0x23d6280
bool AdjustPreventStructuralDamage::Remove(GameEffects::GovernorReference object) {
    if (m_bPreventStructuralDamage) object->ChangePreventStructuralDamage(-1);
    else object->ChangePreventStructuralDamage(1);
    return true;
}

} // namespace GameEffects::Effects
