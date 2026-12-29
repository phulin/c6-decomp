#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_GovernorAdjustCityTokensGranted.h"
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
#include "au/GameEffects/Effects/GovernorAdjustCityTokensGranted.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23adae0
const char * GovernorAdjustCityTokensGranted::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_TOKENS_GRANTED"; }

// Linux XP2 RVA 0x23adaf0
void GovernorAdjustCityTokensGranted::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23adb00
bool GovernorAdjustCityTokensGranted::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    iNumTokens = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23adb80
bool GovernorAdjustCityTokensGranted::Apply(GameEffects::GovernorReference object) {
    auto * assignedCity = object->EditAssignedCity();
    if (assignedCity) {
        auto & player = GameCore::Player::Manager::GetInstance().GetPlayer(assignedCity->GetOwner());
        auto & influence = player.EditInfluence();
        if (influence.CanReceiveInfluenceFrom(object->GetOwner()))
            influence.ChangeVirtualTokensReceived(object->GetOwner(), iNumTokens);
    }
    return true;
}

// Linux XP2 RVA 0x23adc00
bool GovernorAdjustCityTokensGranted::Remove(GameEffects::GovernorReference object) {
    auto * assignedCity = object->EditAssignedCity();
    if (assignedCity) {
        auto & player = GameCore::Player::Manager::GetInstance().GetPlayer(assignedCity->GetOwner());
        auto & influence = player.EditInfluence();
        if (influence.CanReceiveInfluenceFrom(object->GetOwner()))
            influence.ChangeVirtualTokensReceived(object->GetOwner(), -iNumTokens);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityTokensGranted>> autoregGovernorAdjustCityTokensGranted;
}
