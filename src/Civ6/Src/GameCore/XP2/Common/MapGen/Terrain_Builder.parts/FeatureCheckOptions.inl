#pragma once

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d19c90
inline Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::operator bool() const {
    return static_cast<bool>(bValue);
}

// Linux XP2 RVA 0x2d19bb0
inline Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::operator bool() const {
    return static_cast<bool>(bValue);
}

} // namespace GameCore::Map
