#include "GameCore/Exports/Context.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Exports/DiplomacyManager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "au/GameCore/Exports/DiplomacyManager.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85560
DiplomacyManager::DiplomacyManager()
    : m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c855f0
void DiplomacyManager::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c85720
unsigned int DiplomacyManager::IncrementReference() {
    return ++m_uiRefCount;
}

// Linux XP2 RVA 0x2c85730
unsigned int DiplomacyManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85540
void DiplomacyManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c85550
void * DiplomacyManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}


// Linux XP2 RVA 0x2c85590
void * DiplomacyManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IDiplomacyManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IDiplomacyManager1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
DiplomacyManager::~DiplomacyManager() = default;
}
