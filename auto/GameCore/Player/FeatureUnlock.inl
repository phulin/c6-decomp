#pragma once
#include "GameCore/Player/FeatureUnlock.hpp"
namespace GameCore::Player {
inline FeatureUnlock::FeatureUnlock()
    : m_eFeature(FeatureTypes(-1)), m_eCivic(CivicTypes(-1)) {}
}
