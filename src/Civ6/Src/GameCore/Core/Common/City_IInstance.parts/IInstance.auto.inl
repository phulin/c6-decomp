#pragma once
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
namespace GameCore::City {
inline const GameCore::PlotCoord & IInstance::GetLocation() const {
    return m_kLocation.get();
}
}
namespace GameCore::City {
inline int IInstance::GetX() const {
    return m_kLocation.get().x;
}
}
namespace GameCore::City {
inline int IInstance::GetY() const {
    return m_kLocation.get().y;
}
}
namespace GameCore::City {
inline const Data::TypedVariantMap & IInstance::GetDynamicProperties() const {
    return m_kProperties.get();
}
}
inline GameCore::PlayerTypes GameCore::City::IInstance::GetOriginalOwner() const { return m_eOriginalOwner.get(); }
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
inline void GameCore::City::IInstance::InitializePostLoad() {
}
namespace GameCore::City {
inline bool IInstance::IsHuman() const {
    return Player::Manager::GetInstance().GetPlayer(m_eOwner.get()).IsHuman();
}
}
namespace GameCore::City {
inline bool IInstance::IsAI() const {
    return !Player::Manager::GetInstance().GetPlayer(m_eOwner.get()).IsHuman();
}
}
