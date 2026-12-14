#pragma once

#include "FAutoArchive.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Map/Instance.hpp"

#include <iosfwd>

namespace c6 { struct PlayerCitiesStream; }
namespace c6::city_transfer { struct World; }

namespace GameCore::City {

class Manager : public GameCore::City::CManager {
public:
    // XP2 declaration 0x28ba220
    static unsigned int GetNumOriginalAICities(bool neverHuman);
    static ::c6::FAutoArchive* CreateCity(const ::c6::PlayerCitiesStream&, const ::c6::FAutoArchiveHeader&,
                                        std::istream&);
    static bool DestroyCity(::c6::city_transfer::World&, const ::c6::FAutoArchiveHeader&);
    // XP2 declaration 0x28bc600
    // DWARF: static FAutoArchive * CreateDistrict(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static ::c6::FAutoArchive * CreateDistrict(::c6::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x28bc690
    // DWARF: static bool DestroyDistrict(FAutoArchiveHeader & destroyArchive);
    static bool DestroyDistrict(::c6::FAutoArchiveHeader & destroyArchive);
};

} // namespace GameCore::City
