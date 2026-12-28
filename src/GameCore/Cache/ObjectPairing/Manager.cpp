#include "GameCore/Functions.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/ComponentIDNotEqual.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Cache/ObjectPairing/EventStream/Entry.hpp"
#include "EASTL/map.h"
#include "EASTL/vector.h"
#include "FAutoVariableAccess.inl"
#include "GameCore/Cache/ObjectPairing/Manager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "au/GameCore/Cache/ObjectPairing/Manager.cpp.h"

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

} // namespace GameCore::Cache::ObjectPairing

namespace GameCore::Cache::ObjectPairing {

} // namespace GameCore::Cache::ObjectPairing

namespace GameCore::Cache::ObjectPairing {

} // namespace GameCore::Cache::ObjectPairing

namespace GameCore::Cache::ObjectPairing {

} // namespace GameCore::Cache::ObjectPairing

namespace GameCore::Cache::ObjectPairing {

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

} // namespace GameCore::Cache::ObjectPairing

namespace GameCore::Cache::ObjectPairing {

// Linux XP2 RVA 0x27c46c0
void Manager::Update(const GameCore::ObjectPairing::Manager * pkPairingManager, bool bUpdateChildObjects, bool bSyncCheck) {
    m_ChildLists = pkPairingManager->m_ChildLists.get();
    m_Parents = pkPairingManager->m_Parents.get();
}

} // namespace GameCore::Cache::ObjectPairing
