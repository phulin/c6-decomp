#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::MapFeatureManager
namespace GameCore::Exports {
class MapFeatureManager : public GameCore::Interfaces::IMapFeatureManager1 {
public:
    // XP2 declaration 0x2c8afb0
    MapFeatureManager(const GameCore::Map::Feature::Manager * pkMapFeatureManager);
    // XP2 declaration 0x2c8aff0
    MapFeatureManager(const GameCore::Cache::Map::Feature::Manager * pkMapFeatureManager);
    // XP2 declaration 0x2c8b030
    ~MapFeatureManager();
    // XP2 declaration 0x2c8b040
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8b0b0
    virtual bool IsVolcano(int iPlotIndex) const;  // virtual slot 2
    // XP2 declaration 0x2c8b0e0
    virtual uint GetNumVolcanoes() const;  // virtual slot 3
    // XP2 declaration 0x2c8b110
    virtual GameCore::NamedVolcanoTypes GetVolcanoTypeAtIndex(uint uiIndex) const;  // virtual slot 4
    // XP2 declaration 0x2c8b140
    virtual GameCore::NamedVolcanoTypes GetVolcanoType(int iPlotIndex) const;  // virtual slot 5
    // XP2 declaration 0x2c8b170
    virtual GameCore::Interfaces::IMapFeatureManager1::NamedVolcanoTypesVector GetVolcanosEffecting(int iPlotIndex) const;  // virtual slot 6
    // XP2 declaration 0x2c8b1b0
    virtual Localization::String GetVolcanoName(int iPlotIndex) const;  // virtual slot 7
    // XP2 declaration 0x2c8b200
    virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const;  // virtual slot 8
    // XP2 declaration 0x2c8b250
    virtual GameCore::PlotCoord GetVolcanoLocation(GameCore::NamedVolcanoTypes eVolcano) const;  // virtual slot 9
    // XP2 declaration 0x2c8b2a0
    virtual int GetPercentVolcanoesActive() const;  // virtual slot 10
    // XP2 declaration 0x2c8b2d0
    virtual int GetNumActiveVolcanoes() const;  // virtual slot 11
    // XP2 declaration 0x2c8b300
    virtual int GetTotalVolcanoes() const;  // virtual slot 12
    // XP2 declaration 0x2c8b330
    virtual int GetNumNormalVolcanoes(bool bMustBeNamed) const;  // virtual slot 13
    // XP2 declaration 0x2c8b370
    virtual int GetNumEruptions() const;  // virtual slot 14
    // XP2 declaration 0x2c8b3a0
    virtual bool CanSufferEruption(int iPlotIndex) const;  // virtual slot 15
    // XP2 declaration 0x2c8b3d0
    virtual bool IsActive(int iPlotIndex) const;  // virtual slot 16
    // XP2 declaration 0x2c8b400
    virtual bool IsErupting(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;  // virtual slot 17
    // XP2 declaration 0x2c8b430
    virtual bool IsAffectedByEruption(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;  // virtual slot 18
    // XP2 declaration 0x2c8b460
    virtual GameCore::FixedPoint GetVolcanicPeriod(int iPlotIndex, int minSeverity) const;  // virtual slot 19
protected:
    const GameCore::Map::Feature::Manager * m_pkMapFeatureManager;  // offset 0x8
    const GameCore::Cache::Map::Feature::Manager * m_pkCacheMapFeatureManager;  // offset 0x10
    // XP2 declaration 0x2c8b0a0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c8b4d0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8b4e0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8af90
    static void operator delete(void * p);
    // XP2 declaration 0x2c8afa0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
