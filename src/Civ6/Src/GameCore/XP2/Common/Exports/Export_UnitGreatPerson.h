#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class GreatPerson; }
namespace GameCore::UnitGreatPerson::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitGreatPerson.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class UnitGreatPerson : public GameCore::Interfaces::IUnitGreatPerson1 {
protected:
    GameCore::Unit::GreatPerson * m_pkGreatPerson;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c94120
    UnitGreatPerson(GameCore::Unit::GreatPerson * pkGreatPerson);
    // XP2 declaration 0x2c94150
    ~UnitGreatPerson();
    // XP2 declaration 0x2c94160
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c941d0
    virtual GameCore::GreatPersonIndividualTypes GetIndividual() const;
    // XP2 declaration 0x2c941e0
    virtual GameCore::GreatPersonClassTypes GetClass() const;
    // XP2 declaration 0x2c941f0
    virtual int GetActionCharges() const;
    // XP2 declaration 0x2c94200
    virtual void FillCache(GameCore::UnitGreatPerson::Reflection::Variants1 * pkBuffer);
protected:
    // XP2 declaration 0x2c941c0
    virtual void Destroy();
    // XP2 declaration 0x2c94250
    unsigned int IncrementReference();
    // XP2 declaration 0x2c94260
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c94100
    static void operator delete(void * p);
    // XP2 declaration 0x2c94110
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitGreatPerson_Reflection.h"
namespace GameCore::Exports {
inline UnitGreatPerson::UnitGreatPerson(GameCore::Unit::GreatPerson * pkGreatPerson)
    : m_pkGreatPerson(pkGreatPerson), m_uiRefCount(1) {}
}
namespace GameCore::Exports {
inline void UnitGreatPerson::Destroy() {
    DecrementReference();
}
}
namespace GameCore::Exports {
inline unsigned int UnitGreatPerson::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int UnitGreatPerson::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline void * UnitGreatPerson::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IUnitGreatPerson1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnitGreatPerson1*>(this);
    }
    return nullptr;
}
}
namespace GameCore::Exports {
inline UnitGreatPerson::~UnitGreatPerson() = default;
}
