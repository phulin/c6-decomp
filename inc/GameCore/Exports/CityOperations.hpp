#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class ComponentID; }

#include "GameCore/City/Operations/Types/TypeHash.hpp"
#include "GameCore/Interfaces/ICityOperations1.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Exports {

class CityOperations : public GameCore::Interfaces::ICityOperations1 {
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c7be80
    CityOperations();
    // XP2 declaration 0x2c7bea0
    ~CityOperations();
    // XP2 declaration 0x2c7beb0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c7bf20
    virtual bool CanStart(const GameCore::Player::ComponentID & kCity, GameCore::City::Operations::Types::TypeHash eOperation, const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, ::Data::TypedVariantMap * pkResults);
    // XP2 declaration 0x2c7c010
    virtual void Request(const GameCore::Player::ComponentID & kCity, GameCore::City::Operations::Types::TypeHash eOperation, const ::Data::TypedVariantMap & kParameters);
protected:
    // XP2 declaration 0x2c7bf10
    virtual void Destroy();
    // XP2 declaration 0x2c7c140
    unsigned int IncrementReference();
    // XP2 declaration 0x2c7c150
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c7be60
    static void operator delete(void * p);
    // XP2 declaration 0x2c7be70
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
