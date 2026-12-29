#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantVectorMap; }

namespace GameCore::Interfaces {

using VariantParameters = ::Data::TypedVariantVectorMap;

} // namespace GameCore::Interfaces

namespace Data { class TypedVariant; }

namespace GameCore::Interfaces {

using VariantParameter = ::Data::TypedVariant;

} // namespace GameCore::Interfaces

#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class ICvUnknown {
public:
    // XP2 declaration 0x293b2f0
    static ::Types::GUID GetInterfaceId();
    // XP2 declaration 0x290bba0
    static void operator delete(void * p);
    virtual void * QueryInterface(::Types::GUID) = 0;
protected:
    virtual void Destroy() = 0;
};

// Linux XP2 RVA 0x290bba0
inline void ICvUnknown::operator delete(void * p) {
    if (p) static_cast<ICvUnknown*>(p)->Destroy();
}

} // namespace GameCore::Interfaces

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

enum class ContextUpdateResult : uint { NONE = 0, NEED_LOGIC_UPDATE = 618157636, };

inline ::Types::GUID ICvUnknown::GetInterfaceId() {
    static const ::Types::GUID id = {0xd70014ae, 0xd960, 0x4668,
            {0xbd, 0x97, 0x88, 0xa9, 0xc5, 0xb3, 0x6b, 0x9a}};
    return id;
}
}
