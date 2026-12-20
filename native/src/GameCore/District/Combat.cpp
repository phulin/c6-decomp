#include "GameCore/ParentPtr.inl"
#include "GameCore/District/Combat.hpp"

namespace GameCore::District {

// Linux XP2 RVA 0x291cb30
void Combat::Initialize(GameCore::District::Instance * pkDistrict) {
    m_pkDistrict = pkDistrict;
}

} // namespace GameCore::District
