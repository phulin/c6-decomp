#pragma once
#include "GameCore/City/Districts.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
namespace GameCore::City {
inline uint Districts::size() const {
    return m_kDistricts.size();
}
}
namespace GameCore::City {
inline int Districts::GetExtraDistricts() const {
    return m_iExtraDistricts;
}
}
namespace GameCore::City {
inline void Districts::ChangeExtraDistricts(int iDelta) {
    m_iExtraDistricts += iDelta;
}
}
namespace GameCore::City {
inline GameCore::Player::Instance & Districts::EditPlayer() {
    return Player::Manager::Edit().EditPlayer(GetCity().GetOwner());
}
}
