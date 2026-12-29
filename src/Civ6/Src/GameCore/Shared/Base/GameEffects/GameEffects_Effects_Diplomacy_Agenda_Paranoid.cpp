#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_Paranoid.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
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
    return DiplomacySimpleEffect::Apply(object, modifierId);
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaParanoid>> autoregDiplomacyAgendaParanoid;
}
