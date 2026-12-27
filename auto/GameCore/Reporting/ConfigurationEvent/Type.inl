#pragma once
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"
namespace GameCore::Reporting::ConfigurationEvent {
inline Type::Type(uint hType, uint hSubType)
    : m_hType(hType), m_hSubType(hSubType) {}
}
