#pragma once

#include "XP2/Types.hpp"

#include "Simulation/Initialization/Types.hpp"
#include <string>

#include <iosfwd>
#include <span>

namespace Simulation::Initialization { struct StartingGrants; }
namespace GameCore::Player {

// The player grant state owns the counters and selection flags. Supply the
// corresponding definition keys in the same civilization collection order.
struct NameManager {
    Simulation::Initialization::StartingGrants& grants;
    Simulation::Initialization::Id owner;
    std::span<const std::string> keys;
    std::uint64_t archive_id = Simulation::Initialization::none;

    NameManager(Simulation::Initialization::StartingGrants&, Simulation::Initialization::Id, std::span<const std::string> keys = {});
    void Initialize();
    void Uninitialize();
    void PadNameUsageCount();
    [[nodiscard]] const char* GetNextCitizenName(Simulation::Initialization::Id source);
    [[nodiscard]] const char* GetCitizenNameFromIndex(Simulation::Initialization::Id index) const;
    [[nodiscard]] Simulation::Initialization::Id GetIndexFromCitizenName(const char*) const;

public:
    // XP2 declaration 0x2b33f50
    void Destruct();
};

std::ostream& operator<<(std::ostream&, const NameManager&);
std::istream& operator>>(std::istream&, NameManager&);

} // namespace GameCore::Player
