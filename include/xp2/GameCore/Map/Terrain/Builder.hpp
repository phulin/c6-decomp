#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Terrain {

class Builder {
public:
    class FeatureCheckOptions;
    class FeatureParam;
};

class Builder::FeatureCheckOptions {
public:
    class CheckMultiTiled;
    class IgnoreExistingFeature;
private:
    xp2::Type<"GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled"> eCheckMultiTiled;  // 0x0
    xp2::Type<"GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature"> eIgnoreExistingFeature;  // 0x1
};

class Builder::FeatureParam {
public:
    // XP2 declaration 0x2d45630
    FeatureParam();
private:
    GameCore::FeatureTypes eFeature;  // 0x0
    GameCore::DirectionTypes eDirection;  // 0x4
};

class Builder::FeatureCheckOptions::CheckMultiTiled {
public:
    // XP2 declaration 0x2cce670
    Builder::FeatureCheckOptions::CheckMultiTiled & operator=(bool bState);
    // XP2 declaration 0x2cce6d0
    // DWARF: CheckMultiTiled(GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::Value eValue);
    CheckMultiTiled(xp2::Type<"GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::Value"> eValue);
    // XP2 declaration 0x2d19c90
    operator bool() const;
private:
    xp2::Type<"GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::Value"> bValue;  // 0x0
};

class Builder::FeatureCheckOptions::IgnoreExistingFeature {
public:
    // XP2 declaration 0x2cce660
    Builder::FeatureCheckOptions::IgnoreExistingFeature & operator=(bool bState);
    // XP2 declaration 0x2cce6e0
    // DWARF: IgnoreExistingFeature(GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::Value eValue);
    IgnoreExistingFeature(xp2::Type<"GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::Value"> eValue);
    // XP2 declaration 0x2d19bb0
    operator bool() const;
private:
    xp2::Type<"GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::Value"> bValue;  // 0x0
};

} // namespace xp2::GameCore::Map::Terrain
