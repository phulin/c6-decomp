#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IMapRiverManager1.hpp"

namespace GameCore::Exports {

class MapRiverManager : public GameCore::Interfaces::IMapRiverManager1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    MapRiverManager(const GameCore::Map::River::Manager * pkMapRiverManager);
    MapRiverManager(const GameCore::Cache::Map::River::Manager * pkMapRiverManager);
    ~MapRiverManager();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c8b900
    unsigned int GetNumRivers() const override;
    // XP2 declaration 0x2c8b940
    GameCore::NamedRiverTypes GetRiverTypeAtIndex(unsigned int uiIndex) const override;
    // XP2 declaration 0x2c8b990
    GameCore::Interfaces::NamedRiverTypesVector GetRiverTypes(int iPlotIndex) const override;
    // XP2 declaration 0x2c8b9f0
    // DWARF: virtual Localization::String GetRiverNameString(int iPlotIndex) const;
    Localization::String GetRiverNameString(int iPlotIndex) const override;
    // XP2 declaration 0x2c8ba50
    // DWARF: virtual Localization::String GetRiverName(GameCore::NamedRiverTypes eRiver) const;
    Localization::String GetRiverName(GameCore::NamedRiverTypes eRiver) const override;
    // XP2 declaration 0x2c8bab0
    GameCore::PlotCoord GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const override;
    // XP2 declaration 0x2c8bb10
    int GetNumFloodableRivers() const override;
    // XP2 declaration 0x2c8bb50
    int GetNumFloods() const override;
    // XP2 declaration 0x2c8bb90
    GameCore::NamedRiverTypes GetRiverForFloodplain(int iPlotIndex) const override;
    // XP2 declaration 0x2c8bbe0
    bool CanBeFlooded(int iPlotIndex) const override;
    // XP2 declaration 0x2c8bc30
    bool IsFlooded(int iPlotIndex, GameCore::Map::Reflection::RiverFlood1 * pkFloodInfo) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    const GameCore::Map::River::Manager * m_pkMapRiverManager;  // 0x8
    const GameCore::Cache::Map::River::Manager * m_pkCacheMapRiverManager;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
