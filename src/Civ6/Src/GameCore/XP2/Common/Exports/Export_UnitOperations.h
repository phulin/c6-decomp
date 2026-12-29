#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class UnitOperations : public GameCore::Interfaces::IUnitOperations1 {
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c942a0
    UnitOperations();
    // XP2 declaration 0x2c942c0
    ~UnitOperations();
    // XP2 declaration 0x2c942d0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c94340
    virtual bool CanStart(const GameCore::Player::ComponentID & kUnit, GameCore::Unit::Operations::Types::TypeHash eOperation, const ::Data::TypedVariantMap & kParameters, bool bIsExclusionTest, ::Data::TypedVariantMap * pkResults) const;
    // XP2 declaration 0x2c94350
    virtual void Request(const GameCore::Player::ComponentID & kUnit, GameCore::Unit::Operations::Types::TypeHash eOperation, const ::Data::TypedVariantMap & kParameters) const;
protected:
    // XP2 declaration 0x2c94330
    virtual void Destroy();
    // XP2 declaration 0x2c943a0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c943b0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c94280
    static void operator delete(void * p);
    // XP2 declaration 0x2c94290
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline unsigned int UnitOperations::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c943a0
inline unsigned int UnitOperations::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
