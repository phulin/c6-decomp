#pragma once

#include "XP2/Types.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>

// Run simulation-visible destructor work explicitly while borrowed services
// are still available. Ordinary C++ member destruction follows at slot erasure.
namespace GameCore::Unit { struct Archaeology; }

namespace Simulation::PlayerOperations {
void ReleaseArchaeology(GameCore::Unit::Archaeology&);
}

namespace Simulation::Movement { struct Unit; }
namespace GameEffects { class ObjectPool; }
namespace GameEffects::Objects { struct ModifierObject; }
namespace GameCore::Unit { struct Instance; }

namespace Simulation::Initialization {
struct StartingGrants;

}

namespace GameEffects {

struct Validation {
    using ReferenceLog = std::function<void(const std::shared_ptr<Objects::ModifierObject>&)>;
    explicit Validation(Instance& instance);
    Validation(const ObjectPool&, std::int32_t, std::function<void()>, ReferenceLog);
    Instance* owner = nullptr;
    const ObjectPool& objects;
    std::int32_t log_priority = 0;
    std::function<void()> warning{};
    ReferenceLog log_references{};
    std::function<void(const std::string&)> message{};
    std::function<void(const std::string&)> missing_type{};
    std::function<void(const std::string&, const std::string&)> wrong_kind{};
    std::function<void(const std::string&, const std::string&)> invalid_modifier{};
    [[nodiscard]] std::uint32_t CheckNoUnitReferences(const GameCore::Unit::Instance*) const;

    void PreInit_Database_CheckDynamicModifiers();
    void PostInit_CheckCachedModifierDefinitions();
    ~Validation();
    int Check_NoCityReferences(GameCore::City::Instance * pCity);
    // XP2 declaration 0x233d8d0
    void LogAllReferences(const GameEffects::ModifierObjectReference & o);
    int Check_NoDistrictReferences(GameCore::District::Instance * pDistrict);
    int Check_NoPlayerReferences(GameCore::Player::Instance * pPlayer);
};

} // namespace GameEffects

namespace Simulation::Initialization {

void ConstructUnitBase(GameCore::Unit::Instance&, Simulation::Movement::Unit&);
void ConstructUnitCommon(GameCore::Unit::Instance&, Simulation::Movement::Unit&);
void ConstructUnit(GameCore::Unit::Instance&, Simulation::Movement::Unit&, StartingGrants* = nullptr);
// Local adapters for the separate movement link and serialized key.
void AssignFormation(GameCore::Unit::Instance&, Simulation::Movement::Unit&, std::optional<std::uint32_t>);
void RestoreFormationLink(GameCore::Unit::Instance&, StartingGrants&, std::uint32_t);

void OnFormationIDChanged(GameCore::Unit::Instance&, StartingGrants&, std::uint32_t);
void ReleaseUnit(GameCore::Unit::Instance&, const GameEffects::Validation* = nullptr);
}

namespace GameCore::City {

struct Instance;

struct Resources;

} // namespace GameCore::City

namespace Simulation::FoundCity {
void UninitializeResources(GameCore::City::Resources&);
void ReleaseCity(GameCore::City::Instance&);
}
