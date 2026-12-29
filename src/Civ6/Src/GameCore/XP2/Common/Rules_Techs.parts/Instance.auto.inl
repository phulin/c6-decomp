#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Rules_Techs.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
inline void GameCore::Rules::Techs::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Techs {
inline uint Instance::GetID() const { return 0xe09a3f3c; }
}
inline void GameCore::Rules::Techs::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Techs {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
