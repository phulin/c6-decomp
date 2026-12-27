#pragma once
#include "GameCore/WorldBuilder/Mod/MetaData.hpp"
namespace GameCore::WorldBuilder::Mod {
inline MetaData::MetaData()
    : m_uiVersion(1) {
    Clear();
}
}
