#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "au/GameCore/Map/Player/Visibility/InstanceText.cpp.h"

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x2bba830
AutoVariableString Instance::Layer::toString() const {
    AutoVariableString text;
    text += "ID=";
    text << m_id;
    text += ", Index=";
    text << m_uiIndex;
    text += ", Count=";
    text << m_uiCount;
    text += ", GridWidth=";
    text << m_uiGridWidth;
    text += ", VisibilityCount={";
    for (size_t i = 0; i < m_uiCount; ++i) {
        if (i != 0) text += ", ";
        text << m_pCount[i];
    }
    text += "}";
    return text;
}

} // namespace GameCore::Map::Player::Visibility

// Linux XP2 RVA 0x2bba7e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Player::Visibility::Instance::Layer & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2bba6b0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Player::Visibility::PlayerTypeCount & readFrom) {
    saveTo << readFrom.ePlayer;
    saveTo.append(",");
    saveTo << readFrom.uCount;
    return saveTo;
}
