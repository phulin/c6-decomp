#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaLordMines.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaLordMines.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23632e0
const char * DiplomacyAgendaLordMines::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_LORD_OF_MINES"; }

// Linux XP2 RVA 0x2363490
bool DiplomacyAgendaLordMines::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        (void)GetOwner()->GetTreasury().GetLastIncome();
        const GameCore::FixedPoint mainPlayerIncome = object->GetTreasury().GetLastIncome();
        int numActivePlayers = 1;
        int ranking = 1;
        for (const GameCore::Player::Instance * pkPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                ++numActivePlayers;
                const GameCore::FixedPoint otherPlayerIncome = pkPlayer->GetTreasury().GetLastIncome();
                ranking += otherPlayerIncome > mainPlayerIncome;
            }
        }
        if (numActivePlayers > 1) {
            if (ranking <= std::max(1, int((1.0f - m_TopPercentage) * numActivePlayers))) {
                diploAdjustment = m_TopRankingDiploMod;
            } else if (ranking >= (1.0f - m_BottomPercentage) * numActivePlayers) {
                diploAdjustment = m_BottomRankingDiploMod;
            }
        }
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23632f0
void DiplomacyAgendaLordMines::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2363650
bool DiplomacyAgendaLordMines::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433e60
const char * DiplomacyAgendaLordMines::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_LORD_OF_MINES";
}

// Linux XP2 RVA 0x2363300
bool DiplomacyAgendaLordMines::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = args.GetNumericValue("TopPercentage", 65).AsInt() * 0.01f;
    m_BottomPercentage = args.GetNumericValue("BottomPercentage", 30).AsInt() * 0.01f;
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 6).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", -6).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaLordMines.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLordMines>> autoregDiplomacyAgendaLordMines;
}
