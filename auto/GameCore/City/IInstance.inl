#pragma once
#include "GameCore/City/IInstance.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/IInstance.inl"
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
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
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
