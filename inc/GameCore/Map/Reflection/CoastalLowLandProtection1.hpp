#pragma once

#include "Libraries.hpp"

#include "GameCore/DefinitionTypes/TypeHash.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Map::Reflection {

struct CoastalLowLandProtection1 {
    GameCore::Player::CityID m_kCity;
    GameCore::DefinitionTypes::TypeHash m_eObjectKind;
    GameCore::HashID m_eObjectType;
    int m_iPercentComplete;
    GameCore::PlotCoord m_kLocation;
};

} // namespace GameCore::Map::Reflection
