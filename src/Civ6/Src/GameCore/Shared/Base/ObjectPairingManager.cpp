#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace GameCore::ObjectPairing {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID;

} // namespace GameCore::ObjectPairing

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x26961a0
OStream& operator<<(OStream& saveTo, const GameCore::ObjectPairing::Manager& readFrom) {
    saveTo << CurrentVersion;

    const auto& childLists = readFrom.m_ChildLists.get();
    saveTo << static_cast<unsigned int>(childLists.size());
    for (const auto& it : childLists) {
        saveTo << it.first;
        saveTo << it.second;
    }

    const auto& parents = readFrom.m_Parents.get();
    saveTo << static_cast<unsigned int>(parents.size());
    for (const auto& it : parents) {
        saveTo << it.first;
        saveTo << it.second;
    }
    return saveTo;
}

// Linux XP2 RVA 0x26962f0
IStream& operator>>(IStream& loadFrom, GameCore::ObjectPairing::Manager& writeTo) {
    int iVersion;
    loadFrom >> iVersion;

    int iChildListSize;
    loadFrom >> iChildListSize;
    if (iChildListSize > 0) {
        for (int i = 0; i < iChildListSize; ++i) {
            GameCore::Player::ComponentID parentID;
            GameCore::ObjectPairing::IDArray childArray;
            loadFrom >> parentID;
            loadFrom >> childArray;
            writeTo.m_ChildLists.edit()[parentID] = childArray;
        }
    }

    int iParentListSize;
    loadFrom >> iParentListSize;
    if (iParentListSize > 0) {
        for (int i = 0; i < iParentListSize; ++i) {
            GameCore::Player::ComponentID childID;
            GameCore::Player::ComponentID parentID;
            loadFrom >> childID;
            loadFrom >> parentID;
            writeTo.m_Parents.edit()[childID] = parentID;
        }
    }
    return loadFrom;
}

} // namespace Serialization

namespace GameCore::ObjectPairing {

// Linux XP2 RVA 0x2696440
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2696460
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2696480
void Manager::RegisterComponent(const char* pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2696500
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("ObjectPairingManager.cpp"),
        80, 51, 0) Manager();
}

// Linux XP2 RVA 0x2696570
Manager::Manager()
    : m_syncArchive(*this, "ObjectPairing_Manager", AutoVariable::GetSyncManager()),
      m_ChildLists("m_ChildLists", m_syncArchive),
      m_Parents("m_Parents", m_syncArchive) {
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GameCore::PlayerTypes(-1), 0,
        GameCore::Player::ComponentID::OBJECTPAIRING_MANAGER).GetBits());
}

// Linux XP2 RVA 0x2696740
void Manager::Initialize(Game::IInstance* pkParent) {
    m_pkParent = pkParent;
}

// Linux XP2 RVA 0x2696760
void Manager::Reset() {
    m_ChildLists.edit().clear();
    m_Parents.edit().clear();
}

// Linux XP2 RVA 0x2696750
void Manager::Uninitialize() {
    Reset();
}

// Linux XP2 RVA 0x26967b0
bool Manager::AddChild(const GameCore::Player::ComponentID& kParent,
                       const GameCore::Player::ComponentID& kChild) {
    if (kParent != GameCore::Player::ComponentID(nullptr) &&
        kChild != GameCore::Player::ComponentID(nullptr)) {
        auto childList = m_ChildLists.edit().find(kParent);
        if (childList == m_ChildLists.edit().end()) {
            m_ChildLists.edit()[kParent] = IDArray();
            childList = m_ChildLists.edit().find(kParent);
        }
        bool alreadyChild = false;
        if (childList != m_ChildLists.get().end()) {
            for (uint i = 0; i < childList->second.size(); ++i) {
                if (childList->second[i] == kChild) {
                    alreadyChild = true;
                    break;
                }
            }
        }
        if (!alreadyChild) {
            childList->second.push_back(kChild);
            m_Parents.edit()[kChild] = kParent;
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x65f98bc8, 0x9442ce92),
                kParent, kChild, kParent.GetType(), kChild.GetType());
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x26969d0
bool Manager::RemoveChild(const GameCore::Player::ComponentID& kParent,
                          const GameCore::Player::ComponentID& kChild) {
    GameCore::Player::ComponentID parent(kParent);
    bool removed = false;
    if (kParent != GameCore::Player::ComponentID(nullptr) &&
        kChild != GameCore::Player::ComponentID(nullptr)) {
        auto childList = m_ChildLists.edit().find(kParent);
        if (childList == m_ChildLists.get().end()) return false;
        {
            auto& children = childList->second;
            for (auto child = children.begin(); child != children.end(); ++child) {
                if (*child == kChild) {
                    children.erase(child);
                    m_Parents.edit().erase(kChild);
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0x65f98bc8, 0x67872549),
                        parent, kChild, parent.GetType(), kChild.GetType());
                    removed = true;
                    break;
                }
            }
        }
    }
    return removed;
}

// Linux XP2 RVA 0x2696b40
bool Manager::MoveChild(const GameCore::Player::ComponentID& kNewParent,
                        const GameCore::Player::ComponentID& kChild) {
    GameCore::Player::ComponentID parent(GetParent(kChild));
    if (kNewParent != parent) {
        RemoveChild(parent, kChild);
        return AddChild(kNewParent, kChild);
    }
    return false;
}

// Linux XP2 RVA 0x2696bb0
const GameCore::Player::ComponentID& Manager::GetParent(
    const GameCore::Player::ComponentID& kChild) const {
    if (kChild != GameCore::Player::ComponentID(nullptr)) {
        auto parent = m_Parents.get().find(kChild);
        if (parent != m_Parents.get().end()) return parent->second;
    }
    static const GameCore::Player::ComponentID kEmpty;
    return kEmpty;
}

// Linux XP2 RVA 0x2696c70
const IDArray& Manager::GetChildren(const GameCore::Player::ComponentID& kParent) const {
    if (kParent != GameCore::Player::ComponentID(nullptr)) {
        const auto& childLists = m_ChildLists.get();
        auto childList = childLists.find(kParent);
        if (childList != childLists.end()) return childList->second;
    }
    static const IDArray kEmpty;
    return kEmpty;
}

// Linux XP2 RVA 0x2696d60
int Manager::GetNumChildren(const GameCore::Player::ComponentID& kParent) const {
    if (kParent != GameCore::Player::ComponentID(nullptr)) {
        auto childList = m_ChildLists.get().find(kParent);
        if (childList != m_ChildLists.get().end()) return childList->second.size();
    }
    return 0;
}

// Linux XP2 RVA 0x26967a0
Manager& Manager::GetInstance() {
    return Edit();
}

} // namespace GameCore::ObjectPairing

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::ObjectPairing {
Manager::~Manager() = default;
}

namespace GameCore::ObjectPairing {

// Linux XP2 RVA 0x2696790
void Manager::DoTurn() {
}

} // namespace GameCore::ObjectPairing
