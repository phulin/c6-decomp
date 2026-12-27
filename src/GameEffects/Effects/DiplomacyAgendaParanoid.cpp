#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaParanoid.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaParanoid.cpp.h"

// Linux XP2 RVA 0x23645c0
bool GameEffects::Effects::DiplomacyAgendaParanoid::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23641a0
const char * DiplomacyAgendaParanoid::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_PARANOID"; }

// Linux XP2 RVA 0x23641b0
void DiplomacyAgendaParanoid::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23645b0
bool DiplomacyAgendaParanoid::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433f40
const char * DiplomacyAgendaParanoid::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_PARANOID";
}

// Linux XP2 RVA 0x23641c0
bool DiplomacyAgendaParanoid::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_DominantMilitaryPercentage = args.GetNumericValue("DominantMilitaryPercentage", 50).AsInt() * 0.01f;
    m_NearbyCityRange = args.GetNumericValue("NearbyCityRange", 6).AsInt();
    m_ParanoiaModifier = args.GetNumericValue("ParanoiaModifier", -6).AsInt();
    m_NoThreatModifier = args.GetNumericValue("NoThreatModifier", 8).AsInt();
    return true;
}

// Linux XP2 RVA 0x2364340
bool DiplomacyAgendaParanoid::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
        const int mainPlayerStrength = GetOwner()->GetStats().GetMilitaryStrength(
            static_cast<GameCore::DomainTypes>(-1), true);
        const int otherPlayerStrength = object->GetStats().GetMilitaryStrength(
            static_cast<GameCore::DomainTypes>(-1), true);
        if (otherPlayerStrength > (1.0f + m_DominantMilitaryPercentage) * mainPlayerStrength) {
            diploAdjustment = static_cast<int>(m_ParanoiaModifier);
        } else if ((1.0f + m_DominantMilitaryPercentage) * otherPlayerStrength > mainPlayerStrength) {
            diploAdjustment = static_cast<int>(m_NoThreatModifier);
        } else {
            auto it = GetOwner()->GetCities().Begin();
            if (it != GetOwner()->GetCities().End()) {
                do {
                    const GameCore::City::Instance & kCity = *it;
                    for (auto it2 = object->GetCities().Begin(); it2 != object->GetCities().End(); it2++) {
                        const GameCore::City::Instance & kCity2 = *it2;
                        const int iDist = pkMap->GetPlotDistance(kCity.GetLocation(), kCity2.GetLocation());
                        if (iDist > static_cast<int>(m_NearbyCityRange)) continue;
                        diploAdjustment = static_cast<int>(m_ParanoiaModifier);
                        break;
                    }
                    it++;
                    const bool hasNextCity = it != GetOwner()->GetCities().End();
                    if (diploAdjustment) break;
                    if (!hasNextCity) break;
                } while (true);
            }
        }
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}


// Linux XP2 RVA 0x23645d0
void DiplomacyAgendaParanoid::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
    str << m_DominantMilitaryPercentage
        << static_cast<int>(m_NearbyCityRange)
        << static_cast<int>(m_ParanoiaModifier)
        << static_cast<int>(m_NoThreatModifier);
    str.NameArgument(str.GetArgumentCount() - 3, "DominantMilitaryPercentage");
    str.NameArgument(str.GetArgumentCount() - 2, "NearbyCityRange");
    str.NameArgument(str.GetArgumentCount() - 1, "ParanoiaModifier");
    str.NameArgument(str.GetArgumentCount(), "NoThreatModifier");
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaParanoid.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid>> autoregDiplomacyAgendaParanoid;
}
