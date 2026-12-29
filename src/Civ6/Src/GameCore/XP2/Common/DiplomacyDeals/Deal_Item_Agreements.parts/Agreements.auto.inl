#pragma once
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.inl"
namespace GameCore::Diplomacy::Deal::Item {
inline Agreements::~Agreements() { Revoke(); }
}
namespace GameCore::Diplomacy::Deal::Item {
inline Agreements::Agreements() { m_uiSubType = static_cast<uint>(AgreementTypes::NO_DIPLOACTION); }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Agreements::SetAgreementType(AgreementTypes eAgreementType) { m_uiSubType = static_cast<uint>(eAgreementType); }
}
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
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
