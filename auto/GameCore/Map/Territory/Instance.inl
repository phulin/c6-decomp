#pragma once
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Territory/Instance.inl"
inline bool GameCore::Map::Territory::Instance::IsLake() const {
    return m_bIsLake;
}
inline bool GameCore::Map::Territory::Instance::IsSea() const {
    return m_bIsSea;
}
namespace GameCore::Map {
inline const GameCore::Map::Territory::Boundaries & Territory::Instance::GetBoundaries() const {
    return m_Boundaries;
}
}
namespace GameCore::Map {
inline const Localization::String & Territory::Instance::GetName() const {
    return m_szName;
}
}
