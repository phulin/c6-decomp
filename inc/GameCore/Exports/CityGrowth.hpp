#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::City { class Growth; }
namespace GameCore::City { class Growth; }
namespace GameCore::CityGrowth::Reflection { struct Constants1; }
namespace GameCore::CityGrowth::Reflection { struct Variants1; }

#include "GameCore/Interfaces/ICityGrowth1.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Exports {

class CityGrowth : public GameCore::Interfaces::ICityGrowth1 {
protected:
    GameCore::City::Growth * m_pkGrowth;
    const GameCore::Cache::City::Growth * m_pkCacheGrowth;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c7bcd0
    CityGrowth(GameCore::City::Growth * pkGrowth);
    // XP2 declaration 0x2c7bd10
    CityGrowth(const GameCore::Cache::City::Growth * pkGrowth);
    // XP2 declaration 0x2c7bd50
    ~CityGrowth() = default;
    // XP2 declaration 0x2c7bd60
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c7bdd0
    virtual void FillCache(GameCore::CityGrowth::Reflection::Constants1 * pkData);
    // XP2 declaration 0x2c7bde0
    virtual void FillCache(GameCore::CityGrowth::Reflection::Variants1 * pkData, bool bOnlyChanged);
protected:
    // XP2 declaration 0x2c7bdc0
    virtual void Destroy();
    // XP2 declaration 0x2c7be30
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7be40
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7bcb0
    static void operator delete(void * p);
    // XP2 declaration 0x2c7bcc0
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
