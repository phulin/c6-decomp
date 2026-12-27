#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaPerpetuallyOnGuard.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaPerpetuallyOnGuard.cpp.h"

// Linux XP2 RVA 0x2364910
bool GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23646e0
const char * DiplomacyAgendaPerpetuallyOnGuard::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_PERPETUALLY_ON_GUARD"; }

// Linux XP2 RVA 0x23646f0
void DiplomacyAgendaPerpetuallyOnGuard::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2364900
bool DiplomacyAgendaPerpetuallyOnGuard::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2433f70
const char * DiplomacyAgendaPerpetuallyOnGuard::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_DIPLO_MODIFIER_ON_GUARD_OCCUPY";
}

// Linux XP2 RVA 0x2364700
bool DiplomacyAgendaPerpetuallyOnGuard::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_PenaltyPerOccupiedCity = args.GetNumericValue("PenaltyPerOccupiedCity", -2).AsFloat();
    return true;
}

// Linux XP2 RVA 0x2364790
bool DiplomacyAgendaPerpetuallyOnGuard::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        int iNumCurrentlyOccupied = 0;
        for (const GameCore::City::Instance & kCity : object->GetCities()) {
            if (!kCity.IsOccupied(true)) continue;

            const GameCore::PlayerTypes eOccupiedFrom = kCity.GetOwnerBeforeOccupation();
            GameCore::Player::Diplomacy & kMyDiplomacy = GetOwner()->EditDiplomacy();
            if (kMyDiplomacy.IsAtWarWith(eOccupiedFrom)) continue;
            if (kMyDiplomacy.HasDenounced(eOccupiedFrom)) continue;
            if (!GameCore::Context::Globals::GetPlayer(eOccupiedFrom)
                     .GetDiplomacy().HasDenounced(GetOwner()->GetID())) {
                ++iNumCurrentlyOccupied;
            }
        }
        diploAdjustment = iNumCurrentlyOccupied * m_PenaltyPerOccupiedCity;
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}


// Linux XP2 RVA 0x2364920
void DiplomacyAgendaPerpetuallyOnGuard::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaPerpetuallyOnGuard.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>> autoregDiplomacyAgendaPerpetuallyOnGuard;
}
