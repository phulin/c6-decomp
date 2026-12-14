#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICityGrowth1.hpp"

namespace GameCore::Exports {

class CityGrowth : public GameCore::Interfaces::ICityGrowth1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    CityGrowth(GameCore::City::Growth * pkGrowth);
    CityGrowth(const GameCore::Cache::City::Growth * pkGrowth);
    ~CityGrowth();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c7bdd0
    void FillCache(GameCore::CityGrowth::Reflection::Constants1 * pkData) override;
    // XP2 declaration 0x2c7bde0
    void FillCache(GameCore::CityGrowth::Reflection::Variants1 * pkData, bool bOnlyChanged) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::City::Growth * m_pkGrowth;  // 0x8
    const GameCore::Cache::City::Growth * m_pkCacheGrowth;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
