#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Gold; }
namespace GameCore::City { class Gold; }
namespace GameCore::CityGold::Reflection { struct Constants1; }
namespace GameCore::CityGold::Reflection { struct Variants1; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityGold.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class CityGold : public GameCore::Interfaces::ICityGold1 {
protected:
    GameCore::City::Gold * m_pkGold;
    const GameCore::Cache::City::Gold * m_pkCacheGold;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c7ba30
    CityGold(GameCore::City::Gold * pkGold);
    // XP2 declaration 0x2c7ba70
    CityGold(const GameCore::Cache::City::Gold * pkGold);
    // XP2 declaration 0x2c7bab0
    ~CityGold();
    // XP2 declaration 0x2c7bac0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c7bb30
    virtual int GetPurchaseCost(GameCore::YieldTypes ePurchaseYield, uint itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation);
    // XP2 declaration 0x2c7bb90
    virtual int GetPlotPurchaseCost(GameCore::PlotCoord kCoord);
    // XP2 declaration 0x2c7bbe0
    virtual bool CanPlaceUnit(uint unitHash);
    // XP2 declaration 0x2c7bc20
    virtual void FillCache(GameCore::CityGold::Reflection::Constants1 * pkData);
    // XP2 declaration 0x2c7bc30
    virtual void FillCache(GameCore::CityGold::Reflection::Variants1 * pkData, bool bOnlyChanged);
protected:
    // XP2 declaration 0x2c7bb20
    virtual void Destroy();
    // XP2 declaration 0x2c7bc80
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7bc90
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7ba10
    static void operator delete(void * p);
    // XP2 declaration 0x2c7ba20
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityGold_Reflection.h"
namespace GameCore::Exports {
inline unsigned int CityGold::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int CityGold::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline void CityGold::FillCache(GameCore::CityGold::Reflection::Constants1 *) {}
}
namespace GameCore::Exports {
inline void CityGold::FillCache(GameCore::CityGold::Reflection::Variants1 *, bool) {}
}
namespace GameCore::Exports {
inline CityGold::~CityGold() = default;
}
