#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "Types/Vector.inl"
#include "GameCore/Reporting/Event/Type.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "au/GameCore/Player/WMDs.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2bc6050
WMDs::WMDs(GameCore::Player::Instance * pkParent)
    : m_syncArchive(*this, "WMDs", AutoVariable::GetSyncManager()),
      m_pkParent(pkParent),
      m_aiWMDs("m_aiWMDs", m_syncArchive),
      m_uiWMDArraySize("m_uiWMDArraySize", m_syncArchive) {}

// Linux XP2 RVA 0x2bc61e0
void WMDs::Reset() {
    m_aiWMDs.edit().clear();
    m_aiWMDs.edit().resize(Definitions::GetWMDDefinitions().GetCount(), 0);
    m_uiWMDArraySize = m_aiWMDs.get().size();
}

// Linux XP2 RVA 0x2bc6300
int WMDs::GetWeaponCount(GameCore::WMDTypes eWMD) const {
    const int index = int(Types::GetIndex(eWMD));
    if (index != -1) return m_aiWMDs.get()[index];
    return -1;
}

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


} // namespace GameCore::Player

namespace GameCore::Player {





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
    Reporting::Event::Send(0x23f12549u,
        int(m_pkParent->GetID()), index);
}

// Linux XP2 RVA 0x2bc6330
void WMDs::SetWeaponCount(GameCore::WMDTypes eWMD, int iValue) {
    const int index = int(eWMD);
    if (index == -1) return;
    m_aiWMDs.edit()[index] = iValue;
    Reporting::Event::Send(0x23f12549u,
        int(m_pkParent->GetID()), index);
}

// Linux XP2 RVA 0x2bc6390
bool WMDs::CanDeployWMD(GameCore::WMDTypes eWMD) const {
    const GameCore::WMDTypes index = Types::GetIndex(eWMD);
    if (index != GameCore::WMDTypes(-1) && GetWeaponCount(index) > 0) return true;
    return false;
}

} // namespace GameCore::Player

#include "AutoVariableBodies.hpp"

namespace GameCore::Player {
WMDs::~WMDs() = default;
}
