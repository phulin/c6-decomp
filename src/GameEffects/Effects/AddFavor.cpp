#include "FixedPointT.inl"
#include "GameEffects/Effects/AddFavor.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AddFavor.cpp.h"

// Linux XP2 RVA 0x23cc980
bool GameEffects::Effects::AddFavor::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cc7e0
const char * AddFavor::GetTypeName() { return "EFFECT_ADD_PLAYER_FAVOR"; }

// Linux XP2 RVA 0x23cc7f0
void AddFavor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cc800
bool AddFavor::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_Owner = parameters.Owner;
    return true;
}

// Linux XP2 RVA 0x23cc8d0
bool AddFavor::Apply(GameEffects::PlayerReference object) {
    using GameCore::Player::Congress;
    if (m_Owner->TryQueryInterface<GameEffects::IEmergencyInterface>()) {
        const int newAmount = m_iAmount *
            (100 + Congress::Get(object->GetID()).GetEmergencyMemberFavorModifier()) / 100;
        Congress::Edit(object->GetID()).ChangeDiplomaticFavor(newAmount, GameCore::FavorChangeReason::UNKNOWN);
    } else {
        Congress::Edit(object->GetID()).ChangeDiplomaticFavor(m_iAmount, GameCore::FavorChangeReason::UNKNOWN);
    }
    return true;
}

// Linux XP2 RVA 0x23cc970
bool AddFavor::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AddFavor.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddFavor>> autoregAddFavor;
}
