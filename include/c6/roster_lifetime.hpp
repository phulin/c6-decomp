#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>

// Run simulation-visible destructor work explicitly while borrowed services
// are still available. Ordinary C++ member destruction follows at slot erasure.
namespace c6::player_operations {
struct Archaeology;
void ReleaseArchaeology(Archaeology&);
}

namespace c6::movement { struct Unit; }
namespace c6::modifiers { class ObjectPool; struct ModifierObject; }

namespace c6::initialization {
struct StartingUnit;
struct StartingGrants;

struct UnitValidation {
    const modifiers::ObjectPool& objects;
    std::int32_t log_priority;
    std::function<void()> warning{};
    std::function<void(const std::shared_ptr<modifiers::ModifierObject>&)> log_references{};
    [[nodiscard]] std::uint32_t CheckNoUnitReferences(const StartingUnit*) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameEffects::Validation
public:
    // XP2 declaration 0x233d5b0
    UnitValidation(GameEffects::Instance & gameEffects);
    // XP2 declaration 0x233d5c0
    ~UnitValidation();
    // XP2 declaration 0x2328ad0
    void PreInit_Database_CheckDynamicModifiers();
    // XP2 declaration 0x2328db0
    void PostInit_CheckCachedModifierDefinitions();
    // XP2 declaration 0x233d790
    int Check_NoCityReferences(GameCore::City::Instance * pCity);
    // XP2 declaration 0x233db60
    int Check_NoDistrictReferences(GameCore::District::Instance * pDistrict);
    // XP2 declaration 0x233dca0
    int Check_NoPlayerReferences(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x233d8d0
    void LogAllReferences(const GameEffects::ModifierObjectReference & o);
private:
    // No separate body
    UnitValidation(const GameEffects::Validation &);
    // No separate body
    UnitValidation(GameEffects::Validation &&);
    // No separate body
    GameEffects::Validation & operator=(const GameEffects::Validation &);
    // No separate body
    GameEffects::Validation & operator=(GameEffects::Validation &&);
#endif // XP2 scaffold
};

void ConstructUnitBase(StartingUnit&, movement::Unit&);
void ConstructUnitCommon(StartingUnit&, movement::Unit&);
void ConstructUnit(StartingUnit&, movement::Unit&, StartingGrants* = nullptr);
// Local adapters for the separate movement link and serialized key.
void AssignFormation(StartingUnit&, movement::Unit&, std::optional<std::uint32_t>);
void RestoreFormationLink(StartingUnit&, StartingGrants&, std::uint32_t);

void OnFormationIDChanged(StartingUnit&, StartingGrants&, std::uint32_t);
void ReleaseUnit(StartingUnit&, const UnitValidation* = nullptr);
}

namespace c6::found_city {
struct Record;
struct CityResources;
void UninitializeResources(CityResources&);
void ReleaseCity(Record&);
}
