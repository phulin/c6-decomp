#include "GameEffects/Effects/DiplomacyAgendaHornChestLoins.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23abea0
const char* DiplomacyAgendaHornChestLoins::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_HORN_CHEST_LOINS"; }

// Linux XP2 RVA 0x23abeb0
void DiplomacyAgendaHornChestLoins::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23abec0
bool DiplomacyAgendaHornChestLoins::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopPercentage", 70 * 256)) * 0.01f;
    m_BottomPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomPercentage", 30 * 256)) * 0.01f;
    m_TopRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopRankingDiploMod", 6 * 256));
    m_BottomRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomRankingDiploMod", -7 * 256));
    m_CantBuildDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("CantBuildDiploMod", -3 * 256));
    m_eCantBuildCivic = GameCore::CivicTypes(args.GetDefinitionIndex(
        "CorpsPrereqCivic", GameCore::Definitions::GetCivicDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23ac0e0
bool DiplomacyAgendaHornChestLoins::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const auto strength = [](const GameCore::Player::Instance* player) {
        const auto& stats = *player->GetStats();
        const int corps = stats.GetNumCorps();
        return int(2u * corps + 3u * stats.GetNumArmy());
    };
    if (!strength(GetOwner())) return false;
    int value = 0;
    const auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        if (int(m_eCantBuildCivic) != -1 &&
            !object->GetCulture()->HasCivic(object->active_upkeep()->civic_rules, int(m_eCantBuildCivic))) {
            value = m_CantBuildDiploMod;
        } else if (const int subject = strength(object)) {
            int rank = 1, count = 1;
            for (const int id : manager.GetAliveMajors()) {
                if (id == object->GetID() || !manager.IsMajor(id)) continue;
                ++count;
                rank += strength(manager.GetPlayer(id)) > subject;
            }
            if (rank <= std::max(1, int((1.f - m_TopPercentage) * count))) value = m_TopRankingDiploMod;
            else if (rank >= (1.f - m_BottomPercentage) * count) value = m_BottomRankingDiploMod;
        } else value = m_BottomRankingDiploMod;
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23ac320
bool DiplomacyAgendaHornChestLoins::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x23ac330
bool DiplomacyAgendaHornChestLoins::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2436ac0
const char * DiplomacyAgendaHornChestLoins::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_HORN_CHEST_LOINS";
}

} // namespace GameEffects::Effects
