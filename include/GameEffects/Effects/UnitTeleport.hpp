#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Effects/Attachment.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameEffects { class TypeInfo; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434e40
struct UnitTeleport final : UnitEffect {
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    Simulation::TeleportOperations::Id min_range, max_range;
    bool keep_domain;

    UnitTeleport();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

    struct Destinations {
        const GameCore::Unit::Operations::TeleportTo& handler;
        const GameCore::Unit::Operations::Manager& actor;
        std::vector<std::uint16_t> indices{};
        void operator()(const GameCore::Map::IInstance::Plot*);
    };

};

} // namespace GameEffects::Effects
