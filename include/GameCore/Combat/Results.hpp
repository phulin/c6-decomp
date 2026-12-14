#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"

#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Combat/Manager.hpp"

#include <array>

namespace Simulation::DistrictConstruction { struct World; }

namespace Simulation::RangedOperations {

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

}

namespace GameCore::Combat {

// The damage formulas use Q8 strengths and full-width temporaries. The member
// accessors store whole points and expose the signed low word of each statistic.
struct Member : Simulation::Combat::MemberDamage {
    Member();
    void Clear();

    [[nodiscard]] bool IsValid() const;
    [[nodiscard]] bool IsUnit() const;
    [[nodiscard]] bool IsDistrict() const;
    [[nodiscard]] Simulation::RangedOperations::Id GetPlayer() const;
    [[nodiscard]] const GameCore::Player::ComponentID& GetID() const;
    [[nodiscard]] GameCore::Player::ComponentID GetUnitID() const;
    [[nodiscard]] GameCore::Player::ComponentID GetDistrictID() const;
    void SetID(const GameCore::Player::ComponentID&);
    void SetLocation(const Simulation::PlotCoord&);
    [[nodiscard]] const Simulation::PlotCoord& GetLocation() const;
    [[nodiscard]] Simulation::RangedOperations::Hash GetCombatSubType() const;
    void SetCombatSubType(Simulation::RangedOperations::Hash);
    [[nodiscard]] bool GetFlag(Simulation::RangedOperations::Hash) const;
    void SetFlag(Simulation::RangedOperations::Hash, bool);

    [[nodiscard]] Simulation::RangedOperations::Id GetDamageTo() const;
    [[nodiscard]] Simulation::RangedOperations::Id GetFinalDamageTo() const;
    [[nodiscard]] Simulation::RangedOperations::Id GetDamageFrom() const;
    [[nodiscard]] Simulation::RangedOperations::Id GetDefenseDamageTo() const;
    [[nodiscard]] Simulation::RangedOperations::Id GetFinalDefenseDamageTo() const;
    [[nodiscard]] Simulation::RangedOperations::Id GetMaxHitPoints() const;
    [[nodiscard]] Simulation::RangedOperations::Id GetMaxDefenseHitPoints() const;
    [[nodiscard]] Simulation::RangedOperations::Id GetExperience() const;
    [[nodiscard]] Simulation::RangedOperations::Id GetCombatStrength() const;
    [[nodiscard]] Simulation::RangedOperations::Id GetStrengthModifier() const;
    [[nodiscard]] Simulation::RangedOperations::Id GetEra() const;
    void SetDamageTo(Simulation::RangedOperations::Id);
    void SetFinalDamageTo(Simulation::RangedOperations::Id);
    void SetDamageFrom(Simulation::RangedOperations::Id);
    void SetDefenseDamageTo(Simulation::RangedOperations::Id);
    void SetFinalDefenseDamageTo(Simulation::RangedOperations::Id);
    void SetMaxHitPoints(Simulation::RangedOperations::Id);
    void SetMaxDefenseHitPoints(Simulation::RangedOperations::Id);
    void SetExperience(Simulation::RangedOperations::Id);
    void SetCombatStrength(Simulation::RangedOperations::Id);
    void SetStrengthModifier(Simulation::RangedOperations::Id);
    void SetEra(Simulation::RangedOperations::Id);

    void StoreHit(Simulation::Combat::MemberDamage);
    std::int16_t damage_from = 0, outer = 0, final_outer = 0;
    std::int16_t maximum = 0, outer_max = 0, xp = 0;
    Simulation::RangedOperations::Id era = -1;

private:
    GameCore::Player::ComponentID id;
    Simulation::PlotCoord location;
    Simulation::RangedOperations::Hash sub_type;
    std::uint16_t flags;

public:
    class PreviewText;
    // XP2 declaration 0x2168350
    void Destruct();
    // XP2 declaration 0x26acd50
    // DWARF: void AddPreviewText(GameCore::Combat::Member::PreviewTextType eType, const Localization::String & str);
    void AddPreviewText(::xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eType, const Localization::String & str);
    // XP2 declaration 0x26acdf0
    // DWARF: GameCore::Combat::Member::PreviewText * FindPreviewText(GameCore::Combat::Member::PreviewTextType eType);
    ::xp2::Type<"GameCore::Combat::Member::PreviewText"> * FindPreviewText(::xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eType);
    // XP2 declaration 0x28e27e0
    // DWARF: void Write(Data::TypedVariantMap & kTo);
    void Write(::Data::TypedVariantMap & kTo);
    // XP2 declaration 0x28e2cd0
    // DWARF: bool Read(const Data::TypedVariantMap & kFrom);
    bool Read(const ::Data::TypedVariantMap & kFrom);
    // XP2 declaration 0x28e3d10
    void SetID(const GameCore::Player::ComponentID * pid);
    // XP2 declaration 0x28e3d20
    void SetLocation(const GameCore::PlotCoord * pkLocation);
    // XP2 declaration 0x28e3da0
    GameCore::Combat::Member & Assign(const GameCore::Combat::Member &);
};

} // namespace GameCore::Combat

