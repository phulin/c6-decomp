#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_ThirdPartyWarmonger.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_ConvertCity.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_DiplomacyCulturalId.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_Tension.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dc460
const char * DiplomacyThirdPartyWarmonger::GetTypeName() { return "EFFECT_DIPLOMACY_THIRD_PARTY_WARMONGER"; }

// Linux XP2 RVA 0x23dc470
void DiplomacyThirdPartyWarmonger::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dc480
bool DiplomacyThirdPartyWarmonger::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_LowerLimit = args.GetNumericValue("LowerLimit", -40).AsInt();
    m_PercentOfGrievanceDelta = args.GetNumericValue("PercentOfGrievancesDelta", 30).AsInt();
    return true;
}

// Linux XP2 RVA 0x23dc550
bool DiplomacyThirdPartyWarmonger::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int iGrievancesAgainstMe = GetTotalGrievancesAgainst(GetOwner()->GetID(), object->GetID());
    int iGrievancesAgainstThem = GetTotalGrievancesAgainst(object->GetID(), GetOwner()->GetID());

    int iNewScore = 0;
    if (iGrievancesAgainstMe < iGrievancesAgainstThem) {
        iNewScore = (iGrievancesAgainstMe - iGrievancesAgainstThem) * m_PercentOfGrievanceDelta / 100;
        iNewScore = std::max(iNewScore, m_LowerLimit);
    }
    SetModifierValue(iNewScore);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23dc6a0
bool DiplomacyThirdPartyWarmonger::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x23dc6b0
bool GameEffects::Effects::DiplomacyThirdPartyWarmonger::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dc6c0
void DiplomacyThirdPartyWarmonger::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyThirdPartyWarmonger>> autoregDiplomacyThirdPartyWarmonger;

} // namespace

namespace GameEffects::Effects {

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

} // namespace GameEffects::Effects
