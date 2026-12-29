#pragma once
#include "GameCore/Definition/PropertyManagerAccessor.hpp"
#include "Data/TypedVariantManager.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Definition {
inline PropertyManagerAccessor::PropertyManagerAccessor() : m_pkPropertyManager(nullptr) {}
}
namespace GameCore::Definition {
inline PropertyManagerAccessor::~PropertyManagerAccessor() { delete m_pkPropertyManager; }
}
namespace GameCore::Definition {
inline PropertyManager * PropertyManagerAccessor::Get() {
    if (!m_pkPropertyManager) {
        m_pkPropertyManager = new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE("Definition_IProperties.cpp"),
            30, 51, 0) PropertyManager();
    }
    return m_pkPropertyManager;
}
}
