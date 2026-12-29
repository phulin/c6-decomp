#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Combat {

enum CombatMemberTypes { MEMBER_ATTACKER = 0, MEMBER_DEFENDER = 1, MEMBER_INTERCEPTOR = 2, MEMBER_ANTI_AIR = 3, MEMBER_COUNT = 4, };

} // namespace GameCore::Combat

namespace GameCore::Combat {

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

} // namespace GameCore::Combat

namespace GameCore::Combat {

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

} // namespace GameCore::Combat
