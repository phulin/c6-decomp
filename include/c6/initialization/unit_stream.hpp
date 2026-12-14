#pragma once

#include "c6/initialization/starting_grants.hpp"

namespace c6 {
struct UnitMaintenance;
struct RandomPromotionSelection;
struct ProposedPromotion;
struct TrainingTraits;
}

namespace c6::initialization {

// Definition hashes in collection order. The unit and operation collections
// come from StartingGrants. The hero hashes here identify classes, not units.
struct UnitStreamTypes {
    std::vector<Hash> abilities{}, terrain{}, features{}, person_classes{}, promotion_classes{};
    std::vector<Hash> promotions{}, individuals{}, religions{}, buildings{}, heroes{};
    std::vector<std::string> citizen_names{};
};

struct UnitStream {
    StartingGrants& grants;
    const unit_operations::Registry& registry;
    const UnitStreamTypes& types;

    // These callees own their stream framing. They must read/write exactly
    // one component at the current cursor. Properties use named keys (option 1).
    enum class Record { combat, rock_band, espionage, attributes, properties };
    std::function<void(Record, std::ostream&, const StartingUnit&, const movement::Unit&)> write_record{};
    std::function<void(Record, std::istream&, StartingUnit&, movement::Unit&)> read_record{};
    std::function<void(StartingUnit&)> subscribe_home{};
    std::function<void(StartingUnit&)> archive_changed{};
    std::function<UnitMaintenance*(const StartingUnit&)> maintenance{};
    std::function<const UnitExperience&(const StartingUnit&)> experience{};

    // Optional host adapters for Record::properties when the property manager
    // has no registered names. Merge live movement and lifetime fields on save.
    static void WriteScalarProperties(std::ostream&, const StartingUnit&, const movement::Unit&);
    static void ReadScalarProperties(std::istream&, StartingUnit&);

    static void WriteHealth(std::ostream&, const StartingUnit&, const movement::Unit&);
    static void ReadHealth(std::istream&, StartingUnit&, movement::Unit&);
    static void WriteReligiousHealth(std::ostream&, const StartingUnit&);
    static void ReadReligiousHealth(std::istream&, StartingUnit&);
    static void WriteMovement(std::ostream&, const movement::Unit&);
    static void ReadMovement(std::istream&, movement::Unit&);
    static void WriteSight(std::ostream&, const StartingUnit&);
    static void ReadSight(std::istream&, StartingUnit&);
    static void WriteRange(std::ostream&, const StartingUnit&);
    static void ReadRange(std::istream&, StartingUnit&);
    static void WritePlot(std::ostream&, const unit_sight::PlotEntry&);
    static void ReadPlot(std::istream&, unit_sight::PlotEntry&);
    void WriteExperience(std::ostream&, const UnitExperience&) const;
    void ReadExperience(std::istream&, UnitExperience&) const;
    void WritePerson(std::ostream&, const StartingUnit&) const;
    void ReadPerson(std::istream&, StartingUnit&) const;
    static void WritePopulation(std::ostream&, const religious_units::InitiationYieldPopulation&);
    static void ReadPopulation(std::istream&, religious_units::InitiationYieldPopulation&);
    void WriteReligion(std::ostream&, const StartingUnit&, const movement::Unit&) const;
    void ReadReligion(std::istream&, StartingUnit&, movement::Unit&) const;
    static void WriteTrade(std::ostream&, const trade::Unit&);
    static void ReadTrade(std::istream&, trade::Unit&);
    void WriteArchaeology(std::ostream&, const StartingUnit&) const;
    void ReadArchaeology(std::istream&, StartingUnit&) const;
    void WriteHero(std::ostream&, const StartingUnit&) const;
    void ReadHero(std::istream&, StartingUnit&) const;
    void InitializePostLoad(StartingUnit&, movement::Unit&) const;

    // Supply both halves of the same preallocated roster slot, with experience
    // and the owner's formations already available. No placement events run.
    std::ostream& Write(std::ostream&, const StartingUnit&, const movement::Unit&) const;
    std::istream& Read(std::istream&, StartingUnit&, movement::Unit&) const;

private:
    friend struct PlayerUnitStream;
    // Reset the selected slot, then rekey both live entries from the child ID.
    void ReadSlot(std::istream&, GrantPlayer&, Hash slot,
                  const std::function<void(StartingUnit&, Hash)>& rekey) const;
    std::istream& read_body(std::istream&, Id version, StartingUnit&, movement::Unit&) const;
};

struct UnitManager;

struct PlayerUnitStream {
    const UnitStream& unit;
    UnitManager& manager;
    const TrainingTraits& traits;
    std::span<const Hash> civics{}, technologies{}, resources{};
    // Release external views before replacing the allocation or dropping a
    // unit with no definition. Occupied slots reused in place keep their views.
    std::function<void(StartingUnit&)> discard{};
    // Move host indices from the old ID after both local keys have changed
    // and before the first component reader looks up the new ID.
    std::function<void(StartingUnit&, Hash old_id)> rekey{};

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

} // namespace c6::initialization
