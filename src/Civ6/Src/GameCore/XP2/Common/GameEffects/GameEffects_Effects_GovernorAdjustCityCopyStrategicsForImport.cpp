#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_GovernorAdjustCityCopyStrategicsForImport.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "au/GameEffects/Effects/GovernorAdjustCityCopyStrategicsForImport.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dca40
const char * GovernorAdjustCityCopyStrategicsForImport::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_COPY_STRATEGICS_FOR_IMPORT"; }

// Linux XP2 RVA 0x23dca50
void GovernorAdjustCityCopyStrategicsForImport::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dca60
bool GovernorAdjustCityCopyStrategicsForImport::Initialize(const GameEffects::EffectParameters &) {
    return true;
}

// Linux XP2 RVA 0x23dca70
bool GovernorAdjustCityCopyStrategicsForImport::Apply(GameEffects::GovernorReference object) {
    auto * assignedCity = object->EditAssignedCity();
    if (assignedCity) {
        auto & influence = GameCore::Player::Manager::Edit().EditPlayer(assignedCity->GetOwner()).EditInfluence();
        if (influence.CanReceiveInfluenceFrom(object->GetOwner()))
            influence.IncrementCopyStrategicsCount(object->GetOwner());
    }
    return true;
}

// Linux XP2 RVA 0x23dcae0
bool GovernorAdjustCityCopyStrategicsForImport::Remove(GameEffects::GovernorReference object) {
    auto * assignedCity = object->EditAssignedCity();
    if (assignedCity) {
        auto & influence = GameCore::Player::Manager::Edit().EditPlayer(assignedCity->GetOwner()).EditInfluence();
        if (influence.CanReceiveInfluenceFrom(object->GetOwner()))
            influence.DecrementCopyStrategicsCount(object->GetOwner());
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>> autoregGovernorAdjustCityCopyStrategicsForImport;
}
