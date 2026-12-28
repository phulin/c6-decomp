#pragma once
#include "GameCore/Rules/Diplomacy/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/OStream.hpp"
inline void GameCore::Rules::Diplomacy::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Diplomacy {
inline uint Instance::GetID() const { return 0xfc731e25; }
}
inline void GameCore::Rules::Diplomacy::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Diplomacy {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
