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
