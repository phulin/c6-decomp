#pragma once
#include "GameCore/Diplomacy/Deal/Item/Resources.hpp"
#include "GameCore/Player/Resources.hpp"
namespace GameCore::Diplomacy::Deal::Item {
inline Resources::~Resources() {
    Revoke();
}
}
namespace GameCore::Diplomacy::Deal::Item {
inline Resources::Resources()
    : m_iAmount(0) { SetResource(ResourceTypes::NO_RESOURCE); }
}
