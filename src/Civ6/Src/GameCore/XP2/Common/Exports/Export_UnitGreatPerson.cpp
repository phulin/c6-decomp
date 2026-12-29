#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnitGreatPerson.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitGreatPerson_Reflection.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitGreatPerson.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Reconstruction/auto/Types/Functions.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c94100
void UnitGreatPerson::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c94110
void * UnitGreatPerson::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c94120
UnitGreatPerson::UnitGreatPerson(GameCore::Unit::GreatPerson * pkGreatPerson)
    : m_pkGreatPerson(pkGreatPerson), m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c94160
void * UnitGreatPerson::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IUnitGreatPerson1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IUnitGreatPerson1*>(this);
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c941c0
void UnitGreatPerson::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports
