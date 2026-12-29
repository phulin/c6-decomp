#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Rules_Buildings.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
inline void GameCore::Rules::Buildings::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Buildings {
inline uint Instance::GetID() const { return 0x216c57b7; }
}
inline void GameCore::Rules::Buildings::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Buildings {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
