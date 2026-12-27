#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Improvement { class Yields; }

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Interfaces/IYieldManager1.hpp"
#include "GameCore/Interfaces/YieldContributions/Container.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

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
    ~YieldManager() = default;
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

} // namespace GameCore::Exports
