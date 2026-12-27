#pragma once
#include "GameCore/Definition/PropertyManagerAccessor.hpp"
namespace GameCore::Definition {
inline PropertyManagerAccessor::PropertyManagerAccessor() : m_pkPropertyManager(nullptr) {}
}
namespace GameCore::Definition {
inline PropertyManagerAccessor::~PropertyManagerAccessor() { delete m_pkPropertyManager; }
}
