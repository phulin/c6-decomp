#pragma once
#include "GameCore/Cache/City/Power.hpp"
#include "GameCore/City/Power.hpp"
namespace GameCore::Cache::City {
inline bool Power::IsFullyPowered() const {
    return m_kValues.m_kVariants.m_bFullyPowered;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint Power::GetFreePower() const {
    return m_kValues.m_kVariants.m_xFreePower;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint Power::GetTemporaryPower() const {
    return m_kValues.m_kVariants.m_xTemporaryPower;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint Power::GetRequiredPower() const {
    return m_kValues.m_kVariants.m_xRequiredPower;
}
}
namespace GameCore::Cache::City {
inline GameCore::FixedPoint Power::GetMissingPower() const {
    return GetRequiredPower() - GetFreePower() - GetTemporaryPower();
}
}
