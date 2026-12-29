#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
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
