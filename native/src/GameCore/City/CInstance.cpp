#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/City/CInstance.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x20bd090
bool CInstance::IsDelayedDeath() const {
    return m_bDelayedDeath.get();
}

// Linux XP2 RVA 0x286d140
// Linux XP2 RVA 0x286d170
CInstance::~CInstance() = default;

} // namespace GameCore::City
