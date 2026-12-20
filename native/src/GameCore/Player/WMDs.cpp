#include "FAutoVariableAccess.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2bc6260
void WMDs::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2bc63c0
int WMDs::GetAllWMDCounts() const {
    unsigned int total = 0;
    for (const auto& row : Definitions::GetWMDDefinitions())
        total += GetWeaponCount(static_cast<WMDTypes>(row->GetCollectionIndex()));
    return static_cast<int>(total);
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2bc6140
WMDs::~WMDs() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x27f6370
int WMDs::GetWMDListSize() const {
    return m_aiWMDs.get().size();
}

// Linux XP2 RVA 0x242b860
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > WMDs::GetWMDs() const {
    return m_aiWMDs.get();
}

} // namespace GameCore::Player
