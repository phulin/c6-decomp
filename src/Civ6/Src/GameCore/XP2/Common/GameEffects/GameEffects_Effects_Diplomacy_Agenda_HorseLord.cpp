#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_Agenda_HorseLord.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23da8c0
const char * DiplomacyAgendaHorseLord::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_HORSE_LORD"; }

// Linux XP2 RVA 0x23da8d0
void DiplomacyAgendaHorseLord::GetTypeInfo(GameEffects::TypeInfo &) {}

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
    int diploAdjustment = 0;
    if (int(m_eFirstClass) == -1) return false;

    int mainPlayerStrength = GetOwner()->GetStats().GetNumUnitsOfPromotionClass(m_eFirstClass);
    if (int(m_eSecondClass) != -1)
        mainPlayerStrength += GetOwner()->GetStats().GetNumUnitsOfPromotionClass(m_eSecondClass);
    if (!mainPlayerStrength) return false;

    if (object->IsMajor()) {
        int thisPlayerStrength = object->GetStats().GetNumUnitsOfPromotionClass(m_eFirstClass);
        if (int(m_eSecondClass) != -1)
            thisPlayerStrength += object->GetStats().GetNumUnitsOfPromotionClass(m_eSecondClass);
        if (!thisPlayerStrength) {
            diploAdjustment = m_BottomRankingDiploMod;
        } else {
            int numActivePlayers = 1;
            int ranking = 1;
            for (GameCore::Player::Instance * pkPlayer :
                 GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                    ++numActivePlayers;
                    int otherPlayerStrength = pkPlayer->GetStats().GetNumUnitsOfPromotionClass(m_eFirstClass);
                    if (int(m_eSecondClass) != -1)
                        otherPlayerStrength += pkPlayer->GetStats().GetNumUnitsOfPromotionClass(m_eSecondClass);
                    if (otherPlayerStrength > thisPlayerStrength) ++ranking;
                }
            }
            if (ranking == 1 || std::max(1, static_cast<int>((1.0f - m_TopPercentage) * numActivePlayers))) {
                diploAdjustment = m_TopRankingDiploMod;
            } else if (ranking >= (1.0f - m_BottomPercentage) * numActivePlayers) {
                diploAdjustment = m_BottomRankingDiploMod;
            }
        }
    }
    SetModifierValue(diploAdjustment);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x23dac90
bool DiplomacyAgendaHorseLord::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHorseLord>> autoregDiplomacyAgendaHorseLord;

} // namespace
