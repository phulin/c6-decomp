#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/CManager.hpp"

namespace xp2::GameCore::City {

class Manager : public GameCore::City::CManager {
public:
    // XP2 declaration 0x28ba220
    static unsigned int GetNumOriginalAICities(bool neverHuman);
    // XP2 declaration 0x28bc470
    // DWARF: static FAutoArchive * CreateCity(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static xp2::Type<"FAutoArchive"> * CreateCity(xp2::Type<"FAutoArchiveHeader"> & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x28bc500
    // DWARF: static bool DestroyCity(FAutoArchiveHeader & destroyArchive);
    static bool DestroyCity(xp2::Type<"FAutoArchiveHeader"> & destroyArchive);
    // XP2 declaration 0x28bc600
    // DWARF: static FAutoArchive * CreateDistrict(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static xp2::Type<"FAutoArchive"> * CreateDistrict(xp2::Type<"FAutoArchiveHeader"> & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x28bc690
    // DWARF: static bool DestroyDistrict(FAutoArchiveHeader & destroyArchive);
    static bool DestroyDistrict(xp2::Type<"FAutoArchiveHeader"> & destroyArchive);
};

} // namespace xp2::GameCore::City
