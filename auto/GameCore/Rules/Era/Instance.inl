#pragma once
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "Serialization/OStream.hpp"
inline void GameCore::Rules::Era::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Era {
inline uint Instance::GetID() const { return 0xffb92716; }
}
inline void GameCore::Rules::Era::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Era {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
