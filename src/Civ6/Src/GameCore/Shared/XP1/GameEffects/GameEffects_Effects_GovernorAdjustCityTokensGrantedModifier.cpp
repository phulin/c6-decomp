#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_GovernorAdjustCityTokensGrantedModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "au/GameEffects/Effects/GovernorAdjustCityTokensGrantedModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23adc80
const char * GovernorAdjustCityTokensGrantedModifier::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_TOKENS_GRANTED_MODIFIER"; }

// Linux XP2 RVA 0x23adc90
void GovernorAdjustCityTokensGrantedModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23adca0
bool GovernorAdjustCityTokensGrantedModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    iPercentageModifier = args.GetNumericValue("Percent", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23add20
bool GovernorAdjustCityTokensGrantedModifier::Apply(GameEffects::GovernorReference object) {
    auto * assignedCity = object->EditAssignedCity();
    if (assignedCity) {
        auto & player = GameCore::Player::Manager::GetInstance().GetPlayer(assignedCity->GetOwner());
        auto & influence = player.EditInfluence();
        if (influence.CanReceiveInfluenceFrom(object->GetOwner())) {
            influence.ChangeTokensReceivedModifier(object->GetOwner(), iPercentageModifier);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23adda0
bool GovernorAdjustCityTokensGrantedModifier::Remove(GameEffects::GovernorReference object) {
    auto * assignedCity = object->EditAssignedCity();
    if (assignedCity) {
        auto & player = GameCore::Player::Manager::GetInstance().GetPlayer(assignedCity->GetOwner());
        auto & influence = player.EditInfluence();
        if (influence.CanReceiveInfluenceFrom(object->GetOwner())) {
            influence.ChangeTokensReceivedModifier(object->GetOwner(), 0 - iPercentageModifier);
        }
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>> autoregGovernorAdjustCityTokensGrantedModifier;
}
