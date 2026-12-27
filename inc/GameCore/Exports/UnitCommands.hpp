#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class ComponentID; }

#include "GameCore/Interfaces/IUnitCommands1.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Exports {

class UnitCommands : public GameCore::Interfaces::IUnitCommands1 {
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c93e00
    UnitCommands();
    // XP2 declaration 0x2c93e20
    ~UnitCommands() = default;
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
