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
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Definition_IProperties.cpp",
            30, 51, 0) PropertyManager();
    }
    return m_pkPropertyManager;
}
}
