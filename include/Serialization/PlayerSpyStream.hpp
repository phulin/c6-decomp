#pragma once

#include "GameCore/Player/Espionage.hpp"
#include "Simulation/Initialization/Types.hpp"

namespace Simulation::Elimination { struct CapturedSpy; }
namespace Simulation::UnitCommands { struct Codec; }
namespace Simulation::UnitOperations { class Definitions; }

namespace Simulation::Initialization {

// Bind the same captivity list and operation definitions as spy_operations::World.
struct PlayerSpyStream {
    GameCore::Player::Espionage& state;
    Elimination::Captivity& captivity;
    const UnitCommands::Codec& commands;
    const UnitOperations::Definitions& operations;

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

    std::ostream& WriteCaptured(std::ostream&, const Elimination::CapturedSpy&) const;
    std::istream& ReadCaptured(std::istream&, Elimination::CapturedSpy&) const;
    std::ostream& WriteOffMap(std::ostream&, const GameCore::Player::OffMapSpy&) const;
    std::istream& ReadOffMap(std::istream&, GameCore::Player::OffMapSpy&) const;
    static std::ostream& WriteSource(std::ostream&, const CityWithSources&);
    static std::istream& ReadSource(std::istream&, CityWithSources&);
    std::ostream& WriteMission(std::ostream&, const GameCore::Player::MissionHistoryRecord&) const;
    std::istream& ReadMission(std::istream&, GameCore::Player::MissionHistoryRecord&) const;
    static std::ostream& WriteCounterYield(std::ostream&, const GameCore::Player::Espionage::CounterYield&);
    static std::istream& ReadCounterYield(std::istream&, GameCore::Player::Espionage::CounterYield&);
    static std::ostream& WriteTargetYield(std::ostream&, const GameCore::Player::Espionage::TargetYield&);
    static std::istream& ReadTargetYield(std::istream&, GameCore::Player::Espionage::TargetYield&);

    std::ostream& WriteEspionage(std::ostream&) const;
    std::istream& ReadEspionage(std::istream&) const;
};

} // namespace Simulation::Initialization
