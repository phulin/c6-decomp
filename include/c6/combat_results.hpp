#pragma once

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

#if 0 // XP2 scaffold
// GameCore::Combat::Member
public:
    // XP2 declaration 0x2168350
    ~Member();
    // XP2 declaration 0x28e3da0
    GameCore::Combat::Member & operator=(const GameCore::Combat::Member &);
    // XP2 declaration 0x28e27b0
    void Clear();
    // XP2 declaration 0x28e3d10
    void SetID(const GameCore::Player::ComponentID * pid);
    // No separate body
    void SetUnitID(const GameCore::Player::ComponentID &);
    // No separate body
    void SetDistrictID(const GameCore::Player::ComponentID &);
    // No separate body
    bool IsType(c6::ranged_operations::Member::MemberType) const;
    // XP2 declaration 0x28e3d20
    void SetLocation(const GameCore::PlotCoord * pkLocation);
    // No separate body
    const c6::ranged_operations::Member::PreviewText * FindPreviewText(c6::ranged_operations::Member::PreviewTextType) const;
    // XP2 declaration 0x26acdf0
    c6::ranged_operations::Member::PreviewText * FindPreviewText(c6::ranged_operations::Member::PreviewTextType eType);
    // XP2 declaration 0x26acd50
    void AddPreviewText(c6::ranged_operations::Member::PreviewTextType eType, const Localization::String & str);
    // XP2 declaration 0x28e27e0
    void Write(Data::TypedVariantMap & kTo);
    // XP2 declaration 0x28e2cd0
    bool Read(const Data::TypedVariantMap & kFrom);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Combat::Results
public:
    // XP2 declaration 0x21678e0
    ~Results();
    // XP2 declaration 0x28e3000
    GameCore::Combat::Results & operator=(const GameCore::Combat::Results & rhs);
    // XP2 declaration 0x28e3df0
    void SetLocation(const GameCore::PlotCoord * pkLocation);
    // XP2 declaration 0x28e3e00
    void SetAltSourceLocation(const GameCore::PlotCoord * pkLocation);
    // No separate body
    bool GetAttackIsMelee() const;
    // No separate body
    bool GetDefenderCaptured() const;
    // XP2 declaration 0x28e0510
    GameCore::WMDTypes GetWMDType() const;
    // XP2 declaration 0x28e0480
    void SetWMDType(GameCore::WMDTypes eWMD);
    // No separate body
    int GetWMDStrikeRange() const;
    // XP2 declaration 0x28e3e20
    void SetWMDStrikeRange(int iRange);
    // XP2 declaration 0x28e0a30
    GameCore::WMDStatus GetWMDStatus() const;
    // XP2 declaration 0x28e3e30
    void SetWMDStatus(GameCore::WMDStatus eWMDStatus);
    // No separate body
    int GetFinalDefenseDamageTo(GameCore::Combat::CombatMemberTypes) const;
    // No separate body
    int GetMaxHitPoints(GameCore::Combat::CombatMemberTypes) const;
    // No separate body
    int GetMaxDefenseHitPoints(GameCore::Combat::CombatMemberTypes) const;
    // No separate body
    GameCore::EraTypes GetEra(GameCore::Combat::CombatMemberTypes) const;
    // No separate body
    const GameCore::Combat::Member::PreviewText * FindPreviewText(GameCore::Combat::CombatMemberTypes, GameCore::Combat::Member::PreviewTextType) const;
    // No separate body
    GameCore::Combat::Member::PreviewText * FindPreviewText(GameCore::Combat::CombatMemberTypes, GameCore::Combat::Member::PreviewTextType);
    // XP2 declaration 0x26acd10
    void AddPreviewText(GameCore::Combat::CombatMemberTypes memberType, GameCore::Combat::Member::PreviewTextType eType, const Localization::String & str);
    // No separate body
    bool GetVisualizeCombat() const;
    // XP2 declaration 0x28e07e0
    void SetVisualizeCombat(bool bVisualize);
    // XP2 declaration 0x28e09c0
    bool GetAttackerAdvancedVisualization() const;
    // XP2 declaration 0x28e07f0
    void SetAttackerAdvancedVisualization(bool bAdvance);
    // No separate body
    GameCore::Combat::Member * GetDamageMembers();
    // No separate body
    const GameCore::Combat::Member * GetDamageMembers() const;
    // No separate body
    int GetDamageMemberCount() const;
    // No separate body
    int GetMaxDamageMemberCount() const;
    // XP2 declaration 0x28e3120
    void Clear();
    // XP2 declaration 0x28e3350
    void Write(Data::TypedVariantMap & kTo);
    // XP2 declaration 0x28e3660
    bool Read(const Data::TypedVariantMap & kFrom);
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
#endif // XP2 scaffold
};

} // namespace c6::ranged_operations

#if 0 // XP2 scaffold
// GameCore::Combat::Member::PreviewText
namespace GameCore::Combat {
struct Member::PreviewText {
public:
    // XP2 declaration 0x21683e0
    ~PreviewText();
    // XP2 declaration 0x26ad350
    PreviewText(const GameCore::Combat::Member::PreviewText &);
    // XP2 declaration 0x28e40a0
    GameCore::Combat::Member::PreviewText & operator=(const GameCore::Combat::Member::PreviewText &);
    // No separate body
    PreviewText();
    // XP2 declaration 0x26aceb0
    PreviewText(GameCore::Combat::Member::PreviewTextType eTypeIn);
    using StringArray = eastl::vector<Localization::String, eastl::allocator>;
    GameCore::Combat::Member::PreviewTextType eType;  // offset 0x0
    GameCore::Combat::Member::PreviewText::StringArray aTextStrings;  // offset 0x8
};
}
#endif // XP2 scaffold
