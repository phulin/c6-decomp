#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaSimonBolivar.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaSimonBolivar.cpp.h"

// Linux XP2 RVA 0x23d9db0
bool GameEffects::Effects::DiplomacyAgendaSimonBolivar::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d9a00
const char * DiplomacyAgendaSimonBolivar::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_SIMON_BOLIVAR"; }

// Linux XP2 RVA 0x23d9a10
void DiplomacyAgendaSimonBolivar::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d9ba0
bool DiplomacyAgendaSimonBolivar::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        int mainPlayerNumPromotedUnits = 0;
        for (const auto & unit : GetOwner()->GetUnits()) {
            if (unit.GetExperience().GetLevel() > 1) ++mainPlayerNumPromotedUnits;
        }
        if (mainPlayerNumPromotedUnits >= m_MinPromotedUnits) {
            int otherPlayerNumPromotedUnits = 0;
            for (const auto & unit : object->GetUnits()) {
                if (unit.GetExperience().GetLevel() > 1) ++otherPlayerNumPromotedUnits;
            }
            const int percentageDiffPerStep = (m_PercentageDiffPerStep * mainPlayerNumPromotedUnits).Round();
            if (percentageDiffPerStep > 0) {
                const int unitDelta = otherPlayerNumPromotedUnits - mainPlayerNumPromotedUnits;
                int numSteps = std::max(
                    unitDelta / percentageDiffPerStep, -static_cast<int>(m_NumSteps));
                if (numSteps > static_cast<int>(m_NumSteps)) numSteps = static_cast<int>(m_NumSteps);
                diploAdjustment = numSteps * m_ScorePerStep;
            }
        }
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23d9da0
bool DiplomacyAgendaSimonBolivar::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2438890
const char * DiplomacyAgendaSimonBolivar::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_SIMON_BOLIVAR";
}

// Linux XP2 RVA 0x23d9a20
bool DiplomacyAgendaSimonBolivar::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_MinPromotedUnits = args.GetNumericValue("MinPromotedUnits", 5).AsInt();
    m_PercentageDiffPerStep = args.GetNumericValue("PercentageDifferencePerStep", 10).AsInt() * 0.01f;
    m_NumSteps = args.GetNumericValue("NumSteps", 4).AsInt();
    m_ScorePerStep = args.GetNumericValue("ScorePerStep", 3).AsInt();
    return true;
}


// Linux XP2 RVA 0x23d9dc0
void DiplomacyAgendaSimonBolivar::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaSimonBolivar.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaSimonBolivar>> autoregDiplomacyAgendaSimonBolivar;
}
