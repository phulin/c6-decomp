#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_BlackQueen.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaBlackQueen.cpp.h"

// Linux XP2 RVA 0x2360fd0
bool GameEffects::Effects::DiplomacyAgendaBlackQueen::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2360bb0
const char * DiplomacyAgendaBlackQueen::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_BLACK_QUEEN"; }

// Linux XP2 RVA 0x2360bc0
void DiplomacyAgendaBlackQueen::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2360fc0
bool DiplomacyAgendaBlackQueen::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433d00
const char * DiplomacyAgendaBlackQueen::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_BLACK_QUEEN";
}

// Linux XP2 RVA 0x2360bd0
bool DiplomacyAgendaBlackQueen::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopEspionagePercentage = args.GetNumericValue("TopEspionagePercentage", 25).AsInt() * 0.01f;
    m_TopEspionageBonus = args.GetNumericValue("TopEspionageBonus", 8).AsInt();
    m_SpyStrengthMultiplier = args.GetNumericValue("SpyStrengthMultiplier", 10).AsInt();
    return true;
}

// Linux XP2 RVA 0x2360ed0
int DiplomacyAgendaBlackQueen::GetEspionageStrength(GameCore::PlayerTypes ePlayer) {
    const GameCore::Player::Instance & player = GameCore::Context::Globals::GetPlayer(ePlayer);
    const GameCore::UnitTypes spyType = GameCore::Types::GetIndex(
        static_cast<GameCore::UnitTypes>(GameCore::Utilities::MakeHash("UNIT_SPY")));
    const int spyCount = player.GetUnits().GetNumUnitsOfType(spyType);
    int visibility = 0;
    for (const GameCore::Player::Instance * major : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (major->GetID() != ePlayer && major->IsMajor()) {
            visibility += static_cast<int>(player.GetDiplomacy().GetVisibilityOn(major->GetID()));
        }
    }
    return spyCount * m_SpyStrengthMultiplier + visibility;
}

// Linux XP2 RVA 0x2360d00
bool DiplomacyAgendaBlackQueen::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int modifier = 0;
    if (object->IsMajor()) {
        const int espionageStrength = GetEspionageStrength(object->GetID());
        int numMajors = 1;
        int playersWithGreaterStrength = 1;
        int playersWithEqualStrength = 0;
        for (const GameCore::Player::Instance * major : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (major->GetID() != object->GetID() && major->IsMajor()) {
                ++numMajors;
                if (GetEspionageStrength(major->GetID()) > espionageStrength) {
                    ++playersWithGreaterStrength;
                } else {
                    playersWithEqualStrength += GetEspionageStrength(major->GetID()) == espionageStrength;
                }
            }
        }
        if (playersWithGreaterStrength + playersWithEqualStrength <= m_TopEspionagePercentage * numMajors) {
            modifier = m_TopEspionageBonus;
        } else if (playersWithGreaterStrength >= (1.0f - m_TopEspionagePercentage) * numMajors) {
            modifier = -m_TopEspionageBonus;
        }
    }
    SetModifierValue(modifier);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x2360fe0
void DiplomacyAgendaBlackQueen::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
    str << m_TopEspionagePercentage << static_cast<int>(m_TopEspionageBonus) << m_SpyStrengthMultiplier;
    str.NameArgument(str.GetArgumentCount() - 2, "TopEspionagePercent");
    str.NameArgument(str.GetArgumentCount() - 1, "TopEspionageBonus");
    str.NameArgument(str.GetArgumentCount(), "SpyStrengthMultiplier");
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBlackQueen>> autoregDiplomacyAgendaBlackQueen;
}
