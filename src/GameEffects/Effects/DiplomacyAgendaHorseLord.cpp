#include "GameEffects/Effects/DiplomacyAgendaHorseLord.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23da8c0
const char* DiplomacyAgendaHorseLord::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_HORSE_LORD"; }

// Linux XP2 RVA 0x23da8d0
void DiplomacyAgendaHorseLord::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23da8e0
bool DiplomacyAgendaHorseLord::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_eFirstClass = GameCore::UnitPromotionClassTypes(args.GetDefinitionIndex(
        "PromotionClass1", GameCore::Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    m_eSecondClass = GameCore::UnitPromotionClassTypes(args.GetDefinitionIndex(
        "PromotionClass2", GameCore::Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    m_TopPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopPercentage", 70 * 256)) * 0.01f;
    m_BottomPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomPercentage", 30 * 256)) * 0.01f;
    m_TopRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopRankingDiploMod", 6 * 256));
    m_BottomRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomRankingDiploMod", -7 * 256));
    return true;
}

// Linux XP2 RVA 0x23daaf0
bool DiplomacyAgendaHorseLord::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    if (int(m_eFirstClass) == -1) return false;
    const auto count = [&](const GameCore::Player::Instance* player) {
        int units = player->GetStats()->GetNumUnitsOfPromotionClass(int(m_eFirstClass));
        if (int(m_eSecondClass) != -1)
            units += player->GetStats()->GetNumUnitsOfPromotionClass(int(m_eSecondClass));
        return units;
    };
    if (!count(GetOwner())) return false;
    int value = 0;
    const auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        if (!count(object)) value = m_BottomRankingDiploMod;
        else {
            // Rival counts are queried but discarded by XP2. Neither percentage gates the top score.
            for (const int id : manager.GetAliveMajors()) {
                if (id != object->GetID() && manager.IsMajor(id)) (void)count(manager.GetPlayer(id));
            }
            value = m_TopRankingDiploMod;
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23dac90
bool DiplomacyAgendaHorseLord::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2438950
const char * DiplomacyAgendaHorseLord::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_HORSE_LORD";
}

} // namespace GameEffects::Effects
