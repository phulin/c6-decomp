#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Combat {

class Results {
public:
    // XP2 declaration 0x21678e0
    ~Results();
    // XP2 declaration 0x26acd10
    // DWARF: void AddPreviewText(GameCore::Combat::CombatMemberTypes memberType, GameCore::Combat::Member::PreviewTextType eType, const Localization::String & str);
    void AddPreviewText(GameCore::Combat::CombatMemberTypes memberType, xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eType, const xp2::Type<"Localization::String"> & str);
    // XP2 declaration 0x28e0480
    void SetWMDType(GameCore::WMDTypes eWMD);
    // XP2 declaration 0x28e0510
    GameCore::WMDTypes GetWMDType() const;
    // XP2 declaration 0x28e07e0
    void SetVisualizeCombat(bool bVisualize);
    // XP2 declaration 0x28e07f0
    void SetAttackerAdvancedVisualization(bool bAdvance);
    // XP2 declaration 0x28e09c0
    bool GetAttackerAdvancedVisualization() const;
    // XP2 declaration 0x28e0a30
    GameCore::WMDStatus GetWMDStatus() const;
    // XP2 declaration 0x28e3000
    GameCore::Combat::Results & operator=(const GameCore::Combat::Results & rhs);
    // XP2 declaration 0x28e3120
    void Clear();
    // XP2 declaration 0x28e3350
    // DWARF: void Write(Data::TypedVariantMap & kTo);
    void Write(xp2::Type<"Data::TypedVariantMap"> & kTo);
    // XP2 declaration 0x28e3660
    // DWARF: bool Read(const Data::TypedVariantMap & kFrom);
    bool Read(const xp2::Type<"Data::TypedVariantMap"> & kFrom);
    // XP2 declaration 0x28e39c0
    const char * GetMemberTypeName(GameCore::Combat::CombatMemberTypes eMemberType) const;
    // XP2 declaration 0x28e3ab0
    const char * GetCombatName() const;
    // XP2 declaration 0x28e3ac0
    static const char * GetCombatName(GameCore::CombatTypes eType);
    // XP2 declaration 0x28e3b50
    const char * GetDefenseName() const;
    // XP2 declaration 0x28e3b60
    static const char * GetDefenseName(GameCore::DefenseTypes eType);
    // XP2 declaration 0x28e3ba0
    const char * GetCombatVsName() const;
    // XP2 declaration 0x28e3bb0
    static const char * GetCombatVsName(GameCore::CombatVersusTypes eType);
    // XP2 declaration 0x28e3df0
    void SetLocation(const GameCore::PlotCoord * pkLocation);
    // XP2 declaration 0x28e3e00
    void SetAltSourceLocation(const GameCore::PlotCoord * pkLocation);
    // XP2 declaration 0x28e3e20
    void SetWMDStrikeRange(int iRange);
    // XP2 declaration 0x28e3e30
    void SetWMDStatus(GameCore::WMDStatus eWMDStatus);
private:
    xp2::Type<"GameCore::Unit::Instance *[4]"> m_pUnits;  // 0x0
    xp2::Type<"GameCore::District::Instance *[4]"> m_pDistricts;  // 0x20
    GameCore::PlotCoord m_kAltSourceLocation;  // 0x40
    GameCore::PlotCoord m_kTargetLocation;  // 0x48
    GameCore::CombatTypes m_eCombatType;  // 0x50
    GameCore::DefenseTypes m_eDefenseType;  // 0x54
    bool m_bAttackerAdvances;  // 0x58
    bool m_bDefenderRetaliates;  // 0x59
    bool m_bDefenderCaptured;  // 0x5a
    bool m_bLocationPillaged;  // 0x5b
    GameCore::WMDTypes m_eWMDType;  // 0x5c
    int m_iWMDStrikeRange;  // 0x60
    GameCore::WMDStatus m_eWMDStatus;  // 0x64
    bool m_bVisualize;  // 0x68
    bool m_bAttackedAdvancedVis;  // 0x69
    xp2::Type<"GameCore::Combat::Member[4]"> m_kCombatMembers;  // 0x70
    int m_iDamageMemberCount;  // 0x190
    xp2::Type<"GameCore::Combat::Member[50]"> m_kDamageMembers;  // 0x198
};

} // namespace xp2::GameCore::Combat
