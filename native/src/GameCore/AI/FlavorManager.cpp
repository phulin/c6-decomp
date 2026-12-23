#include "FAutoVariableDestructor.inl"
#include "GameCore/AI/FlavorManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ba7d0
FlavorManager::~FlavorManager() = default;

} // namespace GameCore::AI
