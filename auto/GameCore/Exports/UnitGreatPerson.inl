#pragma once
#include "GameCore/Exports/UnitGreatPerson.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/UnitGreatPerson/Reflection/Variants1.hpp"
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
