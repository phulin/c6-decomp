#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::YieldManager
namespace GameCore::Exports {
class YieldManager : public GameCore::Interfaces::IYieldManager1 {
public:
    // XP2 declaration 0x2c947e0
    YieldManager(GameCore::Map::Improvement::Yields * pkYieldManager);
    // XP2 declaration 0x2c94810
    ~YieldManager();
    // XP2 declaration 0x2c94820
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c94890
    virtual int GetYieldFrom(GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield, uint uiPlotIndex);  // virtual slot 2
    // XP2 declaration 0x2c948f0
    virtual int GetYieldFrom(GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, uint uiPlotIndex);  // virtual slot 3
    // XP2 declaration 0x2c94950
    virtual int GetPlayerYieldFrom(GameCore::PlayerTypes ePlayer, GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, uint uiPlotIndex, GameCore::Interfaces::YieldContributions::Container * pkContributions);  // virtual slot 4
protected:
    GameCore::Map::Improvement::Yields * m_pkYieldManager;  // offset 0x8
    // XP2 declaration 0x2c94880
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x10
protected:
    // XP2 declaration 0x2c94b80
    unsigned int IncrementReference();
    // XP2 declaration 0x2c94b90
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c947c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c947d0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
