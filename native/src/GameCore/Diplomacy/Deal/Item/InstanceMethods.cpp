#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c71d80
// Linux XP2 RVA 0x2c71da0
Instance::~Instance() = default;

// Linux XP2 RVA 0x2c6db30
uint Instance::GetSubType() const { return m_uiSubType; }

// Linux XP2 RVA 0x2c71db0
void Instance::SetSubType(uint uiSubType) { m_uiSubType = uiSubType; }

// Linux XP2 RVA 0x2c72520
const char* Instance::GetSubTypeID(char* pszBuffer, size_t uiBufferSize) const {
    if (pszBuffer) *pszBuffer = '\0';
    return pszBuffer;
}

// Linux XP2 RVA 0x2c72530
const char* Instance::GetSubTypeNameID(char* pszBuffer, size_t uiBufferSize) const {
    if (pszBuffer) *pszBuffer = '\0';
    return pszBuffer;
}

// Linux XP2 RVA 0x2c6a0d0
uint Instance::GetID() const { return m_id; }

// Linux XP2 RVA 0x2c6a130
void Instance::SetID(uint uiID) { m_id = uiID; }

// Linux XP2 RVA 0x2c6a220
uint Instance::GetParentID() const { return m_uiParentID; }

// Linux XP2 RVA 0x2c6fe60
void Instance::SetParentID(uint uiID) { m_uiParentID = uiID; }

// Linux XP2 RVA 0x2c73a00
const Deal::Instance* Instance::GetDeal() const { return m_pkParentDeal; }

// Linux XP2 RVA 0x2c6a110
void Instance::SetDeal(Deal::Instance* pkParentDeal) { m_pkParentDeal = pkParentDeal; }

// Linux XP2 RVA 0x206f240
PlayerTypes Instance::GetFromPlayer() const { return m_eFromPlayer; }

// Linux XP2 RVA 0x206f250
PlayerTypes Instance::GetToPlayer() const { return m_eToPlayer; }

// Linux XP2 RVA 0x2ca9910
void Instance::SetFromPlayer(PlayerTypes ePlayer) { m_eFromPlayer = ePlayer; }

// Linux XP2 RVA 0x2ca9920
void Instance::SetToPlayer(PlayerTypes ePlayer) { m_eToPlayer = ePlayer; }

// Linux XP2 RVA 0x2b9c950
int Instance::GetEnactedTurn() const { return m_iEnactTurn; }

// Linux XP2 RVA 0x206f330
int Instance::GetDuration() const { return m_iDuration; }

// Linux XP2 RVA 0x2c71ff0
void Instance::SetDuration(int iDuration) { m_iDuration = iDuration; }

// Linux XP2 RVA 0x2c71fc0
int Instance::GetAmount() const { return 0; }

// Linux XP2 RVA 0x2c72000
void Instance::SetAmount(int iAmount) {}

// Linux XP2 RVA 0x2c71fd0
int Instance::GetMaxAmount() const { return 0; }

// Linux XP2 RVA 0x2c71fe0
int Instance::GetMinAmount() const { return 0; }

// Linux XP2 RVA 0x2c72540
const char* Instance::GetValueTypeID(char* pszBuffer, size_t uiBufferSize) {
    if (pszBuffer) *pszBuffer = '\0';
    return pszBuffer;
}

// Linux XP2 RVA 0x2c72550
const char* Instance::GetValueTypeNameID(char* pszBuffer, size_t uiBufferSize) {
    if (pszBuffer) *pszBuffer = '\0';
    return pszBuffer;
}

// Linux XP2 RVA 0x2c72510
Types Instance::GetValueCategory() const { return Types::NONE; }

// Linux XP2 RVA 0x2c6db40
void Instance::PostEnact(uint dealId) {}

// Linux XP2 RVA 0x2c6db50
bool Instance::IsLocked() const { return m_bIsLocked; }

// Linux XP2 RVA 0x2c6db60
void Instance::SetLocked(bool bState) { m_bIsLocked = bState; }

// Linux XP2 RVA 0x2c6db70
void Instance::OnRemoveFromDeal(Deal::Instance* pkParentDeal) {}

// Linux XP2 RVA 0x2c6db80
bool Instance::IsUnacceptable() const { return m_bIsUnacceptable; }

// Linux XP2 RVA 0x2c6db90
void Instance::SetUnacceptable(bool bState) { m_bIsUnacceptable = bState; }

// Linux XP2 RVA 0x2c72440
const Instance::ParameterSet& Instance::GetParameters() const { return m_kParameters; }

