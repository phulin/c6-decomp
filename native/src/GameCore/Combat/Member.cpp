#include "GameCore/Reporting/Functions.hpp"
#include "Data/VariantValueType.hpp"
#include "GameCore/Combat/Member.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Localization/String.hpp"

namespace GameCore::Combat {

// Linux XP2 RVA 0x26aceb0
Member::PreviewText::PreviewText(GameCore::Combat::Member::PreviewTextType eTypeIn)
    : eType(eTypeIn) {}

} // namespace GameCore::Combat

// Linux XP2 RVA 0x28e0820
const GameCore::Player::ComponentID & GameCore::Combat::Member::GetID() const { return m_ID; }

// Linux XP2 RVA 0x28e3cd0
GameCore::CombatSubTypes GameCore::Combat::Member::GetCombatSubType() const { return m_eCombatSubType; }

// Linux XP2 RVA 0x28e3d50
void GameCore::Combat::Member::SetCombatSubType(GameCore::CombatSubTypes value) { this->m_eCombatSubType = value; }

// Linux XP2 RVA 0x28e3ce0
GameCore::EraTypes GameCore::Combat::Member::GetEra() const { return m_eEra; }

// Linux XP2 RVA 0x28e1590
void GameCore::Combat::Member::SetEra(GameCore::EraTypes value) { this->m_eEra = value; }

// Linux XP2 RVA 0x28e3cc0
const GameCore::PlotCoord & GameCore::Combat::Member::GetLocation() const { return m_kLocation; }

