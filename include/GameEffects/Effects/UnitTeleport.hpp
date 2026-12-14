#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Effects/Attachment.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameEffects { class TypeInfo; }

namespace c6::teleport_operations {

// Linux XP2 RVA 0x2434e40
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

};

} // namespace c6::teleport_operations
