#pragma once
#include "GameCore/Exports/UnitRockBand.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/UnitRockBand/Reflection/Variants1.hpp"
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
