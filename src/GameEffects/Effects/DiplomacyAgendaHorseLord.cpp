#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/DiplomacyAgendaHorseLord.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaHorseLord.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23da8c0
const char * DiplomacyAgendaHorseLord::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_HORSE_LORD"; }

// Linux XP2 RVA 0x23da8d0
void DiplomacyAgendaHorseLord::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dac90
bool DiplomacyAgendaHorseLord::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2438950
const char * DiplomacyAgendaHorseLord::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_HORSE_LORD";
}

// Linux XP2 RVA 0x23da8e0
bool DiplomacyAgendaHorseLord::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_eFirstClass = GameCore::UnitPromotionClassTypes(args.GetDefinitionIndex(
        "PromotionClass1", GameCore::Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    m_eSecondClass = GameCore::UnitPromotionClassTypes(args.GetDefinitionIndex(
        "PromotionClass2", GameCore::Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    m_TopPercentage = args.GetNumericValue("TopPercentage", 70).AsInt() * 0.01f;
    m_BottomPercentage = args.GetNumericValue("BottomPercentage", 30).AsInt() * 0.01f;
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 6).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", -7).AsInt();
    return true;
}

// Linux XP2 RVA 0x23daaf0
bool DiplomacyAgendaHorseLord::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    if (int(m_eFirstClass) == -1) return false;

    int mainPlayerStrength = GetOwner()->GetStats().GetNumUnitsOfPromotionClass(m_eFirstClass);
    if (int(m_eSecondClass) != -1)
        mainPlayerStrength += GetOwner()->GetStats().GetNumUnitsOfPromotionClass(m_eSecondClass);
    if (!mainPlayerStrength) return false;

    int diploAdjustment = 0;
    const bool major = object->IsMajor();
    int thisPlayerStrength = 0;
    if (major) {
        thisPlayerStrength = object->GetStats().GetNumUnitsOfPromotionClass(m_eFirstClass);
        if (int(m_eSecondClass) != -1)
            thisPlayerStrength += object->GetStats().GetNumUnitsOfPromotionClass(m_eSecondClass);
    }
    if (thisPlayerStrength) {
        for (GameCore::Player::Instance * pkPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                int otherPlayerStrength = pkPlayer->GetStats().GetNumUnitsOfPromotionClass(m_eFirstClass);
                if (int(m_eSecondClass) != -1)
                    otherPlayerStrength += pkPlayer->GetStats().GetNumUnitsOfPromotionClass(m_eSecondClass);
            }
        }
        diploAdjustment = m_TopRankingDiploMod;
    } else if (major) {
        diploAdjustment = m_BottomRankingDiploMod;
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaHorseLord.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord>> autoregDiplomacyAgendaHorseLord;
}
