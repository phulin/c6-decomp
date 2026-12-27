#pragma once
#include "GameCore/Definition/IProperties.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Definition/PropertyManagerAccessor.hpp"
#include "Platform/Memory.hpp"
#include "Database/IDatabaseQuery1.hpp"
namespace GameCore::Definition {
inline IProperties::IProperties() : m_pkProperties(nullptr) {}
}
namespace GameCore::Definition {
inline IProperties::~IProperties() { delete m_pkProperties; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Property* IProperties::FindProperty(uint hID) const {
    return m_pkProperties ? m_pkProperties->FindVariant(hID) : nullptr;
}
}
