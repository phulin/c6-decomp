#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::District { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Localization { class String; }

#include "GameCore/Combat/CombatMemberTypes.hpp"
#include "GameCore/Combat/Member.hpp"
#include "GameCore/CombatTypes.hpp"
#include "GameCore/CombatVersusTypes.hpp"
#include "GameCore/DefenseTypes.hpp"
#include "GameCore/EraTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WMDStatus.hpp"
#include "GameCore/WMDTypes.hpp"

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