namespace GameCore::Combat {

// XP2 leaves the two strength fields untouched until Clear or a strength write.
// Linux XP2 RVA 0x28e3d60
Member::Member()
    : m_bfFlags(0), m_iDamageFrom(0), m_iDamageTo(0), m_iFinalDamageTo(0),
      m_iDefenseDamageTo(0), m_iFinalDefenseDamageTo(0), m_iMaxHitPoints(0),
      m_iMaxDefenseHitPoints(0), m_iExperienceChange(0),
      m_eCombatSubType(CombatSubTypes::NO_COMBAT_SUB_TYPE), m_eEra(EraTypes::NO_ERA) {}

// Linux XP2 RVA 0x28e27b0
void Member::Clear() {
    m_ID.Reset();
    m_iCombatStrength = m_iStrengthModifier = 0;
    m_bfFlags = 0;
    m_iDamageFrom = m_iDamageTo = m_iFinalDamageTo = 0;
    m_iDefenseDamageTo = m_iFinalDefenseDamageTo = 0;
    m_iMaxHitPoints = m_iMaxDefenseHitPoints = 0;
    m_eCombatSubType = CombatSubTypes::NO_COMBAT_SUB_TYPE;
    m_eEra = EraTypes::NO_ERA;
    m_kLocation.SetInvalid();
    m_iExperienceChange = 0;
}

// Linux XP2 RVA 0x2100a00
PlayerTypes Member::GetPlayer() const { return m_ID.GetOwner(); }

// Linux XP2 RVA 0x243c650
bool Member::IsValid() const { return m_ID.IsValid(); }

// Linux XP2 RVA 0x2429c40
bool Member::IsUnit() const { return IsValid() && m_ID.GetType() == Player::ComponentID::UNIT; }

// Linux XP2 RVA 0x28e0540
Player::ComponentID Member::GetUnitID() const { return IsUnit() ? m_ID : Player::ComponentID(); }

// Linux XP2 RVA 0x28e3e80
bool Member::IsDistrict() const { return IsValid() && m_ID.GetType() == Player::ComponentID::DISTRICT; }

// Linux XP2 RVA 0x28e3eb0
Player::ComponentID Member::GetDistrictID() const { return IsDistrict() ? m_ID : Player::ComponentID(); }

// Linux XP2 RVA 0x28e3e60
void Member::SetID(const Player::ComponentID& id) { m_ID = id; }

// Linux XP2 RVA 0x28e3d10
void Member::SetID(const Player::ComponentID* pid) { if (pid) m_ID = *pid; }

// Linux XP2 RVA 0x28e3e70
void Member::SetLocation(const PlotCoord& kLocation) { m_kLocation = kLocation; }

// Linux XP2 RVA 0x28e3d20
void Member::SetLocation(const PlotCoord* pkLocation) { if (pkLocation) m_kLocation = *pkLocation; }

// Linux XP2 RVA 0x28e0440
bool Member::GetFlag(Member::MemberFlags eFlag) const { return eFlag < MAX_FLAGS && (m_bfFlags & (1u << eFlag)); }

// Linux XP2 RVA 0x28e05b0
void Member::SetFlag(Member::MemberFlags eFlag, bool bValue) {
    if (eFlag >= MAX_FLAGS) return;
    const unsigned mask = 1u << eFlag;
    m_bfFlags = static_cast<uint16>((m_bfFlags & ~mask) | (bValue ? mask : 0));
}

// Linux XP2 RVA 0x26acdf0
Member::PreviewText* Member::FindPreviewText(Member::PreviewTextType eType) {
    for (auto& group : m_CombatPreviewText)
        if (group.eType == eType) return &group;
    return nullptr;
}

// Linux XP2 RVA 0x28e15b0
int Member::GetDamageFrom() const { return m_iDamageFrom; }

// Linux XP2 RVA 0x28e05f0
void Member::SetDamageFrom(int iDamageFrom) { m_iDamageFrom = static_cast<int16>(iDamageFrom); }

// Linux XP2 RVA 0x2168330
int Member::GetDamageTo() const { return m_iDamageTo; }

// Linux XP2 RVA 0x28e05d0
void Member::SetDamageTo(int iDamage) { m_iDamageTo = static_cast<int16>(iDamage); }

// Linux XP2 RVA 0x2429c80
int Member::GetFinalDamageTo() const { return m_iFinalDamageTo; }

// Linux XP2 RVA 0x28e05e0
void Member::SetFinalDamageTo(int iFinalDamage) { m_iFinalDamageTo = static_cast<int16>(iFinalDamage); }

// Linux XP2 RVA 0x2168340
int Member::GetDefenseDamageTo() const { return m_iDefenseDamageTo; }

// Linux XP2 RVA 0x28e1560
void Member::SetDefenseDamageTo(int iDamage) { m_iDefenseDamageTo = static_cast<int16>(iDamage); }

// Linux XP2 RVA 0x28e3c70
int Member::GetFinalDefenseDamageTo() const { return m_iFinalDefenseDamageTo; }

// Linux XP2 RVA 0x28e1570
void Member::SetFinalDefenseDamageTo(int iFinalDamage) { m_iFinalDefenseDamageTo = static_cast<int16>(iFinalDamage); }

// Linux XP2 RVA 0x28e0830
int Member::GetCombatStrength() const { return m_iCombatStrength; }

// Linux XP2 RVA 0x28e1520
void Member::SetCombatStrength(int iCombatStrength) { m_iCombatStrength = static_cast<int16>(iCombatStrength); }

// Linux XP2 RVA 0x28e0840
int Member::GetStrengthModifier() const { return m_iStrengthModifier; }

// Linux XP2 RVA 0x28e1530
void Member::SetStrengthModifier(int iStrengthModifier) {
    m_iStrengthModifier = static_cast<int16>(iStrengthModifier);
}

// Linux XP2 RVA 0x2429c70
int Member::GetMaxHitPoints() const { return m_iMaxHitPoints; }

// Linux XP2 RVA 0x28e1540
void Member::SetMaxHitPoints(int iMaxHitPoints) { m_iMaxHitPoints = static_cast<int16>(iMaxHitPoints); }

// Linux XP2 RVA 0x28e3c80
int Member::GetMaxDefenseHitPoints() const { return m_iMaxDefenseHitPoints; }

// Linux XP2 RVA 0x28e1580
void Member::SetMaxDefenseHitPoints(int iMaxDefenseHitPoints) {
    m_iMaxDefenseHitPoints = static_cast<int16>(iMaxDefenseHitPoints);
}

// Linux XP2 RVA 0x28e15a0
int Member::GetExperience() const { return m_iExperienceChange; }

// Linux XP2 RVA 0x28e1550
void Member::SetExperience(int iExperience) { m_iExperienceChange = static_cast<int16>(iExperience); }

// Linux XP2 RVA 0x26acd50
void Member::AddPreviewText(PreviewTextType type, const Localization::String& str) {
    if (str.IsEmpty()) return;
    auto* group = FindPreviewText(type);
    if (!group) {
        m_CombatPreviewText.push_back(PreviewText(type));
        group = &m_CombatPreviewText.back();
    }
    group->aTextStrings.push_back(str);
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

    const auto append = [&](PreviewTextType category, unsigned key) {
        if (const auto* group = FindPreviewText(category))
            for (const auto& text : group->aTextStrings)
                Reporting::AddString(kTo, key, text);
    };
    append(TERRAIN, 0x240b41bc);
    append(OPPONENT, 0x3e03e415);
    append(MODIFIER, 0x3c8e1717);
    append(ASSIST, 0xb064dc49);
    append(INTERCEPTOR, 0xb3ac66b4);
    append(ANTI_AIR, 0x41370dd6);
    append(HEALTH, 0xdf5078d4);
    append(PROMOTION, 0x6839883c);
    append(DEFENSES, 0xac8b21a7);
    append(RESOURCES, 0x46421e43);
}

} // namespace GameCore::Combat
