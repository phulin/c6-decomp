#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2bd4320
void GameCore::Rules::Cities::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Cities {

// Linux XP2 RVA 0x2bd40e0
bool Instance::IsKindOf(uint type) const { return type == 0xd65a8912 || type == 0; }

// Linux XP2 RVA 0x2bd4100
bool Instance::IsFinalKindOf(uint type) const { return type == 0xd65a8912; }

// Linux XP2 RVA 0x2bd7c30
uint Instance::GetID() const { return 0xd65a8912; }

} // namespace GameCore::Rules::Cities

// Linux XP2 RVA 0x2bd4190
void GameCore::Rules::Cities::Instance::Write(::Serialization::OStream &) {}
