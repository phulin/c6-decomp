#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_ObjectPairingManager_EventStream.h"
#include "EASTL/map.h"
#include "EASTL/vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::Cache::ObjectPairing {

static Manager* ms_pkInstance;

// Linux XP2 RVA 0x27c4600
Manager::Manager() { ms_pkInstance = this; }

// Linux XP2 RVA 0x27c4680
Manager::~Manager() { ms_pkInstance = nullptr; }

// Linux XP2 RVA 0x27c46b0
void Manager::Initialize(const GameCore::ObjectPairing::Manager* pkPairingManager, bool) {
    Update(pkPairingManager, false, false);
}

// Linux XP2 RVA 0x27c4bb0
const Manager& Manager::GetInstance() { return *ms_pkInstance; }

// Linux XP2 RVA 0x27c4ac0
const IDArray& Manager::GetChildren(const GameCore::Player::ComponentID& kParent) const {
    if (kParent != nullptr) {
        const auto found = m_ChildLists.find(kParent);
        if (found != m_ChildLists.end()) return found->second;
    }
    static const IDArray kEmpty;
    return kEmpty;
}

// Linux XP2 RVA 0x27c4710
void Manager::Update(const GameCore::Cache::ObjectPairing::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    if (kEventData.eType != 0x67872549) {
        if (kEventData.eType == 0x9442ce92) {
            auto& parent = GetParent(kEventData.m_kChild);
            if (parent != GameCore::Player::ComponentID(nullptr)) RemoveChild(parent, kEventData.m_kChild);
            if (kEventData.m_kParent.IsValid()) {
                AddChild(kEventData.m_kParent, kEventData.m_kChild);
                return;
            }
            return;
        }
        return;
    }
    if (kEventData.m_kParent.IsValid()) RemoveChild(kEventData.m_kParent, kEventData.m_kChild);
}

// Linux XP2 RVA 0x27c46c0
void Manager::Update(const GameCore::ObjectPairing::Manager * pkPairingManager, bool bUpdateChildObjects, bool bSyncCheck) {
    m_ChildLists = pkPairingManager->m_ChildLists.get();
    m_Parents = pkPairingManager->m_Parents.get();
}

} // namespace GameCore::Cache::ObjectPairing

#ifdef _MSC_VER

namespace GameCore::Cache::ObjectPairing {

bool Manager::AddChild(const GameCore::Player::ComponentID& parent,
                       const GameCore::Player::ComponentID& child) {
    if (!(parent != nullptr) || !(child != nullptr)) return false;
    m_ChildLists[parent].push_back(child);
    m_Parents[child] = parent;
    return true;
}

bool Manager::RemoveChild(const GameCore::Player::ComponentID& parent,
                          const GameCore::Player::ComponentID& child) {
    if (!(parent != nullptr) || !(child != nullptr)) return false;
    auto found = m_ChildLists.find(parent);
    if (found == m_ChildLists.end()) return false;
    auto& children = found->second;
    for (auto it = children.begin(); it != children.end(); ++it) {
        if (*it == child) {
            children.erase(it);
            m_Parents.erase(child);
            return true;
        }
    }
    return false;
}

const GameCore::Player::ComponentID& Manager::GetParent(const GameCore::Player::ComponentID& child) const {
    if (child != nullptr) {
        auto found = m_Parents.find(child);
        if (found != m_Parents.end()) return found->second;
    }
    static const GameCore::Player::ComponentID empty;
    return empty;
}

} // namespace GameCore::Cache::ObjectPairing
#endif

namespace GameCore::Cache::ObjectPairing {

// Linux XP2 RVA 0x27c4700
void Manager::Uninitialize() {}

} // namespace GameCore::Cache::ObjectPairing
