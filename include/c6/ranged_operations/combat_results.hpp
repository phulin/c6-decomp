#pragma once

#include "xp2/types.hpp"

#include "c6/blocking.hpp"
#include "c6/combat.hpp"

#include <array>

namespace c6::ranged_operations {

using Hash = std::uint32_t;
using Id = std::int32_t;

struct Actor;
struct District;

enum class Type : Hash {
    none = UINT32_MAX, melee = 0x2ca3edd1, ranged = 0x2ec4ce4d,
    air = 0x46a0d8c5, bombard = 0x4fc9163d, religious = 0x5e2f7468, icbm = 0x61c414a2
};

enum class WMDStatus : Hash {
    none = 0xa629ecf7, no_attacker = 0x705bcd2e, incapable = 0xc014323a,
    intercepted = 0xf9a6f7ae, deployed = 0x1aac97de
};

enum class Slot : Hash { attacker, defender, interceptor, anti_air };

// The damage formulas use Q8 strengths and full-width temporaries. The member
// accessors store whole points and expose the signed low word of each statistic.
struct Member : combat::MemberDamage {
    Member();

    [[nodiscard]] bool IsValid() const;
    [[nodiscard]] bool IsUnit() const;
    [[nodiscard]] bool IsDistrict() const;
    [[nodiscard]] Id GetPlayer() const;
    [[nodiscard]] const NotificationTarget& GetID() const;
    [[nodiscard]] NotificationTarget GetUnitID() const;
    [[nodiscard]] NotificationTarget GetDistrictID() const;
    void SetID(const NotificationTarget&);
    void SetLocation(const PlotCoord&);
    [[nodiscard]] const PlotCoord& GetLocation() const;
    [[nodiscard]] Hash GetCombatSubType() const;
    void SetCombatSubType(Hash);
    [[nodiscard]] bool GetFlag(Hash) const;
    void SetFlag(Hash, bool);

    [[nodiscard]] Id GetDamageTo() const;
    [[nodiscard]] Id GetFinalDamageTo() const;
    [[nodiscard]] Id GetDamageFrom() const;
    [[nodiscard]] Id GetDefenseDamageTo() const;
    [[nodiscard]] Id GetFinalDefenseDamageTo() const;
    [[nodiscard]] Id GetMaxHitPoints() const;
    [[nodiscard]] Id GetMaxDefenseHitPoints() const;
    [[nodiscard]] Id GetExperience() const;
    [[nodiscard]] Id GetCombatStrength() const;
    [[nodiscard]] Id GetStrengthModifier() const;
    [[nodiscard]] Id GetEra() const;
    void SetDamageTo(Id);
    void SetFinalDamageTo(Id);
    void SetDamageFrom(Id);
    void SetDefenseDamageTo(Id);
    void SetFinalDefenseDamageTo(Id);
    void SetMaxHitPoints(Id);
    void SetMaxDefenseHitPoints(Id);
    void SetExperience(Id);
    void SetCombatStrength(Id);
    void SetStrengthModifier(Id);
    void SetEra(Id);

    void StoreHit(combat::MemberDamage);
    std::int16_t damage_from = 0, outer = 0, final_outer = 0;
    std::int16_t maximum = 0, outer_max = 0, xp = 0;
    Id era = -1;

private:
    NotificationTarget id;
    PlotCoord location;
    Hash sub_type;
    std::uint16_t flags;

public:
    class PreviewText;
    // XP2 declaration 0x2168350
    void Destruct();
    // XP2 declaration 0x26acd50
    // DWARF: void AddPreviewText(GameCore::Combat::Member::PreviewTextType eType, const Localization::String & str);
    void AddPreviewText(::xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eType, const ::xp2::Type<"Localization::String"> & str);
    // XP2 declaration 0x26acdf0
    // DWARF: GameCore::Combat::Member::PreviewText * FindPreviewText(GameCore::Combat::Member::PreviewTextType eType);
    ::xp2::Type<"GameCore::Combat::Member::PreviewText"> * FindPreviewText(::xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eType);
    // XP2 declaration 0x28e27b0
    void Clear();
    // XP2 declaration 0x28e27e0
    // DWARF: void Write(Data::TypedVariantMap & kTo);
    void Write(::xp2::Type<"Data::TypedVariantMap"> & kTo);
    // XP2 declaration 0x28e2cd0
    // DWARF: bool Read(const Data::TypedVariantMap & kFrom);
    bool Read(const ::xp2::Type<"Data::TypedVariantMap"> & kFrom);
    // XP2 declaration 0x28e3d10
    void SetID(const GameCore::Player::ComponentID * pid);
    // XP2 declaration 0x28e3d20
    void SetLocation(const GameCore::PlotCoord * pkLocation);
    // XP2 declaration 0x28e3da0
    GameCore::Combat::Member & Assign(const GameCore::Combat::Member &);
};

struct AirSupport {
    Actor* actor = nullptr;
    Member hit{};
    District* district = nullptr;
};

struct Results {
    Results();
    Results(Actor* source, Actor* target, District* site = nullptr,
            PlotCoord plot = PlotCoord::Default(), Type kind = Type::none);

