#include "Civ6/Src/GameCore/Core/Common/Map_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/GameCore/Map/Component/IInstance.cpp.h"

namespace GameCore::Map::Component {

// Linux XP2 RVA 0x2a42660
IInstance::IInstance(GameCore::Map::IInstance * parent)
    : CoreComponent(parent) {}

// Linux XP2 RVA 0x2a426e0
bool IInstance::Read(::Serialization::IStream &, uint) { return true; }

// Linux XP2 RVA 0x2a426f0
bool IInstance::Write(::Serialization::OStream &) const { return true; }

} // namespace GameCore::Map::Component

// Linux XP2 RVA 0x2a426c0
bool GameCore::Map::Component::IInstance::RestoreVisualState(VisualStateSequence) { return true; }

// Linux XP2 RVA 0x2a426d0
bool GameCore::Map::Component::IInstance::InitializeVisualState(VisualStateSequence) { return true; }

namespace GameCore::Map::Component {
IInstance::~IInstance() = default;
}
