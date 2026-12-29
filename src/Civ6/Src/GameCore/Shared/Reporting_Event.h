#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Reporting::Event {

struct Type {
    uint m_hType;
    uint m_hSubType;
    // XP2 declaration 0x2021020
    Type(uint hType);
    // XP2 declaration 0x206dd00
    Type(uint hType, uint hSubType);
};

} // namespace GameCore::Reporting::Event

namespace Data { class TypedVariantMap; }

namespace GameCore::Reporting::Event {

using ParameterMap = ::Data::TypedVariantMap;

} // namespace GameCore::Reporting::Event
