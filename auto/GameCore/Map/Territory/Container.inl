#pragma once
#include "GameCore/Map/Territory/Container.hpp"
namespace GameCore::Map {
inline int Territory::Container::GetCount() const {
    return m_kTerritories.Size();
}
}
