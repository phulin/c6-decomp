#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Effects/Attachment.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameEffects { class TypeInfo; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434e40
struct UnitTeleport final : UnitEffect {
    using Resolve = std::function<GameCore::Unit::Operations::Manager*(const Unit&)>;
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    const GameCore::Unit::Operations::TeleportTo& handler;
    const GameCore::ObjectPairing::Manager& pairs;
    Resolve operations;
    Simulation::TeleportOperations::Id min_range, max_range;
    bool keep_domain;

    UnitTeleport(Simulation::Modifiers::AttachmentBindings&, const GameCore::Unit::Operations::TeleportTo&, const GameCore::ObjectPairing::Manager&, Resolve);
    static std::string_view GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;

    struct Destinations {
        const GameCore::Unit::Operations::TeleportTo& handler;
        const GameCore::Unit::Operations::Manager& actor;
        std::vector<std::uint16_t> indices{};
        void operator()(const GameCore::Map::IInstance::Plot*);
    };

};

} // namespace GameEffects::Effects
