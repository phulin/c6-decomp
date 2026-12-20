#pragma once

#include "GameCore/Player/Espionage.hpp"
#include "Simulation/Initialization/Types.hpp"
#include "GameCore/Player/CapturedSpy.hpp"

namespace Simulation::UnitCommands { struct Codec; }
namespace Simulation::UnitOperations { class Definitions; }

namespace Simulation::Initialization {

// Bind the same captivity list and operation definitions as spy_operations::World.
struct PlayerSpyStream {
    using Promotions = ::Types::Vector<GameCore::UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0>>;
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
    std::ostream& WritePromotions(std::ostream&, const Promotions&) const;
    std::istream& ReadPromotions(std::istream&, Promotions&) const;

    std::istream& ReadVersionedPromotion(std::istream&, GameCore::UnitPromotionTypes&, Id version, Id since,
                                         GameCore::UnitPromotionTypes fallback) const;
    std::istream& ReadVersionedPromotions(std::istream&, Promotions&, Id version, Id since,
                                          const Promotions& fallback) const;

    std::ostream& WriteCaptured(std::ostream&, const GameCore::Player::CapturedSpy&) const;
    std::istream& ReadCaptured(std::istream&, GameCore::Player::CapturedSpy&) const;
    std::ostream& WriteOffMap(std::ostream&, const GameCore::Player::OffMapSpy&) const;
    std::istream& ReadOffMap(std::istream&, GameCore::Player::OffMapSpy&) const;
    static std::ostream& WriteSource(std::ostream&, const GameCore::Player::CityWithSources&);
    static std::istream& ReadSource(std::istream&, GameCore::Player::CityWithSources&);
    std::ostream& WriteMission(std::ostream&, const GameCore::Player::MissionHistoryRecord&) const;
    std::istream& ReadMission(std::istream&, GameCore::Player::MissionHistoryRecord&) const;
    static std::ostream& WriteCounterYield(std::ostream&, const GameCore::Player::Espionage::CounterYield&);
    static std::istream& ReadCounterYield(std::istream&, GameCore::Player::Espionage::CounterYield&);
    static std::ostream& WriteTargetYield(std::ostream&, const GameCore::Player::TargetCitySpyYieldPercent&);
    static std::istream& ReadTargetYield(std::istream&, GameCore::Player::TargetCitySpyYieldPercent&);

    std::ostream& WriteEspionage(std::ostream&) const;
    std::istream& ReadEspionage(std::istream&) const;
};

} // namespace Simulation::Initialization
