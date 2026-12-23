#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaQueenNile.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2364d20
bool GameEffects::Effects::DiplomacyAgendaQueenNile::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2364970
const char * DiplomacyAgendaQueenNile::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_QUEEN_OF_NILE"; }

// Linux XP2 RVA 0x2364980
void DiplomacyAgendaQueenNile::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2364b20
bool DiplomacyAgendaQueenNile::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        const int mainPlayerStrength = GetOwner()->GetStats().GetMilitaryStrength(
            static_cast<GameCore::DomainTypes>(-1), false);
        const int otherPlayerStrength = object->GetStats().GetMilitaryStrength(
            static_cast<GameCore::DomainTypes>(-1), false);
        if (otherPlayerStrength > (1.0f + m_EquivalentMilitaryPercentage) * mainPlayerStrength) {
            diploAdjustment = m_BetterMilitaryBonus;
        } else if (otherPlayerStrength < (1.0f - m_EquivalentMilitaryPercentage) * mainPlayerStrength) {
            diploAdjustment = 0u - m_BetterMilitaryBonus;
        }

        int numActivePlayers = 1;
        int ranking = 1;
        for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                ++numActivePlayers;
                ranking += pkPlayer->GetStats().GetMilitaryStrength(
                    static_cast<GameCore::DomainTypes>(-1), false) > otherPlayerStrength;
            }
        }
        if (ranking <= m_TopMilitaryPercentage * numActivePlayers) {
            diploAdjustment += m_TopMilitaryBonus;
        } else if (ranking >= (1.0f - m_TopMilitaryPercentage) * numActivePlayers) {
            diploAdjustment -= m_TopMilitaryBonus;
        }
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2364d10
bool DiplomacyAgendaQueenNile::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433fa0
const char * DiplomacyAgendaQueenNile::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_QUEEN_NILE";
}

// Linux XP2 RVA 0x2364990
bool DiplomacyAgendaQueenNile::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopMilitaryPercentage = args.GetNumericValue("TopMilitaryPercentage", 25).AsInt() * 0.01f;
    m_TopMilitaryBonus = args.GetNumericValue("TopMilitaryBonus", 8).AsInt();
    m_EquivalentMilitaryPercentage = args.GetNumericValue("EquivalentMilitaryPercentage", 20).AsInt() * 0.01f;
    m_BetterMilitaryBonus = args.GetNumericValue("BetterMilitaryBonus", 5).AsInt();
    return true;
}

} // namespace GameEffects::Effects
