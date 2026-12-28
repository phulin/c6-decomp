#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "GameCore/City/CInstance.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "au/GameCore/City/CInstance.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x286d0b0
CInstance::CInstance()
    : IInstance(), m_bDelayedDeath(AutoVariableString("m_bDelayedDeath"), m_syncArchive, false, false) {}




} // namespace GameCore::City

#include "AutoVariableBodies.hpp"

namespace GameCore::City {
CInstance::~CInstance() = default;
}
