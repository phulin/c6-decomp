#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IYieldManager1.hpp"

namespace xp2::GameCore::Exports {

class YieldManager : public GameCore::Interfaces::IYieldManager1 {
public:
    // XP2 declaration 0x2c947c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c947d0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c947e0
    YieldManager(GameCore::Map::Improvement::Yields * pkYieldManager);
    // XP2 declaration 0x2c94810
    ~YieldManager();
    // XP2 declaration 0x2c94820
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c94880
    virtual void Destroy();
public:
    // XP2 declaration 0x2c94890
    virtual int GetYieldFrom(GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield, unsigned int uiPlotIndex);
    // XP2 declaration 0x2c948f0
    virtual int GetYieldFrom(GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, unsigned int uiPlotIndex);
    // XP2 declaration 0x2c94950
    virtual int GetPlayerYieldFrom(GameCore::PlayerTypes ePlayer, GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, unsigned int uiPlotIndex, GameCore::Interfaces::YieldContributions::Container * pkContributions);
protected:
    // XP2 declaration 0x2c94b80
    unsigned int IncrementReference();
    // XP2 declaration 0x2c94b90
    unsigned int DecrementReference();
private:
    GameCore::Map::Improvement::Yields * m_pkYieldManager;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace xp2::GameCore::Exports
