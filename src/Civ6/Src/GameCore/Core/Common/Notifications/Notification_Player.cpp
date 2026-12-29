#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2d305c0
OStream& operator<<(OStream& saveTo,
                    const GameCore::Reporting::Notification::PlayerNotifications& readFrom) {
    saveTo << CurrentVersion;
    saveTo << readFrom.m_ePlayer;
    saveTo << readFrom.m_uiNextID;
    saveTo << static_cast<int>(readFrom.m_lstNotifications.size());
    for (auto itr = readFrom.m_lstNotifications.begin(); itr != readFrom.m_lstNotifications.end(); ++itr) {
        saveTo << static_cast<uint>((*itr)->GetType());
        (*itr)->Write(saveTo);
    }
    return saveTo;
}

// Linux XP2 RVA 0x2d306c0
IStream& operator>>(IStream& loadFrom,
                    GameCore::Reporting::Notification::PlayerNotifications& writeTo) {
    writeTo.Uninitialize();
    int iVersion;
    loadFrom >> iVersion;
    loadFrom >> writeTo.m_ePlayer;
    loadFrom >> writeTo.m_uiNextID;
    uint32 uiCount;
    loadFrom >> uiCount;
    while (uiCount--) {
        uint32 uiType;
        loadFrom >> uiType;
        GameCore::Reporting::Notification::Instance* pkInstance =
            GameCore::Reporting::Notification::Manager::Edit().Create(
                static_cast<GameCore::Notifications::Types>(uiType), GameCore::PlayerTypes::NO_PLAYER,
                false, nullptr);
        pkInstance->Read(loadFrom);
        writeTo.m_lstNotifications.push_back(pkInstance);
    }
    return loadFrom;
}

} // namespace Serialization

#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.auto.inl"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d30940
Instance* PlayerNotifications::Find(uint uiID) {
    for (auto* entry : m_lstNotifications)
        if (entry->GetID().GetID() == uiID) return entry;
    return nullptr;
}

// Linux XP2 RVA 0x2d30d80
Instance* PlayerNotifications::FindEndTurnBlocking(EndTurnBlockingTypes eBlockingType) {
    for (auto* entry : m_lstNotifications)
        if (entry->GetEndTurnBlocking() == eBlockingType) return entry;
    return nullptr;
}

// Linux XP2 RVA 0x2d30e20
bool PlayerNotifications::HasEndTurnBlocking(EndTurnBlockingTypes eBlockingType) const {
    for (auto* entry : m_lstNotifications)
        if (entry->GetEndTurnBlocking() == eBlockingType) return entry != nullptr;
    return false;
}

// Linux XP2 RVA 0x2d30ec0
Instance* PlayerNotifications::FindAutoActivate(Notifications::Severity::Types eAtOrAbove) {
    Instance* first = nullptr;
    for (auto* entry : m_lstNotifications) {
        if (!entry || !entry->IsAutoActivate()) continue;
        const bool force = Utilities::FindVariant(entry->GetParameters(), 0xc362976f) && bool(*Utilities::FindVariant(entry->GetParameters(), 0xc362976f));
        if (int(entry->GetSeverity()) < int(eAtOrAbove) && !force) continue;
        if (entry->IsLocked()) return entry;
        if (!first && !entry->HasBeenActivated()) first = entry;
    }
    return first;
}

// Linux XP2 RVA 0x2d30fd0
Instance* PlayerNotifications::FindType(Notifications::Types eType) {
    for (auto* entry : m_lstNotifications)
        if (entry->GetType() == eType) return entry;
    return nullptr;
}

// Linux XP2 RVA 0x2d31060
EndTurnBlockingTypes PlayerNotifications::GetEndTurnBlocking() const {
    Instance* best = nullptr;
    for (auto* entry : m_lstNotifications) {
        if (!entry->IsValidForPhase() ||
            entry->GetEndTurnBlocking() == EndTurnBlockingTypes::NO_ENDTURN_BLOCKING) continue;
        if (!best || entry->GetSeverity() > best->GetSeverity()) best = entry;
    }
    return best ? best->GetEndTurnBlocking() : EndTurnBlockingTypes::NO_ENDTURN_BLOCKING;
}

// Linux XP2 RVA 0x2d30840
void PlayerNotifications::Initialize(PlayerTypes ePlayer) {
    m_ePlayer = ePlayer;
    m_uiNextID = 0;
}

// Linux XP2 RVA 0x2d307a0
void PlayerNotifications::Uninitialize() {
    for (auto it = m_lstNotifications.begin(); it != m_lstNotifications.end(); ++it)
        (*it)->Release();
    m_lstNotifications.clear();
}

// Linux XP2 RVA 0x2d30850
bool PlayerNotifications::Dismiss(uint uiID) {
    for (auto it = m_lstNotifications.begin(); it != m_lstNotifications.end(); ++it) {
        if ((*it)->GetID().GetID() != uiID) continue;
        if (!(*it)->IsDismissed()) (*it)->Dismiss();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d309f0
bool PlayerNotifications::Activate(uint uiID, bool bByUser) {
    for (auto it = m_lstNotifications.begin(); it != m_lstNotifications.end(); ++it) {
        if ((*it)->GetID().GetID() != uiID) continue;
        if (!(*it)->IsDismissed()) (*it)->Activate(bByUser);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d30ad0
bool PlayerNotifications::IsRedundant(const Instance& kEntry) const {
    if (kEntry.IsNeeded()) {
        for (auto* entry : m_lstNotifications)
            if (!entry->IsDismissed() && kEntry.IsDuplicate(*entry)) return true;
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d30b90
Player::ComponentID PlayerNotifications::Add(Instance* pkEntry) {
    if (pkEntry->GetAddedTurn() == -1) pkEntry->SetAddedTurn();
    pkEntry->SetID(m_ePlayer, m_uiNextID++);
    m_lstNotifications.push_back(pkEntry);
    pkEntry->OnAdd();
    const auto id = pkEntry->GetID();
    Event::Send(0xf26f3acf, id);
    ExpireAllSupersededBy(*pkEntry);
    return id;
}

// Linux XP2 RVA 0x2d31130
void PlayerNotifications::DismissExpired() {
    for (auto* entry : m_lstNotifications)
        if (!entry->IsDismissed() && entry->IsExpired()) entry->Dismiss();
}

// Linux XP2 RVA 0x2d311e0
void PlayerNotifications::Cleanup() {
    for (auto it = m_lstNotifications.begin(); it != m_lstNotifications.end();) {
        if ((*it)->IsDismissed()) {
            (*it)->Release();
            it = m_lstNotifications.erase(it);
        } else {
            ++it;
        }
    }
}

// Linux XP2 RVA 0x2d312b0
void PlayerNotifications::RestoreVisualState() {
    Reporting::Event::Send(0xb93df1b5u);
    for (auto it = m_lstNotifications.begin(); it != m_lstNotifications.end(); ++it)
        if (!(*it)->IsDismissed()) Reporting::Event::Send(0xf26f3acfu, (*it)->GetID());
}

// Linux XP2 RVA 0x2d30920
bool PlayerNotifications::CanUserDismiss(uint uiID) {
    auto* entry = Find(uiID);
    return entry && entry->CanUserDismiss();
}

// Linux XP2 RVA 0x2d30c40
void PlayerNotifications::ExpireAllSupersededBy(const Instance& kAddedEntry) {
    for (auto* entry : m_lstNotifications)
        if (entry != &kAddedEntry) entry->ExpireIfSupersededBy(kAddedEntry);
}

} // namespace GameCore::Reporting::Notification
