#pragma once
#include "GameCore/FreeCities/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
inline int GameCore::FreeCities::Instance::GetIndex() const {
    return m_cityIndex;
}
inline const GameCore::PlotCoord & GameCore::FreeCities::Instance::GetLocation() const { return m_cityLocation; }
namespace GameCore::FreeCities {
inline int Instance::GetX() const {
    return m_cityLocation.x;
}
}
namespace GameCore::FreeCities {
inline int Instance::GetY() const {
    return m_cityLocation.y;
}
}
