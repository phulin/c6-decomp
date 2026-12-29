#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
inline void GameCore::Rules::Era::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Era {
inline uint Instance::GetID() const { return 0xffb92716; }
}
inline void GameCore::Rules::Era::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Era {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
