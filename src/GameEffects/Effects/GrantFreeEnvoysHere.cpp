#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/GrantFreeEnvoysHere.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantFreeEnvoysHere.cpp.h"

// Linux XP2 RVA 0x236ab30
bool GameEffects::Effects::GrantFreeEnvoysHere::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236a990
const char * GrantFreeEnvoysHere::GetTypeName() { return "EFFECT_GRANT_FREE_ENVOYS_HERE"; }

// Linux XP2 RVA 0x236a9a0
void GrantFreeEnvoysHere::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236a9b0
bool GrantFreeEnvoysHere::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236aa30
bool GrantFreeEnvoysHere::Apply(GameEffects::UnitReference object) {
    if (!object || !object->GetPlot()) return false;

    auto & owner = GameCore::Player::Manager::GetInstance().EditPlayer(object->GetOwner());
    auto & cityState = GameCore::Player::Manager::GetInstance().EditPlayer(object->GetPlot()->GetOwner());
    if (!cityState.IsValid() || !owner.IsValid()) return false;
    if (!cityState.IsMinor() || !owner.IsMajor()) return false;

    for (int i = 0; i < m_Amount; ++i) {
        owner.EditInfluence().GiveFreeTokenToPlayer(cityState.GetID());
    }
    return true;
}

// Linux XP2 RVA 0x236ab20
bool GrantFreeEnvoysHere::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantFreeEnvoysHere.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeEnvoysHere>> autoregGrantFreeEnvoysHere;
}
