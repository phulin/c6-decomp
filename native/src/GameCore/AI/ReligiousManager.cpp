#include "GameCore/AI/ReligiousManager.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Serialization/IStream.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2182e80
void ReligiousManager::Destroy() {
    for (const auto& ai : m_aPlayerReligious) ai->Uninitialize();
    m_aPlayerReligious.clear();
}

// Linux XP2 RVA 0x2182ec0
Religious& ReligiousManager::GetReligiousAi(PlayerTypes player) {
    for (const auto& pkReligion : m_aPlayerReligious) {
        if (pkReligion->GetOwner() == player) return *pkReligion;
    }
    return *m_aPlayerReligious[0];
}

// Linux XP2 RVA 0x2182fa0
void ReligiousManager::OnPlayerIntroduced(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != PlayerTypes{-1}) AddReligiousAi(ePlayer);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2182a40
ReligiousManager::ReligiousManager() = default;

// Linux XP2 RVA 0x2182a50
ReligiousManager::~ReligiousManager() = default;

} // namespace GameCore::AI
