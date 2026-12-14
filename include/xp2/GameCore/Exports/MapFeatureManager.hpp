#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IMapFeatureManager1.hpp"

namespace xp2::GameCore::Exports {

class MapFeatureManager : public GameCore::Interfaces::IMapFeatureManager1 {
public:
    // XP2 declaration 0x2c8af90
    static void operator delete(void * p);
    // XP2 declaration 0x2c8afa0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8afb0
    MapFeatureManager(const GameCore::Map::Feature::Manager * pkMapFeatureManager);
    // XP2 declaration 0x2c8aff0
    MapFeatureManager(const GameCore::Cache::Map::Feature::Manager * pkMapFeatureManager);
    // XP2 declaration 0x2c8b030
    ~MapFeatureManager();
    // XP2 declaration 0x2c8b040
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c8b0a0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8b0b0
    virtual bool IsVolcano(int iPlotIndex) const;
    // XP2 declaration 0x2c8b0e0
    virtual unsigned int GetNumVolcanoes() const;
    // XP2 declaration 0x2c8b110
    virtual GameCore::NamedVolcanoTypes GetVolcanoTypeAtIndex(unsigned int uiIndex) const;
    // XP2 declaration 0x2c8b140
    virtual GameCore::NamedVolcanoTypes GetVolcanoType(int iPlotIndex) const;
    // XP2 declaration 0x2c8b170
    // DWARF: virtual GameCore::Interfaces::IMapFeatureManager1::NamedVolcanoTypesVector GetVolcanosEffecting(int iPlotIndex) const;
    virtual xp2::Type<"GameCore::Interfaces::IMapFeatureManager1::NamedVolcanoTypesVector"> GetVolcanosEffecting(int iPlotIndex) const;
    // XP2 declaration 0x2c8b1b0
    // DWARF: virtual Localization::String GetVolcanoName(int iPlotIndex) const;
    virtual xp2::Type<"Localization::String"> GetVolcanoName(int iPlotIndex) const;
    // XP2 declaration 0x2c8b200
    // DWARF: virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const;
    virtual xp2::Type<"Localization::String"> GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const;
    // XP2 declaration 0x2c8b250
    virtual GameCore::PlotCoord GetVolcanoLocation(GameCore::NamedVolcanoTypes eVolcano) const;
    // XP2 declaration 0x2c8b2a0
    virtual int GetPercentVolcanoesActive() const;
    // XP2 declaration 0x2c8b2d0
    virtual int GetNumActiveVolcanoes() const;
    // XP2 declaration 0x2c8b300
    virtual int GetTotalVolcanoes() const;
    // XP2 declaration 0x2c8b330
    virtual int GetNumNormalVolcanoes(bool bMustBeNamed) const;
    // XP2 declaration 0x2c8b370
    virtual int GetNumEruptions() const;
    // XP2 declaration 0x2c8b3a0
    virtual bool CanSufferEruption(int iPlotIndex) const;
    // XP2 declaration 0x2c8b3d0
    virtual bool IsActive(int iPlotIndex) const;
    // XP2 declaration 0x2c8b400
    virtual bool IsErupting(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;
    // XP2 declaration 0x2c8b430
    virtual bool IsAffectedByEruption(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;
    // XP2 declaration 0x2c8b460
    virtual GameCore::FixedPoint GetVolcanicPeriod(int iPlotIndex, int minSeverity) const;
protected:
    // XP2 declaration 0x2c8b4d0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8b4e0
    unsigned int DecrementReference();
private:
    const GameCore::Map::Feature::Manager * m_pkMapFeatureManager;  // 0x8
    const GameCore::Cache::Map::Feature::Manager * m_pkCacheMapFeatureManager;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
