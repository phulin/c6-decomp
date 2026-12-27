#pragma once
#include "GameCore/Definition/IProperties.hpp"
namespace GameCore::Definition {
inline IProperties::IProperties() : m_pkProperties(nullptr) {}
}
namespace GameCore::Definition {
inline IProperties::~IProperties() { delete m_pkProperties; }
}
