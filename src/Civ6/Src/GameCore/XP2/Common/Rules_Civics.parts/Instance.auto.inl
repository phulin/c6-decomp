#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Rules_Civics.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
inline void GameCore::Rules::Civics::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Civics {
inline uint Instance::GetID() const { return 0x2a09e61f; }
}
inline void GameCore::Rules::Civics::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Civics {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
