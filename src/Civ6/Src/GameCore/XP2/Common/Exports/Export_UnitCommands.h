#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitCommands.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class UnitCommands : public GameCore::Interfaces::IUnitCommands1 {
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c93e00
    UnitCommands();
    // XP2 declaration 0x2c93e20
    ~UnitCommands();
    // XP2 declaration 0x2c93e30
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c93ea0
    virtual bool CanStart(const GameCore::Player::ComponentID & kUnit, GameCore::Unit::Commands::Types::TypeHash eCommand, const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, ::Data::TypedVariantMap * pkResults) const;
    // XP2 declaration 0x2c93ec0
    virtual void Request(const GameCore::Player::ComponentID & kUnit, GameCore::Unit::Commands::Types::TypeHash eCommand, const ::Data::TypedVariantMap & kParameters) const;
protected:
    // XP2 declaration 0x2c93e90
    virtual void Destroy();
    // XP2 declaration 0x2c93f10
    unsigned int IncrementReference();
    // XP2 declaration 0x2c93f20
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c93de0
    static void operator delete(void * p);
    // XP2 declaration 0x2c93df0
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline unsigned int UnitCommands::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93f10
inline unsigned int UnitCommands::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
