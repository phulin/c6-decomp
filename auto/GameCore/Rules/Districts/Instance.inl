#pragma once
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "Serialization/OStream.hpp"
inline void GameCore::Rules::Districts::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Districts {
inline uint Instance::GetID() const { return 0xd3def9cc; }
}
namespace GameCore::Rules::Districts {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
inline void GameCore::Rules::Districts::Instance::Write(::Serialization::OStream &) {}