// Linux XP2 RVA 0x2c72450
Instance::ParameterSet& Instance::EditParameters() { return m_kParameters; }

// Linux XP2 RVA 0x2c71d10
Instance::Instance()
    : m_pkParentDeal(nullptr), m_id(0), m_uiParentID(0), m_eType(Types::NONE), m_uiSubType(0),
      m_iEnactTurn(-1), m_iDuration(0), m_eFromPlayer(PlayerTypes::NO_PLAYER),
      m_eToPlayer(PlayerTypes::NO_PLAYER), m_bFromRenewed(false), m_bToRenewed(false),
      m_bIsLocked(false), m_bIsUnacceptable(false) {
    m_kParameters.SetManager(&Manager::GetParameterManager());
}

// Linux XP2 RVA 0x2c71ec0
void Instance::SetParent(const Instance* pkParent) { m_uiParentID = pkParent ? pkParent->GetID() : 0; }

// Linux XP2 RVA 0x2c71ee0
const Instance* Instance::GetParent() const { return m_uiParentID && m_pkParentDeal ? m_pkParentDeal->GetItemByID(m_uiParentID) : nullptr; }

// Linux XP2 RVA 0x2c71f00
Instance* Instance::EditParent() { return m_uiParentID && m_pkParentDeal ? m_pkParentDeal->EditItemByID(m_uiParentID) : nullptr; }

// Linux XP2 RVA 0x2c71f20
uint Instance::GetParentType() const {
    const auto* parent = GetParent();
    return parent ? parent->GetType() : 0;
}

// Linux XP2 RVA 0x2c6a210
bool Instance::IsChild() const { return m_uiParentID != 0; }

// Linux XP2 RVA 0x2c71dc0
PlayerTypes Instance::GetOtherPlayer(PlayerTypes ePlayer) const { return m_eFromPlayer == ePlayer ? m_eToPlayer : m_eFromPlayer; }

// Linux XP2 RVA 0x2c6dab0
void Instance::SetPlayers(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    m_eFromPlayer = eFromPlayer;
    m_eToPlayer = eToPlayer;
}

// Linux XP2 RVA 0x2c6a200
bool Instance::IsEnacted() const { return m_iEnactTurn >= 0; }

// Linux XP2 RVA 0x2c72990
int Instance::GetEndTurn() const { return m_iEnactTurn + m_iDuration; }

// Linux XP2 RVA 0x2c72010
void Instance::Enact(uint dealId) { m_iEnactTurn = Game::GetInstance().GetCurrentGameTurn(); }

// Linux XP2 RVA 0x2c71dd0
bool Instance::IsExpired() const {
    return Game::GetInstance().GetCurrentGameTurn() >= GetEndTurn() ||
           Game::DiplomaticRelations::Get().IsAtWar(m_eFromPlayer, m_eToPlayer);
}

// Linux XP2 RVA 0x2c725d0
void Instance::MakeAssociated(Deal::ItemArray& kList) const { kList.clear(); }

// Linux XP2 RVA 0x2c725e0
bool Instance::IsAssociatedWith(const Instance& kItem) const { return kItem.GetParentID() == GetID() || GetParentID() == kItem.GetID(); }

// Linux XP2 RVA 0x2c72560
bool Instance::IsEquivalent(const Instance& kItem) const {
    if (GetType() == kItem.GetType() && m_eType == kItem.m_eType && m_uiSubType == kItem.m_uiSubType &&
        m_iEnactTurn == kItem.m_iEnactTurn && m_iDuration == kItem.m_iDuration &&
        m_eFromPlayer == kItem.m_eFromPlayer && m_eToPlayer == kItem.m_eToPlayer) return true;
    return false;
}

// Linux XP2 RVA 0x2c71f40
Instance& Instance::operator=(const Instance& rhs) {
    if (&rhs == this) return *this;
    m_id = rhs.m_id;
    m_uiParentID = rhs.m_uiParentID;
    m_eType = rhs.m_eType;
    m_uiSubType = rhs.m_uiSubType;
    m_iEnactTurn = rhs.m_iEnactTurn;
    m_iDuration = rhs.m_iDuration;
    m_eFromPlayer = rhs.m_eFromPlayer;
    m_eToPlayer = rhs.m_eToPlayer;
    m_bFromRenewed = rhs.m_bFromRenewed;
    m_bToRenewed = rhs.m_bToRenewed;
    m_bIsLocked = rhs.m_bIsLocked;
    m_bIsUnacceptable = rhs.m_bIsUnacceptable;
    m_kParameters = rhs.m_kParameters;
    return *this;
}

} // namespace GameCore::Diplomacy::Deal::Item
