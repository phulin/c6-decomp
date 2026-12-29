#pragma once

#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
namespace GameCore::Reporting::ConfigurationEvent {
inline Type::Type(uint hType, uint hSubType)
    : m_hType(hType), m_hSubType(hSubType) {}
}
