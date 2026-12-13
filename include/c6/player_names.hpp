#pragma once

#include "c6/starting_grants.hpp"

#include <iosfwd>
#include <span>

namespace c6::initialization {

// The player grant state owns the counters and selection flags. Supply the
// corresponding definition keys in the same civilization collection order.
struct NameManager {
    StartingGrants& grants;
    Id owner;
    std::span<const std::string> keys;
    std::uint64_t archive_id = none;

    NameManager(StartingGrants&, Id, std::span<const std::string> keys = {});
    void Initialize();
    void Uninitialize();
    void PadNameUsageCount();
    [[nodiscard]] const char* GetNextCitizenName(Id source);
    [[nodiscard]] const char* GetCitizenNameFromIndex(Id index) const;
    [[nodiscard]] Id GetIndexFromCitizenName(const char*) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::NameManager
public:
    // XP2 declaration 0x2b33f50
    ~NameManager();
#endif // XP2 scaffold
};

std::ostream& operator<<(std::ostream&, const NameManager&);
std::istream& operator>>(std::istream&, NameManager&);

} // namespace c6::initialization
