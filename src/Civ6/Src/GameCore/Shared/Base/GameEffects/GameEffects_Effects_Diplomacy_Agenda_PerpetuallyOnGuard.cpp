#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_PerpetuallyOnGuard.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x2364920
void DiplomacyAgendaPerpetuallyOnGuard::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard>> autoregDiplomacyAgendaPerpetuallyOnGuard;
}
