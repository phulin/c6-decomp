#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "au/GameCore/Player/DiplomacyBlackboard.cpp.h"

namespace GameCore::Player {

























// Linux XP2 RVA 0x2adb730
void DiplomacyBlackboard::Uninitialize() {
    m_diplomaticModifiers.clear();
}



// Linux XP2 RVA 0x2adcf60
int64 DiplomacyBlackboard::GetId(uint32 id, uint32 tag) const {
    return static_cast<int64>((static_cast<uint64>(id) << 32) | tag);
}















} // namespace GameCore::Player
