#pragma once
#include "GameCore/Rules/Religions/Instance.hpp"
#include "Serialization/OStream.hpp"
inline void GameCore::Rules::Religions::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Religions {
inline uint Instance::GetID() const { return 0x64423157; }
}
inline void GameCore::Rules::Religions::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Religions {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