    Actor* attacker = nullptr;
    Actor* defender = nullptr;
    District* district = nullptr;
    District* attacking_district = nullptr;
    PlotCoord alt_source = PlotCoord::Default(), location = PlotCoord::Default();
    Type type = Type::none;
    Hash defense_type = UINT32_MAX;
    bool advances = false, retaliates = true, captured = false, location_pillaged = false;
    bool individual_placement = false;
    bool district_major = false;
    Hash wmd = UINT32_MAX;
    WMDStatus wmd_status = WMDStatus::none;
    bool execution = true;

    Member attack{}, defense{};
    AirSupport interceptor{}, anti_air{};
    Id damage_member_count = 0;
    std::array<Member, 50> damage_members{};

    // Only the checked lookups and the member location overload accept an invalid slot.
    [[nodiscard]] const Member* GetCombatMember(Slot) const;
    [[nodiscard]] Member* EditCombatMember(Slot);
    [[nodiscard]] Actor* GetUnit(Slot) const;
    [[nodiscard]] District* GetDistrict(Slot) const;
    void SetUnit(Slot, Actor*);
    void SetDistrict(Slot, District*);
    void ClearSupportMembers();
    void SetDamageMemberCount(Id);
    [[nodiscard]] PlotCoord GetLocation(Slot) const;
    [[nodiscard]] const PlotCoord& GetLocation() const;
    void SetLocation(const PlotCoord&);
    [[nodiscard]] const PlotCoord& GetAltSourceLocation() const;
    void SetAltSourceLocation(const PlotCoord&);
    [[nodiscard]] Type GetType() const;
    void SetType(Type);
    [[nodiscard]] Hash GetVersusType() const;
    [[nodiscard]] Hash GetDefenseType() const;
    void SetDefenseType(Hash);
    [[nodiscard]] bool GetAttackIsRanged() const;
    [[nodiscard]] bool GetAttackIsBombard() const;
    [[nodiscard]] bool GetAttackerAdvances() const;
    [[nodiscard]] bool GetDefenderRetaliates() const;
    [[nodiscard]] bool GetLocationIsPillaged() const;
    void SetAttackerAdvances(bool);
    void SetDefenderRetaliates(bool);
    void SetDefenderCaptured(bool);
    void SetLocationIsPillaged(bool);

    [[nodiscard]] Id GetDamageTo(Slot) const;
    [[nodiscard]] Id GetFinalDamageTo(Slot) const;
    [[nodiscard]] Id GetDamageFrom(Slot) const;
    [[nodiscard]] Id GetDefenseDamageTo(Slot) const;
    [[nodiscard]] Id GetExperience(Slot) const;
    [[nodiscard]] Id GetCombatStrength(Slot) const;
    [[nodiscard]] Id GetStrengthModifier(Slot) const;
    void SetDamageTo(Slot, Id);
    void SetFinalDamageTo(Slot, Id);
    void SetDamageFrom(Slot, Id);
    void SetDefenseDamageTo(Slot, Id);
    void SetFinalDefenseDamageTo(Slot, Id);
    void SetMaxHitPoints(Slot, Id);
    void SetMaxDefenseHitPoints(Slot, Id);
    void SetExperience(Slot, Id);
    void SetCombatStrength(Slot, Id);
    void SetStrengthModifier(Slot, Id);
    void SetEra(Slot, Id);

public:
    // XP2 declaration 0x21678e0
    void Destruct();
    // XP2 declaration 0x26acd10
    // DWARF: void AddPreviewText(GameCore::Combat::CombatMemberTypes memberType, GameCore::Combat::Member::PreviewTextType eType, const Localization::String & str);
    void AddPreviewText(GameCore::Combat::CombatMemberTypes memberType, ::xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eType, const ::xp2::Type<"Localization::String"> & str);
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
    GameCore::Combat::Results & Assign(const GameCore::Combat::Results & rhs);
    // XP2 declaration 0x28e3120
    void Clear();
    // XP2 declaration 0x28e3350
    // DWARF: void Write(Data::TypedVariantMap & kTo);
    void Write(::xp2::Type<"Data::TypedVariantMap"> & kTo);
    // XP2 declaration 0x28e3660
    // DWARF: bool Read(const Data::TypedVariantMap & kFrom);
    bool Read(const ::xp2::Type<"Data::TypedVariantMap"> & kFrom);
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
};

} // namespace c6::ranged_operations

namespace c6::ranged_operations {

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
    Member::PreviewText & Assign(const Member::PreviewText &);
private:
    xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eType;  // 0x0
    xp2::Type<"GameCore::Combat::Member::PreviewText::StringArray"> aTextStrings;  // 0x8
};

} // namespace c6::ranged_operations
