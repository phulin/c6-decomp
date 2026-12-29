#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_Diplomacy_Agenda_HornChestLoins.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/DiplomacyAgendaHornChestLoins.cpp.h"

#include <algorithm>

// Linux XP2 RVA 0x23ac330
bool GameEffects::Effects::DiplomacyAgendaHornChestLoins::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23abea0
const char * DiplomacyAgendaHornChestLoins::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_HORN_CHEST_LOINS"; }

// Linux XP2 RVA 0x23abeb0
void DiplomacyAgendaHornChestLoins::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ac0e0
bool DiplomacyAgendaHornChestLoins::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    if (2 * GetOwner()->GetStats().GetNumCorps() == -3 * GetOwner()->GetStats().GetNumArmy()) return false;

    int diploAdjustment = 0;
    if (object->IsMajor()) {
        if (m_eCantBuildCivic != GameCore::CivicTypes(-1) &&
            !object->GetCulture().HasCivic(m_eCantBuildCivic)) {
            diploAdjustment = m_CantBuildDiploMod;
        } else {
            const int mainPlayerStrength =
                2 * object->GetStats().GetNumCorps() + 3 * object->GetStats().GetNumArmy();
            if (mainPlayerStrength != 0) {
                int ranking = 1;
                int numActivePlayers = 1;
                for (const GameCore::Player::Instance * pkPlayer :
                     GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                    if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                        ++numActivePlayers;
                        const int thisPlayerStrength =
                            2 * pkPlayer->GetStats().GetNumCorps() + 3 * pkPlayer->GetStats().GetNumArmy();
                        ranking += thisPlayerStrength > mainPlayerStrength;
                    }
                }
                if (ranking <= std::max(1, int((1.0f - m_TopPercentage) * numActivePlayers))) {
                    diploAdjustment = m_TopRankingDiploMod;
                } else if (ranking >= (1.0f - m_BottomPercentage) * numActivePlayers) {
                    diploAdjustment = m_BottomRankingDiploMod;
                }
            } else {
                diploAdjustment = m_BottomRankingDiploMod;
            }
        }
    }
    SetModifierValue(diploAdjustment);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x23ac320
bool DiplomacyAgendaHornChestLoins::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2436ac0
const char * DiplomacyAgendaHornChestLoins::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_HORN_CHEST_LOINS";
}

// Linux XP2 RVA 0x23abec0
bool DiplomacyAgendaHornChestLoins::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = args.GetNumericValue("TopPercentage", 70).AsInt() * 0.01f;
    m_BottomPercentage = args.GetNumericValue("BottomPercentage", 30).AsInt() * 0.01f;
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 6).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", -7).AsInt();
    m_CantBuildDiploMod = args.GetNumericValue("CantBuildDiploMod", -3).AsInt();
    m_eCantBuildCivic = GameCore::CivicTypes(args.GetDefinitionIndex(
        "CorpsPrereqCivic", GameCore::Definitions::GetCivicDefinitions(), UINT32_MAX));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaHornChestLoins>> autoregDiplomacyAgendaHornChestLoins;
}
