#include "GameCore/Cache/Player/Diplomacy.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerDiplomacy/EventStream/Entry.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/CapturedSpy.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/MissionHistoryRecord.hpp"
#include "GameCore/Player/OffMapSpy.hpp"
#include "au/GameCore/Cache/Player/Diplomacy.cpp.h"

// Linux XP2 RVA 0x27cdee0
void GameCore::Cache::Player::Diplomacy::Uninitialize() {
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27cde40
Diplomacy::Diplomacy(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27ce620
void Diplomacy::Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool) {
    m_kValues = kEventData.m_kValues;
}

// Linux XP2 RVA 0x27cef30
int Diplomacy::GetSpyCapacity() const {
    return m_kValues.m_iSpyCapacity;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {


} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
Diplomacy::~Diplomacy() = default;
}
