#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitRockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitRockBand_Reflection.h"
namespace GameCore::Exports {
inline UnitRockBand::UnitRockBand(GameCore::Unit::RockBand * pkRockBand)
    : m_pkRockBand(pkRockBand), m_uiRefCount(1) {}
}
namespace GameCore::Exports {
inline void UnitRockBand::Destroy() {
    DecrementReference();
}
}
namespace GameCore::Exports {
inline unsigned int UnitRockBand::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int UnitRockBand::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline void * UnitRockBand::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IUnitRockBand1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnitRockBand1*>(this);
    }
    return nullptr;
}
}
namespace GameCore::Exports {
inline UnitRockBand::~UnitRockBand() = default;
}
