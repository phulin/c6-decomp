#pragma once
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.inl"
namespace GameCore::Diplomacy::Deal::Item {
inline Agreements::~Agreements() { Revoke(); }
}
namespace GameCore::Diplomacy::Deal::Item {
inline Agreements::Agreements() { m_uiSubType = static_cast<uint>(AgreementTypes::NO_DIPLOACTION); }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Agreements::SetAgreementType(AgreementTypes eAgreementType) { m_uiSubType = static_cast<uint>(eAgreementType); }
}
#include "FAutoVariableAccess.inl"
#include "GameCore/Diplomacy/Deal/Item/Instance.inl"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
namespace GameCore::Diplomacy::Deal::Item {
inline const Agreements* Agreements::Find(GameCore::PlayerTypes eFromPlayer,
                                   GameCore::PlayerTypes eToPlayer,
                                   AgreementTypes eAgreementType) {
    const GameCore::Diplomacy::Deal::DealArray& kDeals =
        GameCore::Diplomacy::Deal::Manager::GetPlayerDeals(eFromPlayer);
    for (GameCore::Diplomacy::Deal::DealArray::const_iterator itrDeal = kDeals.begin();
         itrDeal != kDeals.end(); ++itrDeal) {
        const GameCore::Diplomacy::Deal::Instance* pkDeal = *itrDeal;
        const GameCore::Diplomacy::Deal::ItemArray& kItems = pkDeal->GetItems();
        for (const auto& rItem : kItems) {
            if (rItem->GetType() != static_cast<uint>(GameCore::Diplomacy::Deal::Item::Types::AGREEMENTS) ||
                !rItem->IsEnacted() || rItem->IsExpired())
                continue;
            Agreements* pkAgreement = static_cast<Agreements*>(rItem.get());
            if (pkAgreement->GetOtherPlayer(eFromPlayer) == eToPlayer &&
                pkAgreement->GetAgreementType() == eAgreementType) return pkAgreement;
        }
    }
    return nullptr;
}
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Agreements::GetType() const { return ms_uiTypeHash; }
}
