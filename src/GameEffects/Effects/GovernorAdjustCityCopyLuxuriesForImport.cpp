#include "GameEffects/Effects/GovernorAdjustCityCopyLuxuriesForImport.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"
#include "au/GameEffects/Effects/GovernorAdjustCityCopyLuxuriesForImport.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ad9d0
const char * GovernorAdjustCityCopyLuxuriesForImport::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_COPY_LUXURIES_FOR_IMPORT"; }

// Linux XP2 RVA 0x23ad9e0
void GovernorAdjustCityCopyLuxuriesForImport::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ad9f0
bool GovernorAdjustCityCopyLuxuriesForImport::Initialize(const GameEffects::EffectParameters &) {
    return true;
}

// Linux XP2 RVA 0x23ada00
bool GovernorAdjustCityCopyLuxuriesForImport::Apply(GameEffects::GovernorReference object) {
    auto * assignedCity = object->EditAssignedCity();
    if (assignedCity) {
        auto & player = GameCore::Player::Manager::GetInstance().GetPlayer(assignedCity->GetOwner());
        auto & influence = player.EditInfluence();
        if (influence.CanReceiveInfluenceFrom(object->GetOwner())) {
            influence.IncrementCopyLuxuriesCount(object->GetOwner());
        }
    }
    return true;
}

// Linux XP2 RVA 0x23ada70
bool GovernorAdjustCityCopyLuxuriesForImport::Remove(GameEffects::GovernorReference object) {
    auto * assignedCity = object->EditAssignedCity();
    if (assignedCity) {
        auto & player = GameCore::Player::Manager::GetInstance().GetPlayer(assignedCity->GetOwner());
        auto & influence = player.EditInfluence();
        if (influence.CanReceiveInfluenceFrom(object->GetOwner())) {
            influence.DecrementCopyLuxuriesCount(object->GetOwner());
        }
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GovernorAdjustCityCopyLuxuriesForImport.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>> autoregGovernorAdjustCityCopyLuxuriesForImport;
}
