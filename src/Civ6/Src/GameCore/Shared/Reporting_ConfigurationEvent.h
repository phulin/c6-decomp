#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace GameCore::Reporting::ConfigurationEvent { struct Type; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Reporting::ConfigurationEvent {

// XP2 declaration 0x2d48f70
bool Enable(bool bState);
// XP2 declaration 0x2d48f80
bool IsEnabled();
// XP2 declaration 0x2d48f90
bool IsSuspended();
// XP2 declaration 0x2d48fa0
int Send(GameCore::Reporting::ConfigurationEvent::Type kEvent);
// XP2 declaration 0x2d490c0
int Send(GameCore::Reporting::ConfigurationEvent::Type kEvent, GameCore::PlayerTypes ePlayer, GameCore::Reporting::ConfigurationEvent::ConfigurationValues & kConfig);
// XP2 declaration 0x2d49030
int Send(GameCore::Reporting::ConfigurationEvent::Type kEvent, GameCore::Reporting::ConfigurationEvent::ConfigurationValues & kConfig);

} // namespace GameCore::Reporting::ConfigurationEvent
