#pragma once

#include "FAutoArchive.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Map/Instance.hpp"

#include <iosfwd>

namespace Simulation { struct PlayerCitiesStream; }
namespace Simulation::CityTransfer { struct World; }

namespace GameCore::City {

class Manager : public GameCore::City::CManager {
public:
    // XP2 declaration 0x28ba220
    static unsigned int GetNumOriginalAICities(bool neverHuman);
    static ::FAutoArchive* CreateCity(const ::Simulation::PlayerCitiesStream&, const ::FAutoArchiveHeader&,
                                        std::istream&);
    static bool DestroyCity(::Simulation::CityTransfer::World&, const ::FAutoArchiveHeader&);
    // XP2 declaration 0x28bc600
    // DWARF: static FAutoArchive * CreateDistrict(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static ::FAutoArchive * CreateDistrict(::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x28bc690
    // DWARF: static bool DestroyDistrict(FAutoArchiveHeader & destroyArchive);
    static bool DestroyDistrict(::FAutoArchiveHeader & destroyArchive);
};

} // namespace GameCore::City
