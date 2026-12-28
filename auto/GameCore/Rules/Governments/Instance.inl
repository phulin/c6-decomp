#pragma once
#include "GameCore/Rules/Governments/Instance.hpp"
#include "Serialization/OStream.hpp"
inline void GameCore::Rules::Governments::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Governments {
inline uint Instance::GetID() const { return 0xbf8f7586; }
}
inline void GameCore::Rules::Governments::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Governments {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
