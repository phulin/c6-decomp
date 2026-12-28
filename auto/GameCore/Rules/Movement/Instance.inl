#pragma once
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Portal/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/OStream.hpp"
inline void GameCore::Rules::Movement::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Movement {
inline uint Instance::GetID() const { return 0xcd11f644; }
}
namespace GameCore::Rules::Movement {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
inline void GameCore::Rules::Movement::Instance::Write(::Serialization::OStream &) {}
