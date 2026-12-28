#pragma once
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/River/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "Serialization/OStream.hpp"
inline void GameCore::Rules::Yields::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Yields {
inline uint Instance::GetID() const { return 0x83626bbf; }
}
namespace GameCore::Rules::Yields {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
inline void GameCore::Rules::Yields::Instance::Write(::Serialization::OStream &) {}
