#pragma once

#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"

namespace GameCore::Reporting::ConfigurationEvent {

bool Enable(bool enabled);
int Send(Type, Data::TypedVariantMap&);
int Send(Type, PlayerTypes, Data::TypedVariantMap&);
// XP2 declaration 0x2d48f80
bool IsEnabled();
// XP2 declaration 0x2d48f90
bool IsSuspended();
} // namespace GameCore::Reporting::ConfigurationEvent
