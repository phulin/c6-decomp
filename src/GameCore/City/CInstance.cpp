#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "GameCore/City/CInstance.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x286d0b0
CInstance::CInstance()
    : IInstance(), m_bDelayedDeath(AutoVariableString("m_bDelayedDeath"), m_syncArchive, false, false) {}

// Linux XP2 RVA 0x20bd090
bool CInstance::IsDelayedDeath() const {
    return m_bDelayedDeath.get();
}

// Linux XP2 RVA 0x286d140
// Linux XP2 RVA 0x286d170
CInstance::~CInstance() = default;

} // namespace GameCore::City
