#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/BecomeCitySuzerain.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/BecomeCitySuzerain.cpp.h"

// Linux XP2 RVA 0x235e8a0
bool GameEffects::Effects::BecomeCitySuzerain::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235e720
const char * BecomeCitySuzerain::GetTypeName() { return "EFFECT_BECOME_CITY_SUZERAIN"; }

// Linux XP2 RVA 0x235e730
void BecomeCitySuzerain::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235e740
bool BecomeCitySuzerain::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bRemoveOthers = args.GetBooleanValue("RemoveOthers", false);
    return true;
}

// Linux XP2 RVA 0x235e7a0
bool BecomeCitySuzerain::Apply(GameEffects::UnitReference object) {
    if (!object || !object->GetPlot()) return false;

    auto & owner = GameCore::Player::Manager::GetInstance().EditPlayer(object->GetOwner());
    auto & cityState = GameCore::Player::Manager::GetInstance().EditPlayer(object->GetPlot()->GetOwner());
    if (!cityState.IsValid() || !owner.IsValid()) return false;
    if (!cityState.IsMinor() || !owner.IsMajor()) return false;

    cityState.EditInfluence().GrantPlayerSuzerainship(object->GetOwner());
    if (m_bRemoveOthers) cityState.EditInfluence().RemoveNonSuzerainTokens();
    return true;
}

// Linux XP2 RVA 0x235e890
bool BecomeCitySuzerain::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/BecomeCitySuzerain.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain>> autoregBecomeCitySuzerain;
}
