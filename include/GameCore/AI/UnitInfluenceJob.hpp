#pragma once

#include "XP2/Types.hpp"
#include "Platform/Job.hpp"
#include "GameCore/Unit/Movement.hpp"
#include "Types/Vector.hpp"
#include <vector>

namespace Simulation::DistrictConstruction { struct World; }
namespace Simulation::CoastalRaid { struct Capture; }

namespace Simulation {

// Enemy formations can be visible outside their owner's planning turn.
struct InfluenceSearch {
    GameCore::Formation::Movement& pool;
    const GameCore::Rules::Players::Shared::Instance& placement;
    Movement::Parameters costs;
};

} // namespace Simulation

namespace GameCore::AI {

class UnitInfluenceJob : public Platform::Job {
public:
    using UnitVector = ::Types::Vector<const Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>>;
    using AvailableUnitsVector = ::Types::Vector<long, ::Types::LinearAlloc::Default<1, 0>>;
    // The simulator's archived influence cells use std::vector for both layers.
    using InfluenceVector = std::vector<short>;
    void bindWorld(Simulation::DistrictConstruction::World& sites, const Simulation::CoastalRaid::Capture* raids,
                   const Simulation::InfluenceSearch* search = nullptr,
                   std::span<const Simulation::Movement::Plot> plots = {}) {
        sites_ = &sites;
        raids_ = raids;
        search_ = search;
        plots_ = plots;
    }
    UnitInfluenceJob() noexcept;
    void Intialize(GameCore::PlayerTypes eForPlayer, UnitVector* paUnits, AvailableUnitsVector* paAvailableUnits, InfluenceVector* paInfluence, InfluenceVector* paReligiousInfluence, Platform::CriticalSection * pkInfluenceLock);
    void ExecuteIndex(unsigned int uiIndex);
    ~UnitInfluenceJob() override;
    void Execute(uint32_t nThreadID) override;
    UnitInfluenceJob(GameCore::AI::UnitInfluenceJob &&) noexcept;
private:
    GameCore::PlayerTypes m_eForPlayer{};  // 0x28
    UnitVector* m_paUnits;  // 0x30
    AvailableUnitsVector* m_paAvailableUnits;  // 0x38
    InfluenceVector* m_paInfluence;  // 0x40
    InfluenceVector* m_paReligiousInfluence{};  // 0x48
    Platform::CriticalSection * m_pkInfluenceLock;  // 0x50
    Simulation::DistrictConstruction::World* sites_{};
    const Simulation::CoastalRaid::Capture* raids_{};
    const Simulation::InfluenceSearch* search_{};
    std::span<const Simulation::Movement::Plot> plots_{};
};

} // namespace GameCore::AI
