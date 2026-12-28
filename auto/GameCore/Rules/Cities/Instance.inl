#pragma once
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/OStream.hpp"
inline void GameCore::Rules::Cities::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Cities {
inline uint Instance::GetID() const { return 0xd65a8912; }
}
inline void GameCore::Rules::Cities::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Cities {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
namespace GameCore::Rules::Cities {
inline void Instance::UnsubscribeFromSignals() {
    m_plotCityOwnershipChanged.Unsubscribe();
    m_plotSubmergedStateChanged.Unsubscribe();
}
}
