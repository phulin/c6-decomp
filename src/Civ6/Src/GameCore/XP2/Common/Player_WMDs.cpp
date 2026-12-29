#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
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
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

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
