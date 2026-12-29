#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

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

// Linux XP2 RVA 0x28e2eb0
Results::Results()
    : m_eCombatType(CombatTypes::NO_COMBAT), m_eDefenseType(DefenseTypes::NO_DEFENSE),
      m_bAttackerAdvances(false), m_bDefenderRetaliates(true), m_bDefenderCaptured(false),
      m_bLocationPillaged(false), m_eWMDType(WMDTypes::NO_WMD), m_iWMDStrikeRange(0),
      m_eWMDStatus(WMD_NONE), m_bVisualize(false), m_bAttackedAdvancedVis(false),
      m_iDamageMemberCount(0) {
    for (int i = 0; i < MEMBER_COUNT; ++i) {
        m_pUnits[i] = nullptr;
        m_pDistricts[i] = nullptr;
    }
}

// Linux XP2 RVA 0x28e31d0
void Results::SetUnit(CombatMemberTypes memberType, Unit::Instance* pkUnit) {
    m_pUnits[memberType] = pkUnit;
    auto& member = m_kCombatMembers[memberType];
    member.SetID(pkUnit ? Player::ComponentID(pkUnit->GetComponentID()) : Player::ComponentID());
    member.SetLocation(pkUnit ? pkUnit->GetLocation() : PlotCoord());
}

// Linux XP2 RVA 0x28e3280
District::Instance* Results::GetDistrict(CombatMemberTypes memberType) const { return m_pDistricts[memberType]; }

// Linux XP2 RVA 0x28e3910
void Results::SetDistrict(CombatMemberTypes memberType, District::Instance* pkDistrict) {
    m_pDistricts[memberType] = pkDistrict;
    auto& member = m_kCombatMembers[memberType];
    member.SetID(pkDistrict ? Player::ComponentID(pkDistrict->GetComponentID()) : Player::ComponentID());
    member.SetLocation(pkDistrict ? pkDistrict->GetLocation() : PlotCoord());
}

// Linux XP2 RVA 0x28e31b0
void Results::ClearSupportMembers() {
    SetUnit(MEMBER_ANTI_AIR, nullptr);
    SetUnit(MEMBER_INTERCEPTOR, nullptr);
}

// Linux XP2 RVA 0x28e3a70
PlotCoord Results::GetLocation(CombatMemberTypes memberType) const {
    const auto* member = GetCombatMember(memberType);
    if (member) return member->GetLocation();
    return PlotCoord();
}

// Linux XP2 RVA 0x28e32b0
CombatVersusTypes Results::GetVersusType() const {
    if (GetUnit(MEMBER_ATTACKER)) {
        if (GetDistrict(MEMBER_DEFENDER)) return CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT;
        return GetUnit(MEMBER_DEFENDER) ? CombatVersusTypes::COMBAT_UNIT_VS_UNIT
                                        : CombatVersusTypes::COMBAT_UNIT_VS_LOCATION;
    }
    if (GetDistrict(MEMBER_ATTACKER)) {
        if (GetDistrict(MEMBER_DEFENDER)) return CombatVersusTypes::COMBAT_DISTRICT_VS_DISTRICT;
        return GetUnit(MEMBER_DEFENDER) ? CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT
                                        : CombatVersusTypes::COMBAT_DISTRICT_VS_LOCATION;
    }
    return CombatVersusTypes::COMBAT_VS_UNKNOWN;
}

