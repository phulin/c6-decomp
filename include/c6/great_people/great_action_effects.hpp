#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/events/effect_owners.hpp"
#include "c6/influence/envoy_orders.hpp"

namespace c6::great_people {

using ActionUnit = initialization::StartingUnit;
using ActionCity = found_city::Record;
using ActionObjects = modifiers::events::Objects;

// The player slots in EnvoyOrders identify valid major and minor players.
// Plot ownership and city keys come from the same map as the modifier objects.
struct CityStateAction {
    ActionObjects& objects;
    influence::EnvoyOrders& orders;
};

struct BecomeCitySuzerain {
    bool remove_others = false;
    bool Initialize(bool remove = false);
    bool Apply(CityStateAction, const ActionUnit*) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    // XP2 declaration 0x235e720
    static const char * GetTypeName();
    // XP2 declaration 0x235e730
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433b40
    void Destruct();
    // XP2 declaration 0x24d14d0
    static void Construct();
};

struct GrantFreeEnvoysHere {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(CityStateAction, const ActionUnit*) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    // XP2 declaration 0x236a990
    static const char * GetTypeName();
    // XP2 declaration 0x236a9a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24344b0
    void Destruct();
    // XP2 declaration 0x24e5ad0
    static void Construct();
};

struct GrantUnitByClassAndApplyAbility {
    std::int32_t promotion_class = -1;
    modifiers::ModifierSystem* system = nullptr;
    modifiers::Object owner{};
    std::string modifier_id{};
    bool Initialize(modifiers::ModifierSystem&, modifiers::Object context = {},
                    std::int32_t type = -1, std::string modifier = {});
    bool Apply(ActionObjects&, const modifiers::Object&) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    // XP2 declaration 0x236d8e0
    static const char * GetTypeName();
    // XP2 declaration 0x236d8f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434920
    // XP2 declaration 0x2434950
    void Destruct();
    // XP2 declaration 0x24effa0
    static void Construct();
};

struct DistrictGrant {
    ActionObjects& objects;
    std::function<bool(const DistrictWork&)> garrisoned;
    // XP2 passes the creation result to player stats even if the pointer is null.
    std::function<void(std::int32_t, ActionUnit*)> unit_constructed;
};

struct GrantUnitInEachDistrict {
    std::int32_t unit_type = -1;
    bool ignore_defensible = true, unique_override = false;
    bool Initialize(std::int32_t type = -1, bool ignore = true, bool unique = false);
    bool Apply(const DistrictGrant&, const ActionUnit&) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    // XP2 declaration 0x236dfa0
    static const char * GetTypeName();
    // XP2 declaration 0x236dfb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434990
    void Destruct();
    // XP2 declaration 0x24f0a70
    static void Construct();
};

struct UnitTransferCityAsGiftAndApplyModifier {
    using Transfer = std::function<ActionCity*(ActionCity&, std::int32_t, std::uint32_t)>;
    modifiers::ModifierSystem* system = nullptr;
    std::string modifier_id{};
    bool Initialize(modifiers::ModifierSystem* effects = nullptr, std::string modifier = {});
    bool Apply(CityStateAction, const ActionUnit*, const Transfer& transfer = {}) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    // XP2 declaration 0x2372100
    static const char * GetTypeName();
    // XP2 declaration 0x2372110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434e60
    // XP2 declaration 0x2434e90
    void Destruct();
    // XP2 declaration 0x24fbfd0
    static void Construct();
};

} // namespace c6::great_people
