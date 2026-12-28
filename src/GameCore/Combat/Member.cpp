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











namespace GameCore::Combat {





















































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
