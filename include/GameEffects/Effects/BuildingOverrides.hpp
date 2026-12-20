#pragma once

#include "GameCore/City/ProductionRules.hpp"
#include "XP2/Types.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameEffects/Effects/Attachment.hpp"

namespace GameCore::Game { struct HeroesManager; }

namespace Simulation::CityTransfer {

bool GetBuildingNameOverride(const GameCore::City::Buildings&, Int building, std::string&);
void SetBuildingNameOverride(GameCore::City::Buildings&, Int building, const std::string&);

// Keep this state for the lifetime of the player's building rules. Definition
// and trait spans are borrowed, while the ordered replacement list is owned.
struct BuildingOverrides {
    using Pair = std::pair<Int, Int>;
    World& world;
    Int owner;
    std::span<const BuildingDefinition> definitions;
    BuildingTraits traits;
    std::vector<Pair> replacements;
    const GameCore::Game::HeroesManager* heroes = nullptr;
    std::function<void(Hash event, Int player)> report{};

    BuildingOverrides(World&, Int, std::span<const BuildingDefinition>, const BuildingTraits&);
    static bool AreSameOrReplacement(std::span<const BuildingDefinition>, Int first, Int second);
    static bool Conflicts(Pair requested, Pair existing);
    void AddBuildingReplacementOverride(Int base, Int replacement);
    void RemoveBuildingReplacementOverride(Int base, Int replacement);
    void ReplaceBuilding(GameCore::City::Instance&, Int old_type, Int new_type);
    void OnCityBuildingOverrideAdded(GameCore::City::Instance&, Int old_type, Int new_type) const;
    void OnCityBuildingOverrideRemoved(GameCore::City::Instance&, Int old_type, Int new_type) const;
    void RelocateBuildingGreatWorks(GameCore::City::Instance&, std::span<const Int>) const;

private:
    void refresh(Int base, bool adding);
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2432610
struct AdjustPlayerValidBuilding final : Simulation::Modifiers::ObjectEffectAdapter {
    using Lookup = std::function<Simulation::CityTransfer::BuildingOverrides&(Simulation::CityTransfer::Int player)>;
    std::span<const std::string> types;
    Lookup lookup;
    Simulation::CityTransfer::Int building = -1, base = -1;

    AdjustPlayerValidBuilding(std::span<const std::string>, Lookup);
    static std::string_view GetTypeName();
    Simulation::CityTransfer::Int GetDefinitionIndex(const GameEffects::ArgumentProcessor&, std::string_view, Simulation::CityTransfer::Int fallback) const;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
    bool Apply(Simulation::CityTransfer::BuildingOverrides&) const;
    bool Remove(Simulation::CityTransfer::BuildingOverrides&) const;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Effects
