#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Combat {

class Member {
public:
    class PreviewText;
    // XP2 declaration 0x2168350
    ~Member();
    // XP2 declaration 0x26acd50
    // DWARF: void AddPreviewText(GameCore::Combat::Member::PreviewTextType eType, const Localization::String & str);
    void AddPreviewText(xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eType, const xp2::Type<"Localization::String"> & str);
    // XP2 declaration 0x26acdf0
    // DWARF: GameCore::Combat::Member::PreviewText * FindPreviewText(GameCore::Combat::Member::PreviewTextType eType);
    xp2::Type<"GameCore::Combat::Member::PreviewText"> * FindPreviewText(xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eType);
    // XP2 declaration 0x28e27b0
    void Clear();
    // XP2 declaration 0x28e27e0
    // DWARF: void Write(Data::TypedVariantMap & kTo);
    void Write(xp2::Type<"Data::TypedVariantMap"> & kTo);
    // XP2 declaration 0x28e2cd0
    // DWARF: bool Read(const Data::TypedVariantMap & kFrom);
    bool Read(const xp2::Type<"Data::TypedVariantMap"> & kFrom);
    // XP2 declaration 0x28e3d10
    void SetID(const GameCore::Player::ComponentID * pid);
    // XP2 declaration 0x28e3d20
    void SetLocation(const GameCore::PlotCoord * pkLocation);
    // XP2 declaration 0x28e3da0
    GameCore::Combat::Member & operator=(const GameCore::Combat::Member &);
private:
    xp2::Type<"GameCore::Player::ComponentID"> m_ID;  // 0x0
    uint16_t m_bfFlags;  // 0x8
    int16_t m_iDamageFrom;  // 0xa
    int16_t m_iDamageTo;  // 0xc
    int16_t m_iFinalDamageTo;  // 0xe
    int16_t m_iDefenseDamageTo;  // 0x10
    int16_t m_iFinalDefenseDamageTo;  // 0x12
    int16_t m_iMaxHitPoints;  // 0x14
    int16_t m_iMaxDefenseHitPoints;  // 0x16
    int16_t m_iExperienceChange;  // 0x18
    int16_t m_iCombatStrength;  // 0x1a
    int16_t m_iStrengthModifier;  // 0x1c
    GameCore::PlotCoord m_kLocation;  // 0x20
    GameCore::CombatSubTypes m_eCombatSubType;  // 0x28
    GameCore::EraTypes m_eEra;  // 0x2c
    xp2::Type<"GameCore::Combat::Member::PreviewTextList"> m_CombatPreviewText;  // 0x30
};

class Member::PreviewText {
public:
    // XP2 declaration 0x21683e0
    ~PreviewText();
    // XP2 declaration 0x26aceb0
    // DWARF: PreviewText(GameCore::Combat::Member::PreviewTextType eTypeIn);
    PreviewText(xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eTypeIn);
    // XP2 declaration 0x26ad350
    PreviewText(const Member::PreviewText &);
    // XP2 declaration 0x28e40a0
    Member::PreviewText & operator=(const Member::PreviewText &);
private:
    xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eType;  // 0x0
    xp2::Type<"GameCore::Combat::Member::PreviewText::StringArray"> aTextStrings;  // 0x8
};

} // namespace xp2::GameCore::Combat
