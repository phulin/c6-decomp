#pragma once
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
namespace GameCore::Rules::Placement {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
namespace GameCore::Rules::Placement {
inline uint Instance::GetID() const { return 0xf3e6941e; }
}
