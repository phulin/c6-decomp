#pragma once

#include "FAutoArchive.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

#include "Simulation/Initialization/Types.hpp"
#include <string>

#include <iosfwd>
#include <span>

namespace Simulation::Initialization { struct StartingGrants; }
namespace GameCore::Player {

struct NameManager {
    using Counts = ::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0>>;
    FAutoArchiveClassContainer<NameManager> m_syncArchive;
    Instance* m_pPlayer;
    FAutoVariable<Counts, NameManager> m_aiCitizenNameUsageCount{"m_aiCitizenNameUsageCount", m_syncArchive};

    // Civilization definitions and gameplay RNG come from the starting grants.
    Simulation::Initialization::StartingGrants& grants;
    Simulation::Initialization::Id owner;
    std::span<const std::string> keys{};

    NameManager(Simulation::Initialization::StartingGrants&, Simulation::Initialization::Id,
                Instance*, Simulation::ArchiveSync* sync = nullptr);
    ~NameManager();
    [[nodiscard]] const Counts& UsageCounts() const;
    Counts& EditUsageCounts();
    Simulation::Initialization::Id GetNextCitizenNameIndex(Simulation::Initialization::Id source);
    void Initialize();
    void Uninitialize();
    void PadNameUsageCount();
    [[nodiscard]] const char* GetNextCitizenName(Simulation::Initialization::Id source);
    [[nodiscard]] const char* GetCitizenNameFromIndex(Simulation::Initialization::Id index) const;
    [[nodiscard]] Simulation::Initialization::Id GetIndexFromCitizenName(const char*) const;
};

std::ostream& operator<<(std::ostream&, const NameManager&);
std::istream& operator>>(std::istream&, NameManager&);

} // namespace GameCore::Player
