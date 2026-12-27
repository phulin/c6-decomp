#include "GameCore/Reporting/Functions.hpp"
#include "Data/VariantValueType.hpp"
#include "GameCore/Combat/Member.inl"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "Localization/String.hpp"
#include "au/GameCore/Combat/Member.cpp.h"

namespace GameCore::Combat {

// Linux XP2 RVA 0x26aceb0
Member::PreviewText::PreviewText(GameCore::Combat::Member::PreviewTextType eTypeIn)
    : eType(eTypeIn) {}

} // namespace GameCore::Combat

// Linux XP2 RVA 0x28e3cd0
GameCore::CombatSubTypes GameCore::Combat::Member::GetCombatSubType() const { return m_eCombatSubType; }

// Linux XP2 RVA 0x28e3d50
void GameCore::Combat::Member::SetCombatSubType(GameCore::CombatSubTypes value) { this->m_eCombatSubType = value; }

// Linux XP2 RVA 0x28e3ce0
GameCore::EraTypes GameCore::Combat::Member::GetEra() const { return m_eEra; }





namespace GameCore::Combat {















// Linux XP2 RVA 0x28e3e60
void Member::SetID(const Player::ComponentID& id) { m_ID = id; }

// Linux XP2 RVA 0x28e3d10
void Member::SetID(const Player::ComponentID* pid) { if (pid) m_ID = *pid; }

// Linux XP2 RVA 0x28e3e70
void Member::SetLocation(const PlotCoord& kLocation) { m_kLocation = kLocation; }

// Linux XP2 RVA 0x28e3d20
void Member::SetLocation(const PlotCoord* pkLocation) { if (pkLocation) m_kLocation = *pkLocation; }



// Linux XP2 RVA 0x26acdf0
Member::PreviewText* Member::FindPreviewText(Member::PreviewTextType eType) {
    for (auto& group : m_CombatPreviewText)
        if (group.eType == eType) return &group;
    return nullptr;
}







// Linux XP2 RVA 0x28e3c70
int Member::GetFinalDefenseDamageTo() const { return m_iFinalDefenseDamageTo; }









// Linux XP2 RVA 0x28e3c80
int Member::GetMaxDefenseHitPoints() const { return m_iMaxDefenseHitPoints; }







// Linux XP2 RVA 0x26acd50
void Member::AddPreviewText(PreviewTextType type, const Localization::String& str) {
    if (str.IsEmpty()) return;
    if (auto* group = FindPreviewText(type)) {
        group->aTextStrings.push_back(str);
        return;
    }

    m_CombatPreviewText.push_back(static_cast<const PreviewText&>(PreviewText(type)));
    m_CombatPreviewText.back().aTextStrings.push_back(str);
}

// Linux XP2 RVA 0x28e27e0
void Member::Write(::Data::TypedVariantMap & kTo) {
    using Data::VariantValueType;
    kTo.SetVariant(0x57c6ed30, m_ID, VariantValueType::dvt_UserType, 0x01000000);
    kTo.SetVariant(0x730c22a7, GetDamageTo());
    kTo.SetVariant(0xa544d916, GetDamageFrom());
    kTo.SetVariant(0xc6d9cb06, GetFinalDamageTo());
    kTo.SetVariant(0x6d8dcc3e, GetDefenseDamageTo());
    kTo.SetVariant(0x0786c210, GetFinalDefenseDamageTo());
    kTo.SetVariant(0xb223c62d, GetCombatStrength());
    kTo.SetVariant(0x4292e3cf, GetStrengthModifier());
    kTo.SetVariant(0xd385cd83, GetMaxHitPoints());
    kTo.SetVariant(0xb4b611cf, GetMaxDefenseHitPoints());
    kTo.SetVariant(0xaf6eeeff, GetExperience());
    kTo.SetVariant(0x95f2cf6e, GetLocation(), VariantValueType::dvt_Coord2DInt32, 0x01000000);
    kTo.SetVariant(0x0e13c019, int(GetCombatSubType()));
    kTo.SetVariant(0x32d7cbf4, int(GetEra()));

    if (auto* group = FindPreviewText(TERRAIN)) {
        auto text = group->aTextStrings.begin();
        const auto end = group->aTextStrings.end();
        for (; text != end; ++text) Reporting::AddString(kTo, 0x240b41bc, *text);
    }
    if (auto* group = FindPreviewText(OPPONENT)) {
        auto text = group->aTextStrings.begin();
        const auto end = group->aTextStrings.end();
        for (; text != end; ++text) Reporting::AddString(kTo, 0x3e03e415, *text);
    }
    if (auto* group = FindPreviewText(MODIFIER)) {
        auto text = group->aTextStrings.begin();
        const auto end = group->aTextStrings.end();
        for (; text != end; ++text) Reporting::AddString(kTo, 0x3c8e1717, *text);
    }
    if (auto* group = FindPreviewText(ASSIST)) {
        auto text = group->aTextStrings.begin();
        const auto end = group->aTextStrings.end();
        for (; text != end; ++text) Reporting::AddString(kTo, 0xb064dc49, *text);
    }
    if (auto* group = FindPreviewText(INTERCEPTOR)) {
        auto text = group->aTextStrings.begin();
        const auto end = group->aTextStrings.end();
        for (; text != end; ++text) Reporting::AddString(kTo, 0xb3ac66b4, *text);
    }
    if (auto* group = FindPreviewText(ANTI_AIR)) {
        auto text = group->aTextStrings.begin();
        const auto end = group->aTextStrings.end();
        for (; text != end; ++text) Reporting::AddString(kTo, 0x41370dd6, *text);
    }
    if (auto* group = FindPreviewText(HEALTH)) {
        auto text = group->aTextStrings.begin();
        const auto end = group->aTextStrings.end();
        for (; text != end; ++text) Reporting::AddString(kTo, 0xdf5078d4, *text);
    }
    if (auto* group = FindPreviewText(PROMOTION)) {
        auto text = group->aTextStrings.begin();
        const auto end = group->aTextStrings.end();
        for (; text != end; ++text) Reporting::AddString(kTo, 0x6839883c, *text);
    }
    if (auto* group = FindPreviewText(DEFENSES)) {
        auto text = group->aTextStrings.begin();
        const auto end = group->aTextStrings.end();
        for (; text != end; ++text) Reporting::AddString(kTo, 0xac8b21a7, *text);
    }
    if (auto* group = FindPreviewText(RESOURCES)) {
        auto text = group->aTextStrings.begin();
        const auto end = group->aTextStrings.end();
        for (; text != end; ++text) Reporting::AddString(kTo, 0x46421e43, *text);
    }
}

} // namespace GameCore::Combat
