#pragma once
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Map/Component/IInstance.hpp"
namespace GameCore::Map {
inline GameCore::MapSizeTypes IInstance::GetMapSize() const {
    return m_kConstants.m_eMapSizeType;
}
}
namespace GameCore::Map {
inline FGXInt2 IInstance::GetGridDimensions() const {
    return FGXInt2{GetGridWidth(), GetGridHeight()};
}
}
