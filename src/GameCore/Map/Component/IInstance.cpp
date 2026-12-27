#include "GameCore/Map/Component/IInstance.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Map/Component/IInstance.cpp.h"

// Linux XP2 RVA 0x2a426a0
void GameCore::Map::Component::IInstance::DoTurn() {
}

// Linux XP2 RVA 0x2a426b0
void GameCore::Map::Component::IInstance::Update() {
}

namespace GameCore::Map::Component {

// Linux XP2 RVA 0x2a42660
IInstance::IInstance(GameCore::Map::IInstance * parent)
    : CoreComponent(parent) {}

// Linux XP2 RVA 0x2a426e0
bool IInstance::Read(::Serialization::IStream &, uint) { return true; }

// Linux XP2 RVA 0x2a426f0
bool IInstance::Write(::Serialization::OStream &) const { return true; }

// Linux XP2 RVA 0x2a42680
// Linux XP2 RVA 0x2a42690
IInstance::~IInstance() = default;

} // namespace GameCore::Map::Component

// Linux XP2 RVA 0x2a426c0
bool GameCore::Map::Component::IInstance::RestoreVisualState(VisualStateSequence) { return true; }

// Linux XP2 RVA 0x2a426d0
bool GameCore::Map::Component::IInstance::InitializeVisualState(VisualStateSequence) { return true; }
