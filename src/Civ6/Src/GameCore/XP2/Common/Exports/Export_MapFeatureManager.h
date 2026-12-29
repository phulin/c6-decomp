#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map::Feature { class Manager; }
namespace GameCore::Map::Feature { class Manager; }
namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapFeatureManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class MapFeatureManager : public GameCore::Interfaces::IMapFeatureManager1 {
protected:
    const GameCore::Map::Feature::Manager * m_pkMapFeatureManager;
    const GameCore::Cache::Map::Feature::Manager * m_pkCacheMapFeatureManager;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8afb0
    MapFeatureManager(const GameCore::Map::Feature::Manager * pkMapFeatureManager);
    // XP2 declaration 0x2c8aff0
    MapFeatureManager(const GameCore::Cache::Map::Feature::Manager * pkMapFeatureManager);
    // XP2 declaration 0x2c8b030
    ~MapFeatureManager();
    // XP2 declaration 0x2c8b040
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8b0b0
    virtual bool IsVolcano(int iPlotIndex) const;
    // XP2 declaration 0x2c8b0e0
    virtual uint GetNumVolcanoes() const;
    // XP2 declaration 0x2c8b110
    virtual GameCore::NamedVolcanoTypes GetVolcanoTypeAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2c8b140
    virtual GameCore::NamedVolcanoTypes GetVolcanoType(int iPlotIndex) const;
    // XP2 declaration 0x2c8b170
    virtual GameCore::Interfaces::IMapFeatureManager1::NamedVolcanoTypesVector GetVolcanosEffecting(int iPlotIndex) const;
    // XP2 declaration 0x2c8b1b0
    virtual Localization::String GetVolcanoName(int iPlotIndex) const;
    // XP2 declaration 0x2c8b200
    virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const;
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
    // XP2 declaration 0x2c8b0a0
    virtual void Destroy();
    // XP2 declaration 0x2c8b4d0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8b4e0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8af90
    static void operator delete(void * p);
    // XP2 declaration 0x2c8afa0
    static void * operator new(size_t bytes);
};

inline unsigned int MapFeatureManager::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int MapFeatureManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline MapFeatureManager::~MapFeatureManager() = default;
}
