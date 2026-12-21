#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "Types/Vector.inl"
#include "GameCore/Reporting/Event/Type.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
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

// Linux XP2 RVA 0x2bc6170
void WMDs::Initialize(GameCore::Player::Instance * pkPlayer) {
    m_pkParent = pkPlayer;
    m_syncArchive.SetID(pkPlayer->IsParticipant() ?
        ComponentID(pkPlayer->GetID(), 0, ComponentID::PLAYER_WMDS).GetBits() : UINT32_MAX);
    Reset();
}

// Linux XP2 RVA 0x2bc6270
void WMDs::ChangeWeaponCount(GameCore::WMDTypes eWMD, int iDelta) {
    const int index = int(Types::GetIndex(eWMD));
    if (index == -1) return;
    auto& count = m_aiWMDs.edit()[index];
    count = int(unsigned(count) + unsigned(iDelta));
    Context::Globals::GetGame()->GetSignals().OnWMDCountChanged.Dispatch(m_pkParent, index, iDelta);
    const Reporting::Event::Type event(0x23f12549u);
    Reporting::Event::Send(event, int(m_pkParent->GetID()), index);
}

// Linux XP2 RVA 0x2bc6330
void WMDs::SetWeaponCount(GameCore::WMDTypes eWMD, int iValue) {
    const int index = int(eWMD);
    if (index == -1) return;
    m_aiWMDs.edit()[index] = iValue;
    const Reporting::Event::Type event(0x23f12549u);
    Reporting::Event::Send(event, int(m_pkParent->GetID()), index);
}

} // namespace GameCore::Player
