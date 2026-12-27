#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyThirdPartyWarmonger.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyThirdPartyWarmonger.cpp.h"

// Linux XP2 RVA 0x23dc6b0
bool GameEffects::Effects::DiplomacyThirdPartyWarmonger::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dc550
bool DiplomacyThirdPartyWarmonger::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const int againstMe = GetTotalGrievancesAgainst(GetOwner()->GetID(), object->GetID());
    const int againstThem = GetTotalGrievancesAgainst(object->GetID(), GetOwner()->GetID());
    int value = 0;
    if (againstMe < againstThem) {
        value = (againstMe - againstThem) * m_PercentOfGrievanceDelta / 100;
        if (value < m_LowerLimit)
            value = m_LowerLimit;
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23dc600
int DiplomacyThirdPartyWarmonger::GetTotalGrievancesAgainst(GameCore::PlayerTypes target,
                                                              GameCore::PlayerTypes skippedPlayer) {
    int grievances = 0;
    const auto & aliveMajors = GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMajors();
    auto player = aliveMajors.begin();
    const auto end = aliveMajors.end();
    for (; player != end; ++player) {
        if ((*player)->GetID() != target && (*player)->GetID() != skippedPlayer)
            grievances += (*player)->GetDiplomacy().GetGrievancesFromPlayer(target);
    }
    return grievances < 0 ? 0 : grievances;
}

// Linux XP2 RVA 0x23dc6a0
bool DiplomacyThirdPartyWarmonger::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23dc460
const char * DiplomacyThirdPartyWarmonger::GetTypeName() { return "EFFECT_DIPLOMACY_THIRD_PARTY_WARMONGER"; }

// Linux XP2 RVA 0x23dc470
void DiplomacyThirdPartyWarmonger::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2438ad0
const char * DiplomacyThirdPartyWarmonger::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_THIRD_PARTY_WARMONGER";
}

// Linux XP2 RVA 0x23dc480
bool DiplomacyThirdPartyWarmonger::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_LowerLimit = args.GetNumericValue("LowerLimit", -40).AsInt();
    m_PercentOfGrievanceDelta = args.GetNumericValue("PercentOfGrievancesDelta", 30).AsInt();
    return true;
}


// Linux XP2 RVA 0x23dc6c0
void DiplomacyThirdPartyWarmonger::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects
