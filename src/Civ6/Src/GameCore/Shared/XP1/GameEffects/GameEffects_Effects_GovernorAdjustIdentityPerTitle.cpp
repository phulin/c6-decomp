#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_GovernorAdjustIdentityPerTitle.h"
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
#include "au/GameEffects/Effects/GovernorAdjustIdentityPerTitle.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ade20
const char * GovernorAdjustIdentityPerTitle::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_IDENITITY_PER_TITLE"; }

// Linux XP2 RVA 0x23ade30
void GovernorAdjustIdentityPerTitle::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ade40
bool GovernorAdjustIdentityPerTitle::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    iIdentity = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23adec0
bool GovernorAdjustIdentityPerTitle::Apply(GameEffects::GovernorReference object) {
    object->ChangeIdentityPerTitle(iIdentity);
    return true;
}

// Linux XP2 RVA 0x23adee0
bool GovernorAdjustIdentityPerTitle::Remove(GameEffects::GovernorReference object) {
    object->ChangeIdentityPerTitle(static_cast<int>(0u - iIdentity));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustIdentityPerTitle>> autoregGovernorAdjustIdentityPerTitle;
}
