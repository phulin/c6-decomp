#include "GameCore/Cache/Unit/Experience.hpp"
#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/UnitExperience.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/UnitExperience/Reflection/Variants1.hpp"
#include "au/GameCore/Exports/UnitExperience.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93f60
UnitExperience::UnitExperience(GameCore::Unit::Experience * pkExperience)
    : m_pkExperience(pkExperience), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c94000
void UnitExperience::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c940d0
unsigned int UnitExperience::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c940e0
unsigned int UnitExperience::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c93f40
void UnitExperience::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c93f50
void * UnitExperience::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c93fa0
void * UnitExperience::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IUnitExperience1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnitExperience1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
UnitExperience::~UnitExperience() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c94010
void UnitExperience::FillCache(GameCore::UnitExperience::Reflection::Constants1 * pkBuffer) {
    GameCore::Cache::Unit::Experience::Fill(m_pkExperience, pkBuffer);
}

// Linux XP2 RVA 0x2c94020
void UnitExperience::FillCache(GameCore::UnitExperience::Reflection::Variants1 * pkBuffer) {
    GameCore::Cache::Unit::Experience::Fill(m_pkExperience, pkBuffer);
}

} // namespace GameCore::Exports