namespace Simulation::RangedOperations {

struct AirSupport {
    Actor* actor = nullptr;
    GameCore::Combat::Member hit{};
    District* district = nullptr;
};

}

namespace GameCore::Combat {

struct Results {
    Results();
    Results(Simulation::RangedOperations::Actor* source, Simulation::RangedOperations::Actor* target, Simulation::RangedOperations::District* site = nullptr,
            Simulation::PlotCoord plot = Simulation::PlotCoord::Default(), Simulation::RangedOperations::Type kind = Simulation::RangedOperations::Type::none);

    Simulation::RangedOperations::Actor* attacker = nullptr;
    Simulation::RangedOperations::Actor* defender = nullptr;
    Simulation::RangedOperations::District* district = nullptr;
    Simulation::RangedOperations::District* attacking_district = nullptr;
    Simulation::PlotCoord alt_source = Simulation::PlotCoord::Default(), location = Simulation::PlotCoord::Default();
    Simulation::RangedOperations::Type type = Simulation::RangedOperations::Type::none;
    Simulation::RangedOperations::Hash defense_type = UINT32_MAX;
    bool advances = false, retaliates = true, captured = false, location_pillaged = false;
    bool individual_placement = false;
    bool district_major = false;
    Simulation::RangedOperations::Hash wmd = UINT32_MAX;
    Simulation::RangedOperations::WMDStatus wmd_status = Simulation::RangedOperations::WMDStatus::none;
    bool execution = true;

    Member attack{}, defense{};
    Simulation::RangedOperations::AirSupport interceptor{}, anti_air{};
    Simulation::RangedOperations::Id damage_member_count = 0;
    std::array<Member, 50> damage_members{};

    // Only the checked lookups and the member location overload accept an invalid slot.
    [[nodiscard]] const Member* GetCombatMember(Simulation::RangedOperations::Slot) const;
    [[nodiscard]] Member* EditCombatMember(Simulation::RangedOperations::Slot);
    [[nodiscard]] Simulation::RangedOperations::Actor* GetUnit(Simulation::RangedOperations::Slot) const;
    [[nodiscard]] Simulation::RangedOperations::District* GetDistrict(Simulation::RangedOperations::Slot) const;
    void SetUnit(Simulation::RangedOperations::Slot, Simulation::RangedOperations::Actor*);
    void SetDistrict(Simulation::RangedOperations::Slot, Simulation::RangedOperations::District*);
    void ClearSupportMembers();
    void SetDamageMemberCount(Simulation::RangedOperations::Id);
    [[nodiscard]] Simulation::PlotCoord GetLocation(Simulation::RangedOperations::Slot) const;
    [[nodiscard]] const Simulation::PlotCoord& GetLocation() const;
    void SetLocation(const Simulation::PlotCoord&);
    [[nodiscard]] const Simulation::PlotCoord& GetAltSourceLocation() const;
    void SetAltSourceLocation(const Simulation::PlotCoord&);
    [[nodiscard]] Simulation::RangedOperations::Type GetType() const;
    void SetType(Simulation::RangedOperations::Type);
    [[nodiscard]] Simulation::RangedOperations::Hash GetVersusType() const;
    [[nodiscard]] Simulation::RangedOperations::Hash GetDefenseType() const;
    void SetDefenseType(Simulation::RangedOperations::Hash);
    [[nodiscard]] bool GetAttackIsRanged() const;
    [[nodiscard]] bool GetAttackIsBombard() const;
    [[nodiscard]] bool GetAttackerAdvances() const;
    [[nodiscard]] bool GetDefenderRetaliates() const;
    [[nodiscard]] bool GetLocationIsPillaged() const;
    void SetAttackerAdvances(bool);
    void SetDefenderRetaliates(bool);
    void SetDefenderCaptured(bool);
    void SetLocationIsPillaged(bool);

