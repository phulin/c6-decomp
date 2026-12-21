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
    GameCore::Player::Congress *congress;
    int amount;
    if (m_Owner->TryQueryInterface<GameEffects::IEmergencyInterface>()) {
        const int percent = 100 + GameCore::Player::Congress::Get(object->GetID()).GetEmergencyMemberFavorModifier();
        amount = m_iAmount * percent / 100;
        congress = &GameCore::Player::Congress::Edit(object->GetID());
    } else {
        congress = &GameCore::Player::Congress::Edit(object->GetID());
        amount = m_iAmount;
    }
    congress->ChangeDiplomaticFavor(amount, GameCore::FavorChangeReason::UNKNOWN);
    return true;
}

// Linux XP2 RVA 0x23cc970
bool AddFavor::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects
