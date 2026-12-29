#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Player/WMDs.cpp.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "au/GameCore/Player/WMDs.cpp.h"
#include "au/GameCore/Player/WMDCounts.cpp.h"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2bc5fb0
OStream& operator<<(OStream& stream, const GameCore::Player::WMDs& value) {
    stream << CurrentVersion;
    WriteIndexHashArray(stream, &value.m_aiWMDs.get().front(),
                        GameCore::Definitions::GetWMDDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bc6000
IStream& operator>>(IStream& stream, GameCore::Player::WMDs& value) {
    int version;
    stream >> version;
    ReadIndexHashArray(stream, &value.m_aiWMDs.edit().front(),
                       GameCore::Definitions::GetWMDDefinitions());
    return stream;
}

} // namespace Serialization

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

// Linux XP2 RVA 0x2bc63c0
int WMDs::GetAllWMDCounts() const {
    unsigned int total = 0;
    for (const auto& row : Definitions::GetWMDDefinitions())
        total += GetWeaponCount(static_cast<WMDTypes>(row->GetCollectionIndex()));
    return static_cast<int>(total);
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

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {
WMDs::~WMDs() = default;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2bc6420
void WMDs::GetWMDCounts(int* paiCounts, uint uiCount) const {
    int* paiEntry = paiCounts;
    if (paiCounts)
        for (uint i = 0; i < uiCount && i < m_aiWMDs.get().size(); ++i, ++paiEntry)
            *paiEntry = GetWeaponCount(static_cast<WMDTypes>(i));
}

} // namespace GameCore::Player
