#pragma once

#include "FAutoArchive.hpp"

#include <cstddef>

namespace GameCore::City { struct Instance; }

namespace Simulation::FoundCity {

// Cultural identity has a separate archive between the last two city fields.
// Its C++ owner lives in the base view, so unwind this boundary explicitly.
struct CityArchive : FAutoArchive {
    FAutoArchive& identity;
    CityArchive(GameCore::City::Instance&, ArchiveSync*);
    ~CityArchive();
    void ReleasePowerAndIdentity() noexcept;

    // Later logical fields must unwind before the preceding typed auto variable.
    struct Through {
        CityArchive& archive;
        const void* value;
        ~Through();
    };

    struct Tail {
        CityArchive& archive;
        std::size_t first = archive.variables.size();
        ~Tail();
    };
};

} // namespace Simulation::FoundCity
