#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IYieldManager1.hpp"

namespace GameCore::Exports {

class YieldManager : public GameCore::Interfaces::IYieldManager1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    YieldManager(GameCore::Map::Improvement::Yields * pkYieldManager);
    ~YieldManager();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c94890
    int GetYieldFrom(GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield, unsigned int uiPlotIndex) override;
    // XP2 declaration 0x2c948f0
    int GetYieldFrom(GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, unsigned int uiPlotIndex) override;
    // XP2 declaration 0x2c94950
    int GetPlayerYieldFrom(GameCore::PlayerTypes ePlayer, GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, unsigned int uiPlotIndex, GameCore::Interfaces::YieldContributions::Container * pkContributions) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Map::Improvement::Yields * m_pkYieldManager;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace GameCore::Exports
