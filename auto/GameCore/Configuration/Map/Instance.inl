#pragma once
#include "GameCore/Configuration/Map/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
namespace GameCore::Configuration::Map {
inline const Data::TypedVariantMap& Instance::GetValues() const {
    return *m_pkVariants;
}
}
