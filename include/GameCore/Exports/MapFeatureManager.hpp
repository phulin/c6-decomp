#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IMapFeatureManager1.hpp"

namespace GameCore::Exports {

class MapFeatureManager : public GameCore::Interfaces::IMapFeatureManager1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    MapFeatureManager(const GameCore::Map::Feature::Manager * pkMapFeatureManager);
    MapFeatureManager(const GameCore::Cache::Map::Feature::Manager * pkMapFeatureManager);
    ~MapFeatureManager();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c8b0b0
    bool IsVolcano(int iPlotIndex) const override;
    // XP2 declaration 0x2c8b0e0
    unsigned int GetNumVolcanoes() const override;
    // XP2 declaration 0x2c8b110
    GameCore::NamedVolcanoTypes GetVolcanoTypeAtIndex(unsigned int uiIndex) const override;
    // XP2 declaration 0x2c8b140
    GameCore::NamedVolcanoTypes GetVolcanoType(int iPlotIndex) const override;
    // XP2 declaration 0x2c8b170
    // DWARF: virtual GameCore::Interfaces::IMapFeatureManager1::NamedVolcanoTypesVector GetVolcanosEffecting(int iPlotIndex) const;
    xp2::Type<"GameCore::Interfaces::IMapFeatureManager1::NamedVolcanoTypesVector"> GetVolcanosEffecting(int iPlotIndex) const override;
    // XP2 declaration 0x2c8b1b0
    // DWARF: virtual Localization::String GetVolcanoName(int iPlotIndex) const;
    Localization::String GetVolcanoName(int iPlotIndex) const override;
    // XP2 declaration 0x2c8b200
    // DWARF: virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const;
    Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const override;
    // XP2 declaration 0x2c8b250
    GameCore::PlotCoord GetVolcanoLocation(GameCore::NamedVolcanoTypes eVolcano) const override;
    // XP2 declaration 0x2c8b2a0
    int GetPercentVolcanoesActive() const override;
    // XP2 declaration 0x2c8b2d0
    int GetNumActiveVolcanoes() const override;
    // XP2 declaration 0x2c8b300
    int GetTotalVolcanoes() const override;
    // XP2 declaration 0x2c8b330
    int GetNumNormalVolcanoes(bool bMustBeNamed) const override;
    // XP2 declaration 0x2c8b370
    int GetNumEruptions() const override;
    // XP2 declaration 0x2c8b3a0
    bool CanSufferEruption(int iPlotIndex) const override;
    // XP2 declaration 0x2c8b3d0
    bool IsActive(int iPlotIndex) const override;
    // XP2 declaration 0x2c8b400
    bool IsErupting(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const override;
    // XP2 declaration 0x2c8b430
    bool IsAffectedByEruption(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const override;
    // XP2 declaration 0x2c8b460
    GameCore::FixedPoint GetVolcanicPeriod(int iPlotIndex, int minSeverity) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    const GameCore::Map::Feature::Manager * m_pkMapFeatureManager;  // 0x8
    const GameCore::Cache::Map::Feature::Manager * m_pkCacheMapFeatureManager;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
