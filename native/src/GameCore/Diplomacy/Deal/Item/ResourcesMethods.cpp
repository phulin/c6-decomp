#include "GameCore/Diplomacy/Deal/Item/Resources.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Types/Functions.hpp"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c73a10
uint Resources::GetType() const { return ms_uiTypeHash; }

// Linux XP2 RVA 0x2c738c0
int Resources::GetAmount() const { return m_iAmount; }

// Linux XP2 RVA 0x2c738d0
void Resources::SetAmount(int iAmount) { m_iAmount = iAmount; }

// Linux XP2 RVA 0x2c73770
Types Resources::GetValueCategory() const { return Types::RESOURCES; }

// Linux XP2 RVA 0x2c72b90
Resources::Resources()
    : m_iAmount(0) { SetResource(ResourceTypes::NO_RESOURCE); }

// Linux XP2 RVA 0x2c72d90
void Resources::DoTurn(uint dealId) { if (IsExpired()) Revoke(); }

// Linux XP2 RVA 0x2c739f0
ResourceTypes Resources::GetResource() const { return static_cast<ResourceTypes>(static_cast<int>(GetValueType())); }

// Linux XP2 RVA 0x2c73690
uint Resources::TranslateValueType(uint uiForSubType, uint eValueType) { return static_cast<uint>(GameCore::Types::GetIndex(static_cast<ResourceTypes>(eValueType))); }

// Linux XP2 RVA 0x2c73800
bool Resources::IsEquivalent(const Instance& kItem) const {
    return Instance::IsEquivalent(kItem) && GetResource() == static_cast<const Resources&>(kItem).GetResource() &&
           (GetDuration() != 0 || GetParentID() == kItem.GetParentID());
}

// Linux XP2 RVA 0x2c73860
bool Resources::IsMutuallyExclusiveWith(const Instance& kItem) const {
    return GetType() == kItem.GetType() && m_uiSubType == kItem.GetSubType() &&
           m_eFromPlayer == kItem.GetFromPlayer() && m_eToPlayer == kItem.GetToPlayer();
}

// Linux XP2 RVA 0x2c73220
Instance& Resources::operator=(const Instance& rhs) {
    if (this != &rhs && GetType() == rhs.GetType()) {
        Instance::operator=(rhs);
        m_iAmount = static_cast<const Resources&>(rhs).m_iAmount;
    }
    return *this;
}

} // namespace GameCore::Diplomacy::Deal::Item
