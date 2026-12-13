#pragma once

#include "c6/city_transfer.hpp"
#include "c6/attachment_effects.hpp"

namespace c6::heroes { struct Manager; }

namespace c6::city_transfer {

bool GetBuildingNameOverride(const CityBuildings&, Int building, std::string&);
void SetBuildingNameOverride(CityBuildings&, Int building, const std::string&);

// Keep this state for the lifetime of the player's building rules. Definition
// and trait spans are borrowed, while the ordered replacement list is owned.
struct BuildingOverrides {
    using Pair = std::pair<Int, Int>;
    World& world;
    Int owner;
    std::span<const BuildingDefinition> definitions;
    BuildingTraits traits;
    std::vector<Pair> replacements;
    const heroes::Manager* heroes = nullptr;
    std::function<void(Hash event, Int player)> report{};

    BuildingOverrides(World&, Int, std::span<const BuildingDefinition>, const BuildingTraits&);
    static bool AreSameOrReplacement(std::span<const BuildingDefinition>, Int first, Int second);
    static bool Conflicts(Pair requested, Pair existing);
    void AddBuildingReplacementOverride(Int base, Int replacement);
    void RemoveBuildingReplacementOverride(Int base, Int replacement);
    void ReplaceBuilding(Record&, Int old_type, Int new_type);
    void OnCityBuildingOverrideAdded(Record&, Int old_type, Int new_type) const;
    void OnCityBuildingOverrideRemoved(Record&, Int old_type, Int new_type) const;
    void RelocateBuildingGreatWorks(Record&, std::span<const Int>) const;

private:
    void refresh(Int base, bool adding);
};

struct AdjustPlayerValidBuilding final : modifiers::BaseEffect {
    using Lookup = std::function<BuildingOverrides&(Int player)>;
    std::span<const std::string> types;
    Lookup lookup;
    Int building = -1, base = -1;

    AdjustPlayerValidBuilding(std::span<const std::string>, Lookup);
    static std::string_view GetTypeName();
    Int GetDefinitionIndex(const modifiers::ArgumentProcessor&, std::string_view, Int fallback) const;
    bool Initialize(const modifiers::Definition&) override;
    bool Apply(const modifiers::Object&) override;
    bool Remove(const modifiers::Object&) override;
    bool Apply(BuildingOverrides&) const;
    bool Remove(BuildingOverrides&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerValidBuilding
public:
    // XP2 declaration 0x2432610
    virtual ~AdjustPlayerValidBuilding();  // virtual slot 0
    // XP2 declaration 0x2352050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::city_transfer

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Rules::Buildings::Shared::Instance
namespace GameCore::Rules::Buildings::Shared {
class Instance {
public:
    // XP2 declaration 0x26ac030
    Instance();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Rules::Cities::Shared::Instance
namespace GameCore::Rules::Cities::Shared {
class Instance {
public:
    // XP2 declaration 0x26ac210
    Instance();
    // XP2 declaration 0x26ac590
    static const GameCore::City::Instance * GetNearestPlayerCity(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation, int iMaxDistance);
};
}
#endif // XP2 scaffold
