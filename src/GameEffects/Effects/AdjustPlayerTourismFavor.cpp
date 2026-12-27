#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerTourismFavor.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerTourismFavor.cpp.h"

// Linux XP2 RVA 0x23d5640
bool GameEffects::Effects::AdjustPlayerTourismFavor::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d5510
const char * AdjustPlayerTourismFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TOURISM_FAVOR"; }

// Linux XP2 RVA 0x23d5520
void AdjustPlayerTourismFavor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d5530
bool AdjustPlayerTourismFavor::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iTourism = args.GetNumericValue("Tourism", 0).AsInt();
    m_iFavor = args.GetNumericValue("Favor", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d5600
bool AdjustPlayerTourismFavor::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().AddTourismIntoFavor(m_iTourism, m_iFavor);
    return true;
}

// Linux XP2 RVA 0x23d5620
bool AdjustPlayerTourismFavor::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().RemoveTourismIntoFavor(m_iTourism, m_iFavor);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerTourismFavor.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTourismFavor>> autoregAdjustPlayerTourismFavor;
}
