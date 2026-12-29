#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitGreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Types/Types_GUID.h"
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
