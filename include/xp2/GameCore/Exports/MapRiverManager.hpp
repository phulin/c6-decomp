#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IMapRiverManager1.hpp"

namespace xp2::GameCore::Exports {

class MapRiverManager : public GameCore::Interfaces::IMapRiverManager1 {
public:
    // XP2 declaration 0x2c8b7e0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8b7f0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8b800
    MapRiverManager(const GameCore::Map::River::Manager * pkMapRiverManager);
    // XP2 declaration 0x2c8b840
    MapRiverManager(const GameCore::Cache::Map::River::Manager * pkMapRiverManager);
    // XP2 declaration 0x2c8b880
    ~MapRiverManager();
    // XP2 declaration 0x2c8b890
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c8b8f0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8b900
    virtual unsigned int GetNumRivers() const;
    // XP2 declaration 0x2c8b940
    virtual GameCore::NamedRiverTypes GetRiverTypeAtIndex(unsigned int uiIndex) const;
    // XP2 declaration 0x2c8b990
    virtual GameCore::Interfaces::NamedRiverTypesVector GetRiverTypes(int iPlotIndex) const;
    // XP2 declaration 0x2c8b9f0
    // DWARF: virtual Localization::String GetRiverNameString(int iPlotIndex) const;
    virtual xp2::Type<"Localization::String"> GetRiverNameString(int iPlotIndex) const;
    // XP2 declaration 0x2c8ba50
    // DWARF: virtual Localization::String GetRiverName(GameCore::NamedRiverTypes eRiver) const;
    virtual xp2::Type<"Localization::String"> GetRiverName(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2c8bab0
    virtual GameCore::PlotCoord GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2c8bb10
    virtual int GetNumFloodableRivers() const;
    // XP2 declaration 0x2c8bb50
    virtual int GetNumFloods() const;
    // XP2 declaration 0x2c8bb90
    virtual GameCore::NamedRiverTypes GetRiverForFloodplain(int iPlotIndex) const;
    // XP2 declaration 0x2c8bbe0
    virtual bool CanBeFlooded(int iPlotIndex) const;
    // XP2 declaration 0x2c8bc30
    virtual bool IsFlooded(int iPlotIndex, GameCore::Map::Reflection::RiverFlood1 * pkFloodInfo) const;
protected:
    // XP2 declaration 0x2c8bcb0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8bcc0
    unsigned int DecrementReference();
private:
    const GameCore::Map::River::Manager * m_pkMapRiverManager;  // 0x8
    const GameCore::Cache::Map::River::Manager * m_pkCacheMapRiverManager;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
