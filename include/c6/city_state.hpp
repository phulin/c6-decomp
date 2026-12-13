#pragma once

#if 0 // XP2 scaffold
// GameCore::City::Instance::BuildingYields
namespace GameCore::City {
struct Instance::BuildingYields {
public:
    // XP2 declaration 0x2718770
    ~BuildingYields();
    // XP2 declaration 0x271bc90
    GameCore::City::Instance::BuildingYields & operator=(const GameCore::City::Instance::BuildingYields &);
    // XP2 declaration 0x271bcb0
    BuildingYields(const GameCore::City::Instance::BuildingYields &);
    // XP2 declaration 0x28b8980
    BuildingYields();
    GameCore::BuildingTypes m_eBuildingType;  // offset 0x0
    GameCore::YieldIndexList<GameCore::FixedPoint> m_axYields;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Manager
namespace GameCore::City {
class Manager : public GameCore::City::CManager {
public:
    // XP2 declaration 0x28bc470
    static FAutoArchive * CreateCity(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x28bc500
    static bool DestroyCity(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x28bc600
    static FAutoArchive * CreateDistrict(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x28bc690
    static bool DestroyDistrict(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x28ba220
    static uint GetNumOriginalAICities(bool neverHuman);
};
}
#endif // XP2 scaffold
