#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::CityPower::Reflection {

struct FreePowerSource1 {
    GameCore::FixedPoint m_xAmount;
    GameCore::FreePowerSourceTypes m_eSource;
    int m_iNumUniqueSources;
    GameCore::PlotCoord m_kLocation;
};

} // namespace GameCore::CityPower::Reflection

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::CityPower::Reflection {

struct TemporaryPowerSource1 {
    GameCore::FixedPoint m_xAmount;
    GameCore::ResourceTypes m_eSource;
    GameCore::Player::CityID m_kFromCity;
};

} // namespace GameCore::CityPower::Reflection

namespace GameCore::CityPower::Reflection {

struct RequiredPowerSource1 {
    GameCore::FixedPoint m_xAmount;
    GameCore::BuildingTypes m_eBuildingSource;
    GameCore::ProjectTypes m_eProjectSource;
};

} // namespace GameCore::CityPower::Reflection

namespace GameCore::CityPower::Reflection {

struct GeneratedPowerSource1 {
    GameCore::FixedPoint m_xAmount;
    GameCore::ResourceTypes m_eSource;
    GameCore::FixedPoint m_xSourceConsumed;
    GameCore::Player::CityID m_kToCity;
    GameCore::PlotCoord m_kLocation;
};

} // namespace GameCore::CityPower::Reflection

namespace GameCore::CityPower::Reflection {

struct Variants1 {
    GameCore::FixedPoint m_xFreePower;
    GameCore::FixedPoint m_xTemporaryPower;
    GameCore::FixedPoint m_xRequiredPower;
    bool m_bFullyPowered;
    bool m_bFullyPoweredByActiveProject;
};

} // namespace GameCore::CityPower::Reflection
