#include "GameCore/Rules/Diplomacy/Instance.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2be2710
void GameCore::Rules::Diplomacy::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Diplomacy {

// Linux XP2 RVA 0x2be2680
bool Instance::IsKindOf(uint type) const { return !type || type == GetID(); }

// Linux XP2 RVA 0x2be26a0
bool Instance::IsFinalKindOf(uint type) const { return type == GetID(); }

// Linux XP2 RVA 0x2be2b80
uint Instance::GetID() const { return 0xfc731e25; }

} // namespace GameCore::Rules::Diplomacy

// Linux XP2 RVA 0x2be26f0
void GameCore::Rules::Diplomacy::Instance::Write(::Serialization::OStream &) {}