// Linux XP2 RVA 0x28e3350
void Results::Write(::Data::TypedVariantMap& kTo) {
    using Data::VariantValueType;
    kTo.SetVariant(0x95f2cf6e, m_kTargetLocation, VariantValueType::dvt_Coord2DInt32, 0x01000000);
    kTo.SetVariant(0xfb690aab, m_kAltSourceLocation, VariantValueType::dvt_Coord2DInt32, 0x01000000);
    kTo.SetVariant(0x82a7e998, static_cast<int>(m_eCombatType));
    kTo.SetVariant(0x3399a202, m_bAttackerAdvances);
    kTo.SetVariant(0x23adddf8, m_bDefenderRetaliates);
    kTo.SetVariant(0x38e3f060, m_bDefenderCaptured);
    kTo.SetVariant(0xef680bed, m_bLocationPillaged);
    kTo.SetVariant(0x19cc5583, m_bVisualize);
    kTo.SetVariant(0xffa71056, m_bAttackedAdvancedVis);
    kTo.SetVariant(0xf142173d, static_cast<int>(m_eDefenseType));
    kTo.SetVariant(0xa7c79e07, static_cast<int>(m_eWMDType));
    kTo.SetVariant(0x1bf8bff0, m_iWMDStrikeRange);
    kTo.SetVariant(0x2a10b898, static_cast<int>(m_eWMDStatus));

    auto* attacker = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Combat_Results.cpp"), 323, 51, 0)
        Data::TypedVariantMap;
    m_kCombatMembers[MEMBER_ATTACKER].Write(*attacker);
    kTo.SetVariant(0x55592f25, attacker);

    auto* defender = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Combat_Results.cpp"), 327, 51, 0)
        Data::TypedVariantMap;
    m_kCombatMembers[MEMBER_DEFENDER].Write(*defender);
    kTo.SetVariant(0x9eb82c8b, defender);

    auto* interceptor = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Combat_Results.cpp"), 331, 51, 0)
        Data::TypedVariantMap;
    m_kCombatMembers[MEMBER_INTERCEPTOR].Write(*interceptor);
    kTo.SetVariant(0x2eea931f, interceptor);

    auto* antiAir = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Combat_Results.cpp"), 335, 51, 0)
        Data::TypedVariantMap;
    m_kCombatMembers[MEMBER_ANTI_AIR].Write(*antiAir);
    kTo.SetVariant(0x1d6a8599, antiAir);
    kTo.SetVariant(0x19d2b3f6, 0);
}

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

// Linux XP2 RVA 0x28e3120
void Results::Clear() {
    m_kTargetLocation.SetInvalid();
    m_kAltSourceLocation.SetInvalid();
    m_eCombatType = CombatTypes::NO_COMBAT;
    m_eDefenseType = DefenseTypes::NO_DEFENSE;
    m_bAttackerAdvances = m_bDefenderRetaliates = false;
    m_bDefenderCaptured = m_bLocationPillaged = false;
    m_eWMDType = WMDTypes::NO_WMD;
    m_bVisualize = m_bAttackedAdvancedVis = false;
    m_iWMDStrikeRange = 0;
    m_eWMDStatus = WMD_NONE;
    for (int i = 0; i < MEMBER_COUNT; ++i) {
        m_pUnits[i] = nullptr;
        m_pDistricts[i] = nullptr;
        m_kCombatMembers[i].Clear();
    }
    m_iDamageMemberCount = 0;
}

// Linux XP2 RVA 0x28e3290
void Results::SetDamageMemberCount(int iDamageMemberCount) {
    m_iDamageMemberCount = iDamageMemberCount > MAX_DAMAGE_MEMBER_COUNT
        ? MAX_DAMAGE_MEMBER_COUNT : iDamageMemberCount;
}

// Linux XP2 RVA 0x28e39c0
const char* Results::GetMemberTypeName(CombatMemberTypes eMemberType) const {
    const auto* member = GetCombatMember(eMemberType);
    if (!member || !member->IsValid()) return "Unknown";
    if (member->IsUnit()) {
        if (const auto* unit = Unit::CManager::GetUnit(member->GetUnitID()))
            return Types::GetName(unit->GetType());
    } else if (member->IsDistrict()) {
        if (const auto* district = City::CManager::GetDistrict(member->GetDistrictID()))
            return Types::GetName(district->GetType());
    }
    return "Unknown";
}

} // namespace GameCore::Combat

