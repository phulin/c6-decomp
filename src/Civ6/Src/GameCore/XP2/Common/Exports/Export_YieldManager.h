#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Improvement { class Yields; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IYieldManager.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class YieldManager : public GameCore::Interfaces::IYieldManager1 {
protected:
    GameCore::Map::Improvement::Yields * m_pkYieldManager;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c947e0
    YieldManager(GameCore::Map::Improvement::Yields * pkYieldManager);
    // XP2 declaration 0x2c94810
    ~YieldManager();
    // XP2 declaration 0x2c94820
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c94890
    virtual int GetYieldFrom(GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield, uint uiPlotIndex);
    // XP2 declaration 0x2c948f0
    virtual int GetYieldFrom(GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, uint uiPlotIndex);
    // XP2 declaration 0x2c94950
    virtual int GetPlayerYieldFrom(GameCore::PlayerTypes ePlayer, GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, uint uiPlotIndex, GameCore::Interfaces::YieldContributions::Container * pkContributions);
protected:
    // XP2 declaration 0x2c94880
    virtual void Destroy();
    // XP2 declaration 0x2c94b80
    unsigned int IncrementReference();
    // XP2 declaration 0x2c94b90
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c947c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c947d0
    static void * operator new(size_t bytes);
};

inline unsigned int YieldManager::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int YieldManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
