#pragma once

#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Unit { struct EspionageBonus; struct EspionageTimeReduction; }
namespace Simulation::Initialization { struct BasePromotion; struct GrantPlayer; }
namespace Simulation {
struct UnitMaintenance;
struct RandomPromotionSelection;
struct ProposedPromotion;
struct TrainingTraits;
}

namespace Simulation::Initialization {

// Definition hashes in collection order. The unit and operation collections
// come from StartingGrants. The hero hashes here identify classes, not units.
struct UnitStreamTypes {
    std::vector<Hash> abilities{}, terrain{}, features{}, person_classes{}, promotion_classes{};
    std::vector<Hash> promotions{}, individuals{}, religions{}, buildings{}, heroes{};
    std::vector<std::string> citizen_names{};
    std::vector<Hash> yields{}, districts{}, improvements{}, technologies{};
};

struct UnitStream {
    StartingGrants& grants;
    const UnitOperations::Registry& registry;
    const UnitStreamTypes& types;

    // Bind the live spy component for each unit, including non-spies.
    std::function<GameCore::Unit::Espionage&(const GameCore::Unit::Instance&)> espionage{};
    std::function<void(std::ostream&, const GameCore::Unit::Instance&, const Simulation::Movement::Unit&)>
        write_properties = WriteScalarProperties;
    std::function<void(std::istream&, GameCore::Unit::Instance&)> read_properties = ReadScalarProperties;
    std::function<void(GameCore::Unit::Instance&)> subscribe_home{};
    std::function<void(GameCore::Unit::Instance&)> archive_changed{};
    std::function<UnitMaintenance*(const GameCore::Unit::Instance&)> maintenance{};
    std::function<const GameCore::Unit::Experience&(const GameCore::Unit::Instance&)> experience{};

    // Default property adapters when the property manager
    // has no registered names. Merge live movement and lifetime fields on save.
    static void WriteScalarProperties(std::ostream&, const GameCore::Unit::Instance&, const Simulation::Movement::Unit&);
    static void ReadScalarProperties(std::istream&, GameCore::Unit::Instance&);

    static void WriteHealth(std::ostream&, const GameCore::Unit::Instance&, const Simulation::Movement::Unit&);
    static void ReadHealth(std::istream&, GameCore::Unit::Instance&, Simulation::Movement::Unit&);
    static void WriteReligiousHealth(std::ostream&, const GameCore::Unit::Instance&);
    static void ReadReligiousHealth(std::istream&, GameCore::Unit::Instance&);
    void WriteCombat(std::ostream&, const GameCore::Unit::Instance&, const Simulation::Movement::Unit&) const;
    void ReadCombat(std::istream&, GameCore::Unit::Instance&, Simulation::Movement::Unit&) const;
    static void WriteMovement(std::ostream&, const Simulation::Movement::Unit&);
    static void ReadMovement(std::istream&, Simulation::Movement::Unit&);
    static void WriteSight(std::ostream&, const GameCore::Unit::Instance&);
    static void ReadSight(std::istream&, GameCore::Unit::Instance&);
    static void WriteRange(std::ostream&, const GameCore::Unit::Instance&);
    static void ReadRange(std::istream&, GameCore::Unit::Instance&);
    static void WritePlot(std::ostream&, const GameCore::Unit::Sight::PlotEntry&);
    static void ReadPlot(std::istream&, GameCore::Unit::Sight::PlotEntry&);
    void WriteExperience(std::ostream&, const GameCore::Unit::Experience&) const;
    void ReadExperience(std::istream&, GameCore::Unit::Experience&) const;
    void WritePerson(std::ostream&, const GameCore::Unit::Instance&) const;
    void ReadPerson(std::istream&, GameCore::Unit::Instance&) const;
    static void WritePopulation(std::ostream&, const ReligiousUnits::InitiationYieldPopulation&);
    static void ReadPopulation(std::istream&, ReligiousUnits::InitiationYieldPopulation&);
    void WriteReligion(std::ostream&, const GameCore::Unit::Instance&, const Simulation::Movement::Unit&) const;
    void ReadReligion(std::istream&, GameCore::Unit::Instance&, Simulation::Movement::Unit&) const;
    void WriteRockBand(std::ostream&, const GameCore::Unit::RockBand&) const;
    void ReadRockBand(std::istream&, GameCore::Unit::RockBand&) const;
    static void WriteTrade(std::ostream&, const GameCore::Unit::Trade&);
    static void ReadTrade(std::istream&, GameCore::Unit::Trade&);
    void WriteArchaeology(std::ostream&, const GameCore::Unit::Instance&) const;
    void ReadArchaeology(std::istream&, GameCore::Unit::Instance&) const;
    static void WriteEspionageBonus(std::ostream&, const UnitOperations::Definitions&, const GameCore::Unit::EspionageBonus&);
    static void ReadEspionageBonus(std::istream&, const UnitOperations::Definitions&, GameCore::Unit::EspionageBonus&);
    static void WriteTimeReduction(std::ostream&, const UnitOperations::Definitions&, const GameCore::Unit::EspionageTimeReduction&);
    static void ReadTimeReduction(std::istream&, const UnitOperations::Definitions&, GameCore::Unit::EspionageTimeReduction&);
    void WriteEspionage(std::ostream&, const GameCore::Unit::Espionage&) const;
    void ReadEspionage(std::istream&, GameCore::Unit::Espionage&) const;
    static void WriteAttributes(std::ostream&, const GameCore::Unit::Instance&);
    static void ReadAttributes(std::istream&, GameCore::Unit::Instance&);
    void WriteHero(std::ostream&, const GameCore::Unit::Instance&) const;
    void ReadHero(std::istream&, GameCore::Unit::Instance&) const;
    void InitializePostLoad(GameCore::Unit::Instance&, Simulation::Movement::Unit&) const;

