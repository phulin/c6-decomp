#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Rules_Governments.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
inline void GameCore::Rules::Governments::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Governments {
inline uint Instance::GetID() const { return 0xbf8f7586; }
}
inline void GameCore::Rules::Governments::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Governments {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
