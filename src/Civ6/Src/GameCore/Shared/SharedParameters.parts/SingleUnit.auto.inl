#pragma once
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
namespace GameCore::SharedParameters {
inline bool SingleUnit::Read(const ::Data::TypedVariantMap & kParameters, uint uiPlayerKey,
                      uint uiIDKey, GameCore::Player::UnitID * pkOut) {
    const ::Data::TypedVariant * pkPlayer = kParameters.FindVariant(uiPlayerKey);
    const ::Data::TypedVariant * pkID = kParameters.FindVariant(uiIDKey);
    if (pkPlayer && pkID) {
        pkOut->SetPlayer(static_cast<GameCore::PlayerTypes>(pkPlayer->GetValue().m_iValue));
        pkOut->SetID(pkID->GetValue().m_uiValue);
    } else {
        pkOut->Reset();
    }
    return true;
}
}
