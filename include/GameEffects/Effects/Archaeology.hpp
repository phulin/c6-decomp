#pragma once

#include "XP2/Types.hpp"

#include <optional>

namespace GameCore::Unit { struct Archaeology; }
namespace Simulation::Archaeology { using Unit = GameCore::Unit::Archaeology; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2432f70
struct AdjustUnitExtractSeaArtifacts {
    bool extract = false;
    bool Initialize(std::optional<bool> argument);
    bool Apply(Simulation::Archaeology::Unit&) const;
    bool Remove(Simulation::Archaeology::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b8d10
    static void Construct();
};

} // namespace GameEffects::Effects
