#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"

// Linux XP2 RVA 0x2d4b2a0
uint GameCore::Reporting::Value::GetKey() const {
    return m_uiKey;
}

// Linux XP2 RVA 0x2d4b2b0
const ::Data::TypedVariant & GameCore::Reporting::Value::GetValue() const { return m_kVariant; }
