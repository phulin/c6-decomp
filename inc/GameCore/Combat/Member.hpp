#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }

#include "GameCore/CombatSubTypes.hpp"
#include "GameCore/EraTypes.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"
#include "int16.hpp"
#include "uint16.hpp"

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