    // Supply both halves of the same preallocated roster slot, with experience
    // and the owner's formations already available. No placement events run.
    std::ostream& Write(std::ostream&, const GameCore::Unit::Instance&, const Simulation::Movement::Unit&) const;
    std::istream& Read(std::istream&, GameCore::Unit::Instance&, Simulation::Movement::Unit&) const;

private:
    friend struct PlayerUnitStream;
    GameCore::Unit::Espionage& spy_for(const GameCore::Unit::Instance&) const;
    // Reset the selected slot, then rekey both live entries from the child ID.
    void ReadSlot(std::istream&, GrantPlayer&, Hash slot,
                  const std::function<void(GameCore::Unit::Instance&, Hash)>& rekey) const;
    std::istream& read_body(std::istream&, Id version, GameCore::Unit::Instance&, Simulation::Movement::Unit&) const;
};

struct UnitManager;

struct PlayerUnitStream {
    const UnitStream& unit;
    UnitManager& manager;
    const TrainingTraits& traits;
    std::span<const Hash> civics{}, technologies{}, resources{};
    // Release external views before replacing the allocation or dropping a
    // unit with no definition. Occupied slots reused in place keep their views.
    std::function<void(GameCore::Unit::Instance&)> discard{};
    // Move host indices from the old ID after both local keys have changed
    // and before the first component reader looks up the new ID.
    std::function<void(GameCore::Unit::Instance&, Hash old_id)> rekey{};

    void WriteSelection(std::ostream&, const RandomPromotionSelection&) const;
    void ReadSelection(std::istream&, RandomPromotionSelection&) const;
    void WriteProposed(std::ostream&, const ProposedPromotion&) const;
    void ReadProposed(std::istream&, ProposedPromotion&) const;
    void WriteBase(std::ostream&, const BasePromotion&) const;
    void ReadBase(std::istream&, BasePromotion&) const;
    void DestroyContainer() const;
    void Reserve(Hash count) const;
    std::ostream& WriteContainer(std::ostream&) const;
    std::istream& ReadContainer(std::istream&) const;
    std::ostream& Write(std::ostream&) const;
    std::istream& Read(std::istream&) const;
};

} // namespace Simulation::Initialization
