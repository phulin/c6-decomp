#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_Bushido.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaBushido.cpp.h"

namespace GameCore { extern YieldTypes YIELD_FAITH, YIELD_CULTURE; }

// Linux XP2 RVA 0x23614c0
bool GameEffects::Effects::DiplomacyAgendaBushido::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23610c0
const char * DiplomacyAgendaBushido::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_BUSHIDO"; }

// Linux XP2 RVA 0x23610d0
void DiplomacyAgendaBushido::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23614b0
bool DiplomacyAgendaBushido::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433d30
const char * DiplomacyAgendaBushido::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_BUSHIDO";
}

// Linux XP2 RVA 0x23610e0
bool DiplomacyAgendaBushido::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopMilitaryPercentage = args.GetNumericValue("TopMilitaryPercentage", 50).AsInt() * 0.01f;
    m_TopFaithCulturePercentage = args.GetNumericValue("TopFaithCulturePercentage", 50).AsInt() * 0.01f;
    m_FollowsBushidoBonus = args.GetNumericValue("FollowsBushidoBonus", 8).AsInt();
    m_IgnoresBushidoPenalty = args.GetNumericValue("IgnoresBushidoPenalty", -6).AsInt();
    return true;
}

// Linux XP2 RVA 0x2361270
bool DiplomacyAgendaBushido::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        const int otherPlayerStrength = object->GetStats().GetMilitaryStrength(
            static_cast<GameCore::DomainTypes>(-1), true);
        const int otherPlayerFaithCulture = GetFaithCultureStrength(object->GetID());
        int numActivePlayers = 1;
        int militaryRanking = 1;
        int faithCultureRanking = 1;
        for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                ++numActivePlayers;
                if (pkPlayer->GetStats().GetMilitaryStrength(
                        static_cast<GameCore::DomainTypes>(-1), true) > otherPlayerStrength) {
                    ++militaryRanking;
                }
                if (GetFaithCultureStrength(pkPlayer->GetID()) > otherPlayerFaithCulture) {
                    ++faithCultureRanking;
                }
            }
        }
        if (militaryRanking <= m_TopMilitaryPercentage * numActivePlayers) {
            const float cutoff = numActivePlayers * m_TopFaithCulturePercentage;
            if (faithCultureRanking <= cutoff) {
                diploAdjustment = m_FollowsBushidoBonus;
            } else if (1 - faithCultureRanking + numActivePlayers <= cutoff) {
                diploAdjustment = m_IgnoresBushidoPenalty;
            }
        }
    }
    SetModifierValue(diploAdjustment);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x2361440
int DiplomacyAgendaBushido::GetFaithCultureStrength(GameCore::PlayerTypes ePlayer) {
    const auto& player = GameCore::Context::Globals::GetPlayer(ePlayer);
    const int faith = player.GetYieldRate(GameCore::YIELD_FAITH).AsInt();
    const int culture = player.GetYieldRate(GameCore::YIELD_CULTURE).AsInt();
    return std::max(1, int(unsigned(faith) + unsigned(culture)));
}

// Linux XP2 RVA 0x23614d0
void DiplomacyAgendaBushido::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
    str << m_TopMilitaryPercentage << m_TopFaithCulturePercentage << m_FollowsBushidoBonus << m_IgnoresBushidoPenalty;
    str.NameArgument(str.GetArgumentCount() - 3, "TopMilitaryPercent");
    str.NameArgument(str.GetArgumentCount() - 2, "TopFaithCulturePercent");
    str.NameArgument(str.GetArgumentCount() - 1, "FollowsBushidoBonus");
    str.NameArgument(str.GetArgumentCount(), "IgnoresBushidoPenalty");
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaBushido>> autoregDiplomacyAgendaBushido;
}
