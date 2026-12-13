#pragma once

#include "c6/attachment_effects.hpp"
#include "c6/teleport_operations.hpp"

namespace GameEffects { class TypeInfo; }

namespace c6::teleport_operations {

struct UnitTeleport final : modifiers::UnitEffect {
    using Resolve = std::function<ops::Manager*(const Unit&)>;
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    const TeleportTo& handler;
    const ObjectPairing& pairs;
    Resolve operations;
    Id min_range, max_range;
    bool keep_domain;

    UnitTeleport(modifiers::AttachmentBindings&, const TeleportTo&, const ObjectPairing&, Resolve);
    static std::string_view GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool Initialize(const modifiers::Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;

    struct Destinations {
        const TeleportTo& handler;
        const ops::Manager& actor;
        std::vector<std::uint16_t> indices{};
        void operator()(const Map::Plot*);
    };

#if 0 // XP2 scaffold
// GameEffects::Effects::UnitTeleport
    // XP2 declaration 0x2434e40
    virtual ~UnitTeleport();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::teleport_operations