namespace GameCore::Combat {

const char* Results::GetCombatName(CombatTypes eType) {
    switch (eType) {
    case CombatTypes::NO_COMBAT: return "NO_COMBAT";
    case CombatTypes::COMBAT_MELEE: return "COMBAT_MELEE";
    case CombatTypes::COMBAT_RANGED: return "COMBAT_RANGED";
    case CombatTypes::COMBAT_BOMBARD: return "COMBAT_BOMBARD";
    case CombatTypes::COMBAT_AIR: return "COMBAT_AIR";
    case CombatTypes::COMBAT_ICBM: return "COMBAT_ICBM";
    case CombatTypes::COMBAT_RELIGIOUS: return "COMBAT_RELIGIOUS";
    default: return "Unknown";
    }
}

const char* Results::GetCombatVsName(CombatVersusTypes eType) {
    switch (eType) {
    case CombatVersusTypes::COMBAT_VS_UNKNOWN: return "COMBAT_VS_UNKNOWN";
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT: return "COMBAT_UNIT_VS_UNIT";
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT: return "COMBAT_UNIT_VS_DISTRICT";
    case CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT: return "COMBAT_DISTRICT_VS_UNIT";
    case CombatVersusTypes::COMBAT_DISTRICT_VS_DISTRICT: return "COMBAT_DISTRICT_VS_DISTRICT";
    case CombatVersusTypes::COMBAT_UNIT_VS_LOCATION: return "COMBAT_UNIT_VS_LOCATION";
    case CombatVersusTypes::COMBAT_DISTRICT_VS_LOCATION: return "COMBAT_DISTRICT_VS_LOCATION";
    default: return "Unknown";
    }
}

Results& Results::operator=(const Results& rhs) {
    m_kTargetLocation = rhs.m_kTargetLocation;
    m_kAltSourceLocation = rhs.m_kAltSourceLocation;
    m_eCombatType = rhs.m_eCombatType;
    m_bAttackerAdvances = rhs.m_bAttackerAdvances;
    m_bDefenderCaptured = rhs.m_bDefenderCaptured;
    m_bLocationPillaged = rhs.m_bLocationPillaged;
    m_bDefenderRetaliates = rhs.m_bDefenderRetaliates;
    m_bVisualize = rhs.m_bVisualize;
    m_bAttackedAdvancedVis = rhs.m_bAttackedAdvancedVis;
    m_eWMDType = rhs.m_eWMDType;
    m_iWMDStrikeRange = rhs.m_iWMDStrikeRange;
    m_eWMDStatus = rhs.m_eWMDStatus;
    m_eDefenseType = rhs.m_eDefenseType;
    for (int i = 0; i < MEMBER_COUNT; ++i) {
        m_pUnits[i] = rhs.m_pUnits[i];
        m_pDistricts[i] = rhs.m_pDistricts[i];
        m_kCombatMembers[i] = rhs.m_kCombatMembers[i];
    }
    m_iDamageMemberCount = rhs.m_iDamageMemberCount;
    for (int i = 0; i < m_iDamageMemberCount; ++i)
        m_kDamageMembers[i] = rhs.m_kDamageMembers[i];
    return *this;
}

const char* Results::GetDefenseName(DefenseTypes eType) {
    switch (eType) {
    case DefenseTypes::NO_DEFENSE: return "NO_DEFENSE";
    case DefenseTypes::DISTRICT_DEFENSE_OUTER: return "DISTRICT_DEFENSE_OUTER";
    case DefenseTypes::DISTRICT_DEFENSE_GARRISON: return "DISTRICT_DEFENSE_GARRISON";
    default: return "Unknown";
    }
}

const char* Results::GetCombatName() const { return GetCombatName(m_eCombatType); }

const char* Results::GetDefenseName() const { return GetDefenseName(m_eDefenseType); }

const char* Results::GetCombatVsName() const { return GetCombatVsName(GetVersusType()); }

} // namespace GameCore::Combat
