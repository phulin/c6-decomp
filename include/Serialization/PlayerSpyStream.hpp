#pragma once

#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace c6::elimination { struct CapturedSpy; }
namespace c6::unit_commands { struct Codec; }
namespace c6::unit_operations { class Definitions; }

namespace c6::initialization {

// Bind the same captivity list and operation definitions as spy_operations::World.
struct PlayerSpyStream {
    PlayerEspionage& state;
    elimination::Captivity& captivity;
    const unit_commands::Codec& commands;
    const unit_operations::Definitions& operations;

    [[nodiscard]] Hash OperationHash(Hash) const;
    [[nodiscard]] Id OperationIndex(Hash) const;
    void WriteOperation(std::ostream&, Hash) const;
    Id ReadVersionedOperation(std::istream&, Id version, Id since, Id fallback) const;
    static void WriteResult(std::ostream&, Id);
    static void ReadResult(std::istream&, Id&);
    std::ostream& WritePromotions(std::ostream&, const std::vector<Id>&) const;
    std::istream& ReadPromotions(std::istream&, std::vector<Id>&) const;

    std::istream& ReadVersionedPromotion(std::istream&, Id&, Id version, Id since, Id fallback) const;
    std::istream& ReadVersionedPromotions(std::istream&, std::vector<Id>&, Id version, Id since,
                                          const std::vector<Id>& fallback) const;

    std::ostream& WriteCaptured(std::ostream&, const elimination::CapturedSpy&) const;
    std::istream& ReadCaptured(std::istream&, elimination::CapturedSpy&) const;
    std::ostream& WriteOffMap(std::ostream&, const OffMapSpy&) const;
    std::istream& ReadOffMap(std::istream&, OffMapSpy&) const;
    static std::ostream& WriteSource(std::ostream&, const CityWithSources&);
    static std::istream& ReadSource(std::istream&, CityWithSources&);
    std::ostream& WriteMission(std::ostream&, const MissionHistoryRecord&) const;
    std::istream& ReadMission(std::istream&, MissionHistoryRecord&) const;
    static std::ostream& WriteCounterYield(std::ostream&, const PlayerEspionage::CounterYield&);
    static std::istream& ReadCounterYield(std::istream&, PlayerEspionage::CounterYield&);
    static std::ostream& WriteTargetYield(std::ostream&, const PlayerEspionage::TargetYield&);
    static std::istream& ReadTargetYield(std::istream&, PlayerEspionage::TargetYield&);

    std::ostream& WriteEspionage(std::ostream&) const;
    std::istream& ReadEspionage(std::istream&) const;
};

} // namespace c6::initialization
