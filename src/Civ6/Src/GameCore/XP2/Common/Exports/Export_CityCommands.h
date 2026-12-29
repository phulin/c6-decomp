#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCommands.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityCommands.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class CityCommands : public GameCore::Interfaces::ICityCommands1 {
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c7b270
    CityCommands();
    // XP2 declaration 0x2c7b290
    ~CityCommands();
    // XP2 declaration 0x2c7b2a0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c7b310
    virtual bool CanStart(const GameCore::Player::ComponentID & kCityOrDistrict, GameCore::City::Commands::Types::TypeHash eCommand, const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, ::Data::TypedVariantMap * pkResults);
    // XP2 declaration 0x2c7b470
    virtual void Request(const GameCore::Player::ComponentID & kCityOrDistrict, GameCore::City::Commands::Types::TypeHash eCommand, const ::Data::TypedVariantMap & kParameters);
protected:
    // XP2 declaration 0x2c7b300
    virtual void Destroy();
    // XP2 declaration 0x2c7b590
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7b5a0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7b250
    static void operator delete(void * p);
    // XP2 declaration 0x2c7b260
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline unsigned int CityCommands::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b590
inline unsigned int CityCommands::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
