#pragma once
#include "GameCore/Player/CityResource.hpp"
#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString CityResource::toString() const {
    AutoVariableString text;
    text += "m_cityID: ";
    text << m_cityID;
    text += "m_eResource: ";
    text << m_eResource;
    return text;
}
}
