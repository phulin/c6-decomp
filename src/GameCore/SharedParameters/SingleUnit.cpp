#include "AutoVariableString.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/SharedParameters/SingleUnit.hpp"

#include "Data/TypedVariantMap.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"
#include "au/GameCore/SharedParameters/SingleUnit.cpp.h"

namespace GameCore::SharedParameters {

static const int SingleUnit_CurrentVersion = 1;

// Linux XP2 RVA 0x2d51e50
bool SingleUnit::Write(::Serialization::OStream & saveTo) const {
    saveTo << SingleUnit_CurrentVersion;
    saveTo << kUnit0;
    saveTo << uiModifiers;
    return true;
}

// Linux XP2 RVA 0x2d51e90
bool SingleUnit::Read(::Serialization::IStream & loadFrom) {
    int iVersion;
    loadFrom >> iVersion;
    loadFrom >> kUnit0;
    loadFrom >> uiModifiers;
    return true;
}

// Linux XP2 RVA 0x2d51ed0
bool SingleUnit::Read(const ::Data::TypedVariantMap & kParameters, uint uiPlayerKey,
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

// Linux XP2 RVA 0x2d51fb0
bool SingleUnit::Read(const ::Data::TypedVariantMap & kParameters) {
    return Read(kParameters, 0xd6ee6f87, 0x438a2440, &kUnit0);
}

} // namespace GameCore::SharedParameters

namespace GameCore::SharedParameters {

// Linux XP2 RVA 0x2d51f40
AutoVariableString SingleUnit::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("Unit ID: %d:%d, uiModifiers: %u", static_cast<int>(kUnit0.GetPlayer()), kUnit0.GetID(), uiModifiers);
    return result;
}

} // namespace GameCore::SharedParameters
