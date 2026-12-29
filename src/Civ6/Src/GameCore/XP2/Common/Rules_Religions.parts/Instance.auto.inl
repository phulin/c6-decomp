#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Rules_Religions.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
inline void GameCore::Rules::Religions::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Religions {
inline uint Instance::GetID() const { return 0x64423157; }
}
inline void GameCore::Rules::Religions::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Religions {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
