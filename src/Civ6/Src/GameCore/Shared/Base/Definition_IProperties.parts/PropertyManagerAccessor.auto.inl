#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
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
