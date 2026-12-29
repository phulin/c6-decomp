#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Combat {

enum CombatMemberTypes { MEMBER_ATTACKER = 0, MEMBER_DEFENDER = 1, MEMBER_INTERCEPTOR = 2, MEMBER_ANTI_AIR = 3, MEMBER_COUNT = 4, };

enum class CaptureResultTypes : int { CAPTURE_RESULT_FAILED = 0, CAPTURE_RESULT_CAPTURED = 1, CAPTURE_RESULT_RETREATED = 2, };

} // namespace GameCore::Combat

namespace Data { class TypedVariantMap; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint16.hpp"

namespace GameCore::Combat {

struct Member {
    struct PreviewText;
    enum PreviewTextType { TERRAIN = 0, MODIFIER = 1, PROMOTION = 2, OPPONENT = 3, ASSIST = 4, HEALTH = 5, DEFENSES = 6, INTERCEPTOR = 7, ANTI_AIR = 8, RESOURCES = 9, };
    enum MemberFlags { FLAG_WOULD_HAVE_DIED = 0, MAX_FLAGS = 16, };
    using PreviewTextList = eastl::list<GameCore::Combat::Member::PreviewText, eastl::allocator>;
    enum MemberType { MEMBER_UNIT = 0, MEMBER_DISTRICT = 1, };
    GameCore::Player::ComponentID m_ID;
    uint16 m_bfFlags;
    int16 m_iDamageFrom;
    int16 m_iDamageTo;
    int16 m_iFinalDamageTo;
    int16 m_iDefenseDamageTo;
    int16 m_iFinalDefenseDamageTo;
    int16 m_iMaxHitPoints;
    int16 m_iMaxDefenseHitPoints;
    int16 m_iExperienceChange;
    int16 m_iCombatStrength;
    int16 m_iStrengthModifier;
    GameCore::PlotCoord m_kLocation;
    GameCore::CombatSubTypes m_eCombatSubType;
    GameCore::EraTypes m_eEra;
    struct PreviewText {
        using StringArray = eastl::vector<Localization::String, eastl::allocator>;
        GameCore::Combat::Member::PreviewTextType eType;
        GameCore::Combat::Member::PreviewText::StringArray aTextStrings;
        PreviewText();
        // XP2 declaration 0x26aceb0
        PreviewText(GameCore::Combat::Member::PreviewTextType eTypeIn);
    };
    GameCore::Combat::Member::PreviewTextList m_CombatPreviewText;
    // XP2 declaration 0x28e3d60
    Member();
    // XP2 declaration 0x2100a00
    GameCore::PlayerTypes GetPlayer() const;
    // XP2 declaration 0x28e27b0
    void Clear();
    // XP2 declaration 0x243c650
    bool IsValid() const;
    // XP2 declaration 0x28e0820
    const GameCore::Player::ComponentID & GetID() const;
    // XP2 declaration 0x28e3e60
    void SetID(const GameCore::Player::ComponentID & id);
    // XP2 declaration 0x28e3d10
    void SetID(const GameCore::Player::ComponentID * pid);
    // XP2 declaration 0x28e0440
    bool GetFlag(GameCore::Combat::Member::MemberFlags eFlag) const;
    // XP2 declaration 0x28e05b0
    void SetFlag(GameCore::Combat::Member::MemberFlags eFlag, bool bValue);
    // XP2 declaration 0x2429c40
    bool IsUnit() const;
    // XP2 declaration 0x28e0540
    GameCore::Player::ComponentID GetUnitID() const;
    void SetUnitID(const GameCore::Player::ComponentID &);
    // XP2 declaration 0x28e3e80
    bool IsDistrict() const;
    // XP2 declaration 0x28e3eb0
    GameCore::Player::ComponentID GetDistrictID() const;
    void SetDistrictID(const GameCore::Player::ComponentID &);
    bool IsType(GameCore::Combat::Member::MemberType) const;
    // XP2 declaration 0x28e15b0
    int GetDamageFrom() const;
    // XP2 declaration 0x28e05f0
    void SetDamageFrom(int iDamageFrom);
    // XP2 declaration 0x2168330
    int GetDamageTo() const;
    // XP2 declaration 0x28e05d0
    void SetDamageTo(int iDamage);
    // XP2 declaration 0x2429c80
    int GetFinalDamageTo() const;
    // XP2 declaration 0x28e05e0
    void SetFinalDamageTo(int iFinalDamage);
    // XP2 declaration 0x2168340
    int GetDefenseDamageTo() const;
    // XP2 declaration 0x28e1560
    void SetDefenseDamageTo(int iDamage);
    // XP2 declaration 0x28e3c70
    int GetFinalDefenseDamageTo() const;
    // XP2 declaration 0x28e1570
    void SetFinalDefenseDamageTo(int iFinalDamage);
    // XP2 declaration 0x28e0830
    int GetCombatStrength() const;
    // XP2 declaration 0x28e1520
    void SetCombatStrength(int iCombatStrength);
    // XP2 declaration 0x28e0840
    int GetStrengthModifier() const;
    // XP2 declaration 0x28e1530
    void SetStrengthModifier(int iStrengthModifier);
    // XP2 declaration 0x2429c70
    int GetMaxHitPoints() const;
    // XP2 declaration 0x28e1540
    void SetMaxHitPoints(int iMaxHitPoints);
    // XP2 declaration 0x28e3c80
    int GetMaxDefenseHitPoints() const;
    // XP2 declaration 0x28e1580
    void SetMaxDefenseHitPoints(int iMaxDefenseHitPoints);
    // XP2 declaration 0x28e15a0
    int GetExperience() const;
    // XP2 declaration 0x28e1550
    void SetExperience(int iExperience);
    // XP2 declaration 0x28e3cd0
    GameCore::CombatSubTypes GetCombatSubType() const;
    // XP2 declaration 0x28e3d50
    void SetCombatSubType(GameCore::CombatSubTypes eCombatSubType);
    // XP2 declaration 0x28e3ce0
    GameCore::EraTypes GetEra() const;
    // XP2 declaration 0x28e1590
    void SetEra(GameCore::EraTypes eEra);
    // XP2 declaration 0x28e3cc0
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x28e3e70
    void SetLocation(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28e3d20
    void SetLocation(const GameCore::PlotCoord * pkLocation);
    const GameCore::Combat::Member::PreviewText * FindPreviewText(GameCore::Combat::Member::PreviewTextType) const;
    // XP2 declaration 0x26acdf0
    GameCore::Combat::Member::PreviewText * FindPreviewText(GameCore::Combat::Member::PreviewTextType eType);
    // XP2 declaration 0x26acd50
    void AddPreviewText(GameCore::Combat::Member::PreviewTextType eType, const Localization::String & str);
    // XP2 declaration 0x28e27e0
    void Write(::Data::TypedVariantMap & kTo);
    // XP2 declaration 0x28e2cd0
    bool Read(const ::Data::TypedVariantMap & kFrom);
};

// Linux XP2 RVA 0x26aceb0
inline Member::PreviewText::PreviewText(GameCore::Combat::Member::PreviewTextType eTypeIn)
    : eType(eTypeIn) {}

} // namespace GameCore::Combat

namespace Data { class TypedVariantMap; }
namespace GameCore::District { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Localization { class String; }

namespace GameCore::Combat {

class Results {
    enum Ranges { MAX_DAMAGE_MEMBER_COUNT = 50, };
protected:
    GameCore::Unit::Instance * m_pUnits[4];
    GameCore::District::Instance * m_pDistricts[4];
    GameCore::PlotCoord m_kAltSourceLocation;
    GameCore::PlotCoord m_kTargetLocation;
    GameCore::CombatTypes m_eCombatType;
    GameCore::DefenseTypes m_eDefenseType;
    bool m_bAttackerAdvances;
    bool m_bDefenderRetaliates;
    bool m_bDefenderCaptured;
    bool m_bLocationPillaged;
    GameCore::WMDTypes m_eWMDType;
    int m_iWMDStrikeRange;
    GameCore::WMDStatus m_eWMDStatus;
    bool m_bVisualize;
    bool m_bAttackedAdvancedVis;
    GameCore::Combat::Member m_kCombatMembers[4];
    int m_iDamageMemberCount;
    GameCore::Combat::Member m_kDamageMembers[50];
public:
    // XP2 declaration 0x28e2eb0
    Results();
    // XP2 declaration 0x28e3000
    GameCore::Combat::Results & operator=(const GameCore::Combat::Results & rhs);
    // XP2 declaration 0x21009d0
    GameCore::Unit::Instance * GetUnit(GameCore::Combat::CombatMemberTypes memberType) const;
    // XP2 declaration 0x28e31d0
    void SetUnit(GameCore::Combat::CombatMemberTypes memberType, GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x28e3280
    GameCore::District::Instance * GetDistrict(GameCore::Combat::CombatMemberTypes memberType) const;
    // XP2 declaration 0x28e3910
    void SetDistrict(GameCore::Combat::CombatMemberTypes memberType, GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x2100a10
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x28e3a70
    GameCore::PlotCoord GetLocation(GameCore::Combat::CombatMemberTypes memberType) const;
    // XP2 declaration 0x21b9920
    void SetLocation(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28e3df0
    void SetLocation(const GameCore::PlotCoord * pkLocation);
    // XP2 declaration 0x28e07d0
    const GameCore::PlotCoord & GetAltSourceLocation() const;
    // XP2 declaration 0x28e0490
    void SetAltSourceLocation(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x28e3e00
    void SetAltSourceLocation(const GameCore::PlotCoord * pkLocation);
    // XP2 declaration 0x21b9930
    GameCore::CombatTypes GetType() const;
    // XP2 declaration 0x26de520
    void SetType(GameCore::CombatTypes eType);
    // XP2 declaration 0x28e32b0
    GameCore::CombatVersusTypes GetVersusType() const;
    // XP2 declaration 0x28e09b0
    bool GetAttackerAdvances() const;
    // XP2 declaration 0x28e06f0
    void SetAttackerAdvances(bool bAdvance);
    // XP2 declaration 0x28e0a20
    bool GetDefenderRetaliates() const;
    // XP2 declaration 0x28e0700
    void SetDefenderRetaliates(bool bRetaliate);
    // XP2 declaration 0x28e0a00
    bool GetAttackIsRanged() const;
    // XP2 declaration 0x28e0a10
    bool GetAttackIsBombard() const;
    bool GetAttackIsMelee() const;
    bool GetDefenderCaptured() const;
    // XP2 declaration 0x28e3e10
    void SetDefenderCaptured(bool bDefenderCaptured);
    // XP2 declaration 0x28e0a40
    bool GetLocationIsPillaged() const;
    // XP2 declaration 0x28e07c0
    void SetLocationIsPillaged(bool bIsPillaged);
    // XP2 declaration 0x28e0510
    GameCore::WMDTypes GetWMDType() const;
    // XP2 declaration 0x28e0480
    void SetWMDType(GameCore::WMDTypes eWMD);
    int GetWMDStrikeRange() const;
    // XP2 declaration 0x28e3e20
    void SetWMDStrikeRange(int iRange);
    // XP2 declaration 0x28e0a30
    GameCore::WMDStatus GetWMDStatus() const;
    // XP2 declaration 0x28e3e30
    void SetWMDStatus(GameCore::WMDStatus eWMDStatus);
    // XP2 declaration 0x28e09e0
    int GetDamageFrom(GameCore::Combat::CombatMemberTypes memberType) const;
    // XP2 declaration 0x28e0630
    void SetDamageFrom(GameCore::Combat::CombatMemberTypes memberType, int iDamage);
    // XP2 declaration 0x21678a0
    int GetDamageTo(GameCore::Combat::CombatMemberTypes memberType) const;
    // XP2 declaration 0x28e0610
    void SetDamageTo(GameCore::Combat::CombatMemberTypes memberType, int iDamage);
    // XP2 declaration 0x265afe0
    int GetFinalDamageTo(GameCore::Combat::CombatMemberTypes memberType) const;
    // XP2 declaration 0x28e0650
    void SetFinalDamageTo(GameCore::Combat::CombatMemberTypes memberType, int iFinalDamage);
    // XP2 declaration 0x21678c0
    int GetDefenseDamageTo(GameCore::Combat::CombatMemberTypes memberType) const;
    // XP2 declaration 0x28e0710
    void SetDefenseDamageTo(GameCore::Combat::CombatMemberTypes memberType, int iDamage);
    int GetFinalDefenseDamageTo(GameCore::Combat::CombatMemberTypes) const;
    // XP2 declaration 0x28e0730
    void SetFinalDefenseDamageTo(GameCore::Combat::CombatMemberTypes memberType, int iFinalDamage);
    int GetMaxHitPoints(GameCore::Combat::CombatMemberTypes) const;
    // XP2 declaration 0x28e06b0
    void SetMaxHitPoints(GameCore::Combat::CombatMemberTypes memberType, int iMaxHitPoints);
    int GetMaxDefenseHitPoints(GameCore::Combat::CombatMemberTypes) const;
    // XP2 declaration 0x28e0760
    void SetMaxDefenseHitPoints(GameCore::Combat::CombatMemberTypes memberType, int iMaxDefenseHitPoints);
    // XP2 declaration 0x28e1320
    int GetCombatStrength(GameCore::Combat::CombatMemberTypes memberType) const;
    // XP2 declaration 0x28e0670
    void SetCombatStrength(GameCore::Combat::CombatMemberTypes memberType, int iCombatStrength);
    // XP2 declaration 0x28e1340
    int GetStrengthModifier(GameCore::Combat::CombatMemberTypes memberType) const;
    // XP2 declaration 0x28e0690
    void SetStrengthModifier(GameCore::Combat::CombatMemberTypes memberType, int iStrengthModifier);
    // XP2 declaration 0x28e0970
    int GetExperience(GameCore::Combat::CombatMemberTypes memberType) const;
    // XP2 declaration 0x28e06d0
    void SetExperience(GameCore::Combat::CombatMemberTypes memberType, int iExperience);
    GameCore::EraTypes GetEra(GameCore::Combat::CombatMemberTypes) const;
    // XP2 declaration 0x28e0780
    void SetEra(GameCore::Combat::CombatMemberTypes memberType, GameCore::EraTypes kEra);
    const GameCore::Combat::Member::PreviewText * FindPreviewText(GameCore::Combat::CombatMemberTypes, GameCore::Combat::Member::PreviewTextType) const;
    GameCore::Combat::Member::PreviewText * FindPreviewText(GameCore::Combat::CombatMemberTypes, GameCore::Combat::Member::PreviewTextType);
    // XP2 declaration 0x26acd10
    void AddPreviewText(GameCore::Combat::CombatMemberTypes memberType, GameCore::Combat::Member::PreviewTextType eType, const Localization::String & str);
    bool GetVisualizeCombat() const;
    // XP2 declaration 0x28e07e0
    void SetVisualizeCombat(bool bVisualize);
    // XP2 declaration 0x28e09c0
    bool GetAttackerAdvancedVisualization() const;
    // XP2 declaration 0x28e07f0
    void SetAttackerAdvancedVisualization(bool bAdvance);
    // XP2 declaration 0x28e09d0
    GameCore::DefenseTypes GetDefenseType() const;
    // XP2 declaration 0x28e0750
    void SetDefenseType(GameCore::DefenseTypes eDefenseType);
    // XP2 declaration 0x28e0520
    GameCore::Combat::Member * EditCombatMember(GameCore::Combat::CombatMemberTypes memberType);
    // XP2 declaration 0x21009e0
    const GameCore::Combat::Member * GetCombatMember(GameCore::Combat::CombatMemberTypes memberType) const;
    GameCore::Combat::Member * GetDamageMembers();
    const GameCore::Combat::Member * GetDamageMembers() const;
    int GetDamageMemberCount() const;
    int GetMaxDamageMemberCount() const;
    // XP2 declaration 0x28e3290
    void SetDamageMemberCount(int iDamageMemberCount);
    // XP2 declaration 0x28e3120
    void Clear();
    // XP2 declaration 0x28e31b0
    void ClearSupportMembers();
    // XP2 declaration 0x28e3350
    void Write(::Data::TypedVariantMap & kTo);
    // XP2 declaration 0x28e3660
    bool Read(const ::Data::TypedVariantMap & kFrom);
    // XP2 declaration 0x28e39c0
    const char * GetMemberTypeName(GameCore::Combat::CombatMemberTypes eMemberType) const;
    // XP2 declaration 0x28e3ab0
    const char * GetCombatName() const;
    // XP2 declaration 0x28e3ac0
    static const char * GetCombatName(GameCore::CombatTypes eType);
    // XP2 declaration 0x28e3ba0
    const char * GetCombatVsName() const;
    // XP2 declaration 0x28e3bb0
    static const char * GetCombatVsName(GameCore::CombatVersusTypes eType);
    // XP2 declaration 0x28e3b50
    const char * GetDefenseName() const;
    // XP2 declaration 0x28e3b60
    static const char * GetDefenseName(GameCore::DefenseTypes eType);
};

// Linux XP2 RVA 0x28e0820
inline const Player::ComponentID& Member::GetID() const { return m_ID; }

// Linux XP2 RVA 0x28e0440
inline bool Member::GetFlag(Member::MemberFlags eFlag) const {
    return static_cast<unsigned>(eFlag) < static_cast<unsigned>(MAX_FLAGS) &&
           (m_bfFlags & (1u << eFlag));
}

// Linux XP2 RVA 0x2100a00
inline PlayerTypes Member::GetPlayer() const { return m_ID.GetOwner(); }

// Linux XP2 RVA 0x2429c70
inline int Member::GetMaxHitPoints() const { return m_iMaxHitPoints; }

// Linux XP2 RVA 0x2429c80
inline int Member::GetFinalDamageTo() const { return m_iFinalDamageTo; }

// Linux XP2 RVA 0x28e05d0
inline void Member::SetDamageTo(int iDamage) { m_iDamageTo = static_cast<int16>(iDamage); }

// Linux XP2 RVA 0x28e05e0
inline void Member::SetFinalDamageTo(int iFinalDamage) { m_iFinalDamageTo = static_cast<int16>(iFinalDamage); }

// Linux XP2 RVA 0x28e05f0
inline void Member::SetDamageFrom(int iDamageFrom) { m_iDamageFrom = static_cast<int16>(iDamageFrom); }

} // namespace GameCore::Combat

inline void GameCore::Combat::Member::SetEra(GameCore::EraTypes value) { this->m_eEra = value; }
inline const GameCore::PlotCoord & GameCore::Combat::Member::GetLocation() const { return m_kLocation; }
namespace GameCore::Combat {
inline Member::Member()
    : m_bfFlags(0), m_iDamageFrom(0), m_iDamageTo(0), m_iFinalDamageTo(0),
      m_iDefenseDamageTo(0), m_iFinalDefenseDamageTo(0), m_iMaxHitPoints(0),
      m_iMaxDefenseHitPoints(0), m_iExperienceChange(0),
      m_eCombatSubType(CombatSubTypes::NO_COMBAT_SUB_TYPE), m_eEra(EraTypes::NO_ERA) {}
}

namespace GameCore::Combat {
inline bool Member::IsValid() const { return m_ID.IsValid(); }
}
namespace GameCore::Combat {
inline bool Member::IsUnit() const { return IsValid() && m_ID.GetType() == Player::ComponentID::UNIT; }
}
namespace GameCore::Combat {
inline Player::ComponentID Member::GetUnitID() const { return IsUnit() ? m_ID : Player::ComponentID(); }
}
namespace GameCore::Combat {
inline bool Member::IsDistrict() const { return IsValid() && m_ID.GetType() == Player::ComponentID::DISTRICT; }
}
namespace GameCore::Combat {
inline Player::ComponentID Member::GetDistrictID() const { return IsDistrict() ? m_ID : Player::ComponentID(); }
}
namespace GameCore::Combat {
inline void Member::SetFlag(Member::MemberFlags eFlag, bool bValue) {
    if (static_cast<unsigned>(eFlag) >= static_cast<unsigned>(MAX_FLAGS)) return;
    m_bfFlags &= ~(1 << eFlag);
    m_bfFlags |= bValue << eFlag;
}
}
namespace GameCore::Combat {
inline int Member::GetDamageFrom() const { return m_iDamageFrom; }
}
namespace GameCore::Combat {
inline int Member::GetDefenseDamageTo() const { return m_iDefenseDamageTo; }
}
namespace GameCore::Combat {
inline void Member::SetDefenseDamageTo(int iDamage) { m_iDefenseDamageTo = static_cast<int16>(iDamage); }
}
namespace GameCore::Combat {
inline void Member::SetFinalDefenseDamageTo(int iFinalDamage) { m_iFinalDefenseDamageTo = static_cast<int16>(iFinalDamage); }
}
namespace GameCore::Combat {
inline void Member::SetCombatStrength(int iCombatStrength) { m_iCombatStrength = static_cast<int16>(iCombatStrength); }
}
namespace GameCore::Combat {
inline void Member::SetStrengthModifier(int iStrengthModifier) {
    m_iStrengthModifier = static_cast<int16>(iStrengthModifier);
}
}
namespace GameCore::Combat {
inline void Member::SetMaxHitPoints(int iMaxHitPoints) { m_iMaxHitPoints = static_cast<int16>(iMaxHitPoints); }
}
namespace GameCore::Combat {
inline void Member::SetMaxDefenseHitPoints(int iMaxDefenseHitPoints) {
    m_iMaxDefenseHitPoints = static_cast<int16>(iMaxDefenseHitPoints);
}
}
namespace GameCore::Combat {
inline int Member::GetExperience() const { return m_iExperienceChange; }
}
namespace GameCore::Combat {
inline void Member::SetExperience(int iExperience) { m_iExperienceChange = static_cast<int16>(iExperience); }
}
inline GameCore::CombatSubTypes GameCore::Combat::Member::GetCombatSubType() const { return m_eCombatSubType; }
inline void GameCore::Combat::Member::SetCombatSubType(GameCore::CombatSubTypes value) { this->m_eCombatSubType = value; }
inline GameCore::EraTypes GameCore::Combat::Member::GetEra() const { return m_eEra; }
namespace GameCore::Combat {
inline void Member::SetID(const Player::ComponentID& id) { m_ID = id; }
}
namespace GameCore::Combat {
inline void Member::SetID(const Player::ComponentID* pid) { if (pid) m_ID = *pid; }
}
namespace GameCore::Combat {
inline void Member::SetLocation(const PlotCoord& kLocation) { m_kLocation = kLocation; }
}
namespace GameCore::Combat {
inline void Member::SetLocation(const PlotCoord* pkLocation) { if (pkLocation) m_kLocation = *pkLocation; }
}
namespace GameCore::Combat {
inline Member::PreviewText* Member::FindPreviewText(Member::PreviewTextType eType) {
    for (auto& group : m_CombatPreviewText)
        if (group.eType == eType) return &group;
    return nullptr;
}
}
namespace GameCore::Combat {
inline int Member::GetFinalDefenseDamageTo() const { return m_iFinalDefenseDamageTo; }
}
namespace GameCore::Combat {
inline int Member::GetMaxDefenseHitPoints() const { return m_iMaxDefenseHitPoints; }
}
namespace GameCore::Combat {
inline void Member::AddPreviewText(PreviewTextType type, const Localization::String& str) {
    if (str.IsEmpty()) return;
    if (auto* group = FindPreviewText(type)) {
        group->aTextStrings.push_back(str);
        return;
    }

    m_CombatPreviewText.push_back(static_cast<const PreviewText&>(PreviewText(type)));
    m_CombatPreviewText.back().aTextStrings.push_back(str);
}
}

namespace GameCore::Combat {

// Linux XP2 RVA 0x2168330
inline int Member::GetDamageTo() const { return m_iDamageTo; }

// Linux XP2 RVA 0x28e0830
inline int Member::GetCombatStrength() const { return m_iCombatStrength; }

// Linux XP2 RVA 0x28e0840
inline int Member::GetStrengthModifier() const { return m_iStrengthModifier; }

// Linux XP2 RVA 0x21009d0
inline Unit::Instance* Results::GetUnit(CombatMemberTypes memberType) const {
    return m_pUnits[memberType];
}

// Linux XP2 RVA 0x21009e0
inline const Member* Results::GetCombatMember(CombatMemberTypes memberType) const {
    return static_cast<unsigned>(memberType) < MEMBER_COUNT ? &m_kCombatMembers[memberType] : nullptr;
}

// Linux XP2 RVA 0x2100a10
inline const PlotCoord& Results::GetLocation() const {
    return m_kTargetLocation;
}

// Linux XP2 RVA 0x21b9920
inline void Results::SetLocation(const PlotCoord& kLocation) {
    m_kTargetLocation = kLocation;
}

// Linux XP2 RVA 0x26de520
inline void Results::SetType(GameCore::CombatTypes value) {
    this->m_eCombatType = value;
}

// Linux XP2 RVA 0x28e0480
inline void Results::SetWMDType(GameCore::WMDTypes value) {
    this->m_eWMDType = value;
}

// Linux XP2 RVA 0x28e0490
inline void Results::SetAltSourceLocation(const PlotCoord& kLocation) {
    m_kAltSourceLocation = kLocation;
}

// Linux XP2 RVA 0x28e06f0
inline void Results::SetAttackerAdvances(bool value) {
    m_bAttackerAdvances = value;
}

// Linux XP2 RVA 0x28e0700
inline void Results::SetDefenderRetaliates(bool value) {
    m_bDefenderRetaliates = value;
}

// Linux XP2 RVA 0x28e0610
inline void Results::SetDamageTo(CombatMemberTypes memberType, int iDamage) {
    m_kCombatMembers[memberType].SetDamageTo(iDamage);
}

// Linux XP2 RVA 0x28e0630
inline void Results::SetDamageFrom(CombatMemberTypes memberType, int iDamage) {
    m_kCombatMembers[memberType].SetDamageFrom(iDamage);
}

// Linux XP2 RVA 0x28e0650
inline void Results::SetFinalDamageTo(CombatMemberTypes memberType, int iFinalDamage) {
    m_kCombatMembers[memberType].SetFinalDamageTo(iFinalDamage);
}

// Linux XP2 RVA 0x21b9930
inline CombatTypes Results::GetType() const { return m_eCombatType; }

// Linux XP2 RVA 0x28e0a00
inline bool Results::GetAttackIsRanged() const { return m_eCombatType == CombatTypes::COMBAT_RANGED; }

// Linux XP2 RVA 0x28e0a10
inline bool Results::GetAttackIsBombard() const { return m_eCombatType == CombatTypes::COMBAT_BOMBARD; }

// Linux XP2 RVA 0x28e0a20
inline bool Results::GetDefenderRetaliates() const { return m_bDefenderRetaliates; }

} // namespace GameCore::Combat

inline const GameCore::PlotCoord & GameCore::Combat::Results::GetAltSourceLocation() const { return m_kAltSourceLocation; }
inline bool GameCore::Combat::Results::GetAttackerAdvances() const { return m_bAttackerAdvances; }
inline bool GameCore::Combat::Results::GetLocationIsPillaged() const { return m_bLocationPillaged; }
inline void GameCore::Combat::Results::SetLocationIsPillaged(bool value) { this->m_bLocationPillaged = value; }
inline GameCore::WMDTypes GameCore::Combat::Results::GetWMDType() const { return m_eWMDType; }
inline GameCore::WMDStatus GameCore::Combat::Results::GetWMDStatus() const { return m_eWMDStatus; }
inline void GameCore::Combat::Results::SetWMDStatus(GameCore::WMDStatus value) { this->m_eWMDStatus = value; }
inline void GameCore::Combat::Results::SetVisualizeCombat(bool value) { this->m_bVisualize = value; }
inline bool GameCore::Combat::Results::GetAttackerAdvancedVisualization() const { return m_bAttackedAdvancedVis; }
inline void GameCore::Combat::Results::SetAttackerAdvancedVisualization(bool value) { this->m_bAttackedAdvancedVis = value; }
inline GameCore::DefenseTypes GameCore::Combat::Results::GetDefenseType() const { return m_eDefenseType; }
inline void GameCore::Combat::Results::SetDefenseType(GameCore::DefenseTypes value) { this->m_eDefenseType = value; }
namespace GameCore::Combat {
inline Member* Results::EditCombatMember(CombatMemberTypes memberType) {
    return static_cast<unsigned>(memberType) < MEMBER_COUNT ? &m_kCombatMembers[memberType] : nullptr;
}
}
namespace GameCore::Combat {
inline const char* Results::GetCombatName(CombatTypes eType) {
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
}
namespace GameCore::Combat {
inline const char* Results::GetCombatVsName(CombatVersusTypes eType) {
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
}
namespace GameCore::Combat {
inline void Results::AddPreviewText(CombatMemberTypes memberType, Member::PreviewTextType eType,
        const Localization::String& str) {
    m_kCombatMembers[memberType].AddPreviewText(eType, str);
}
}
namespace GameCore::Combat {
inline int Results::GetDamageFrom(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetDamageFrom();
}
}
namespace GameCore::Combat {
inline int Results::GetDefenseDamageTo(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetDefenseDamageTo();
}
}
namespace GameCore::Combat {
inline void Results::SetDefenseDamageTo(CombatMemberTypes memberType, int iDamage) {
    m_kCombatMembers[memberType].SetDefenseDamageTo(iDamage);
}
}
namespace GameCore::Combat {
inline void Results::SetFinalDefenseDamageTo(CombatMemberTypes memberType, int iFinalDamage) {
    m_kCombatMembers[memberType].SetFinalDefenseDamageTo(iFinalDamage);
}
}
namespace GameCore::Combat {
inline void Results::SetMaxHitPoints(CombatMemberTypes memberType, int iMaxHitPoints) {
    m_kCombatMembers[memberType].SetMaxHitPoints(iMaxHitPoints);
}
}
namespace GameCore::Combat {
inline void Results::SetMaxDefenseHitPoints(CombatMemberTypes memberType, int iMaxDefenseHitPoints) {
    m_kCombatMembers[memberType].SetMaxDefenseHitPoints(iMaxDefenseHitPoints);
}
}
namespace GameCore::Combat {
inline int Results::GetCombatStrength(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetCombatStrength();
}
}
namespace GameCore::Combat {
inline void Results::SetCombatStrength(CombatMemberTypes memberType, int iCombatStrength) {
    m_kCombatMembers[memberType].SetCombatStrength(iCombatStrength);
}
}
namespace GameCore::Combat {
inline int Results::GetStrengthModifier(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetStrengthModifier();
}
}
namespace GameCore::Combat {
inline void Results::SetStrengthModifier(CombatMemberTypes memberType, int iStrengthModifier) {
    m_kCombatMembers[memberType].SetStrengthModifier(iStrengthModifier);
}
}
namespace GameCore::Combat {
inline int Results::GetExperience(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetExperience();
}
}
namespace GameCore::Combat {
inline void Results::SetExperience(CombatMemberTypes memberType, int iExperience) {
    m_kCombatMembers[memberType].SetExperience(iExperience);
}
}
namespace GameCore::Combat {
inline void Results::SetEra(CombatMemberTypes memberType, EraTypes kEra) { m_kCombatMembers[memberType].SetEra(kEra); }
}
inline void GameCore::Combat::Results::SetDefenderCaptured(bool value) { this->m_bDefenderCaptured = value; }
inline void GameCore::Combat::Results::SetWMDStrikeRange(int value) { this->m_iWMDStrikeRange = value; }

namespace GameCore::Combat {
inline Results& Results::operator=(const Results& rhs) {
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
}

namespace GameCore::Combat {
inline void Results::SetLocation(const PlotCoord* pkLocation) { if (pkLocation) m_kTargetLocation = *pkLocation; }
}
namespace GameCore::Combat {
inline void Results::SetAltSourceLocation(const PlotCoord* pkLocation) {
    if (pkLocation) m_kAltSourceLocation = *pkLocation;
}
}

namespace GameCore::Combat {
inline const char* Results::GetDefenseName(DefenseTypes eType) {
    switch (eType) {
    case DefenseTypes::NO_DEFENSE: return "NO_DEFENSE";
    case DefenseTypes::DISTRICT_DEFENSE_OUTER: return "DISTRICT_DEFENSE_OUTER";
    case DefenseTypes::DISTRICT_DEFENSE_GARRISON: return "DISTRICT_DEFENSE_GARRISON";
    default: return "Unknown";
    }
}
}
namespace GameCore::Combat {
inline const char* Results::GetCombatName() const { return GetCombatName(m_eCombatType); }
}
namespace GameCore::Combat {
inline const char* Results::GetDefenseName() const { return GetDefenseName(m_eDefenseType); }
}
namespace GameCore::Combat {
inline const char* Results::GetCombatVsName() const { return GetCombatVsName(GetVersusType()); }
}

namespace GameCore::Combat {

// Linux XP2 RVA 0x21678a0
inline int Results::GetDamageTo(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetDamageTo();
}

// Linux XP2 RVA 0x265afe0
inline int Results::GetFinalDamageTo(CombatMemberTypes memberType) const {
    return m_kCombatMembers[memberType].GetFinalDamageTo();
}

} // namespace GameCore::Combat
