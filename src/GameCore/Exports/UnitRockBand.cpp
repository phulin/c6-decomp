#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/UnitRockBand.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/UnitRockBand/Reflection/Variants1.hpp"
#include "au/GameCore/Exports/UnitRockBand.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c943f0
UnitRockBand::UnitRockBand(GameCore::Unit::RockBand * pkRockBand)
    : m_pkRockBand(pkRockBand), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c94490
void UnitRockBand::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c94530
unsigned int UnitRockBand::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c94540
unsigned int UnitRockBand::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c943d0
void UnitRockBand::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c943e0
void * UnitRockBand::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c94430
void * UnitRockBand::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IUnitRockBand1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnitRockBand1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
UnitRockBand::~UnitRockBand() = default;
}
