#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Reporting::ConfigurationEvent {

struct Type {
    uint m_hType;
    uint m_hSubType;
    Type(uint);
    // XP2 declaration 0x263d870
    Type(uint hType, uint hSubType);
};

} // namespace GameCore::Reporting::ConfigurationEvent

namespace Data { class TypedVariantVectorMap; }

namespace GameCore::Reporting::ConfigurationEvent {

using ParameterMap = ::Data::TypedVariantVectorMap;

} // namespace GameCore::Reporting::ConfigurationEvent

namespace Data { class TypedVariantMap; }

namespace GameCore::Reporting::ConfigurationEvent {

using ConfigurationValues = ::Data::TypedVariantMap;

inline Type::Type(uint hType, uint hSubType)
    : m_hType(hType), m_hSubType(hSubType) {}
}