    [[nodiscard]] Simulation::RangedOperations::Id GetDamageTo(Simulation::RangedOperations::Slot) const;
    [[nodiscard]] Simulation::RangedOperations::Id GetFinalDamageTo(Simulation::RangedOperations::Slot) const;
    [[nodiscard]] Simulation::RangedOperations::Id GetDamageFrom(Simulation::RangedOperations::Slot) const;
    [[nodiscard]] Simulation::RangedOperations::Id GetDefenseDamageTo(Simulation::RangedOperations::Slot) const;
    [[nodiscard]] Simulation::RangedOperations::Id GetExperience(Simulation::RangedOperations::Slot) const;
    [[nodiscard]] Simulation::RangedOperations::Id GetCombatStrength(Simulation::RangedOperations::Slot) const;
    [[nodiscard]] Simulation::RangedOperations::Id GetStrengthModifier(Simulation::RangedOperations::Slot) const;
    void SetDamageTo(Simulation::RangedOperations::Slot, Simulation::RangedOperations::Id);
    void SetFinalDamageTo(Simulation::RangedOperations::Slot, Simulation::RangedOperations::Id);
    void SetDamageFrom(Simulation::RangedOperations::Slot, Simulation::RangedOperations::Id);
    void SetDefenseDamageTo(Simulation::RangedOperations::Slot, Simulation::RangedOperations::Id);
    void SetFinalDefenseDamageTo(Simulation::RangedOperations::Slot, Simulation::RangedOperations::Id);
    void SetMaxHitPoints(Simulation::RangedOperations::Slot, Simulation::RangedOperations::Id);
    void SetMaxDefenseHitPoints(Simulation::RangedOperations::Slot, Simulation::RangedOperations::Id);
    void SetExperience(Simulation::RangedOperations::Slot, Simulation::RangedOperations::Id);
    void SetCombatStrength(Simulation::RangedOperations::Slot, Simulation::RangedOperations::Id);
    void SetStrengthModifier(Simulation::RangedOperations::Slot, Simulation::RangedOperations::Id);
    void SetEra(Simulation::RangedOperations::Slot, Simulation::RangedOperations::Id);

    void Clear();
    void SetLocation(const Simulation::PlotCoord* value);
    void SetAltSourceLocation(const Simulation::PlotCoord* value);
    const char* GetCombatName() const;
    static const char* GetCombatName(Simulation::RangedOperations::Type value);
    const char* GetDefenseName() const;
    static const char* GetDefenseName(Simulation::RangedOperations::Hash value);
    const char* GetCombatVsName() const;
    static const char* GetCombatVsName(Simulation::RangedOperations::Hash value);
    const char* GetMemberTypeName(Simulation::RangedOperations::Slot slot, const Simulation::DistrictConstruction::World& sites) const;

public:
    // XP2 declaration 0x21678e0
    void Destruct();
    // XP2 declaration 0x26acd10
    // DWARF: void AddPreviewText(GameCore::Combat::CombatMemberTypes memberType, GameCore::Combat::Member::PreviewTextType eType, const Localization::String & str);
    void AddPreviewText(GameCore::Combat::CombatMemberTypes memberType, ::xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eType, const Localization::String & str);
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
    // XP2 declaration 0x28e3350
    // DWARF: void Write(Data::TypedVariantMap & kTo);
    void Write(::Data::TypedVariantMap & kTo);
    // XP2 declaration 0x28e3660
    // DWARF: bool Read(const Data::TypedVariantMap & kFrom);
    bool Read(const ::Data::TypedVariantMap & kFrom);
    // XP2 declaration 0x28e3e20
    void SetWMDStrikeRange(int iRange);
    // XP2 declaration 0x28e3e30
    void SetWMDStatus(GameCore::WMDStatus eWMDStatus);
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
    Member::PreviewText & Assign(const Member::PreviewText &);
private:
    xp2::Type<"GameCore::Combat::Member::PreviewTextType"> eType;  // 0x0
    xp2::Type<"GameCore::Combat::Member::PreviewText::StringArray"> aTextStrings;  // 0x8
};

} // namespace GameCore::Combat
