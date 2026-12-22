#include "FAutoVariableAccess.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/Memory.hpp"
#include "Platform/Functions.hpp"

namespace GameCore::ObjectPairing {

uint Manager::ms_uiComponentIndex;
uint Manager::ms_uiComponentID;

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
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.cpp",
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

// Linux XP2 RVA 0x26966e0
// Linux XP2 RVA 0x2696720
Manager::~Manager() = default;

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

// Linux XP2 RVA 0x2696790
void Manager::DoTurn() {
}

// Linux XP2 RVA 0x26967b0
bool Manager::AddChild(const GameCore::Player::ComponentID& kParent,
                       const GameCore::Player::ComponentID& kChild) {
    bool added = false;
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
            added = true;
        }
    }
    return added;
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
        const auto& parents = m_Parents.get();
        auto parent = parents.find(kChild);
        if (parent != parents.end()) return parent->second;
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
        const auto& childLists = m_ChildLists.get();
        auto childList = childLists.find(kParent);
        if (childList != childLists.end()) return childList->second.size();
    }
    return 0;
}

// Linux XP2 RVA 0x26967a0
Manager& Manager::GetInstance() {
    return Edit();
}

} // namespace GameCore::ObjectPairing
