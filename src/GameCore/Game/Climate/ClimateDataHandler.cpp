#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/Game/Climate/ClimateDataHandler.hpp"
#include "GameCore/Game/Climate/ClimateDataModel.inl"
#include "FAutoArchive.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/DroughtID.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/NotificationData.hpp"
#include "GameCore/Game/Climate/Drought.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Climate/OneOff.hpp"
#include "GameCore/Game/Climate/Storm.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/OneOffID.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/StormID.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2974190
ClimateDataHandler::ClimateDataHandler(FAutoArchive & kParentArchive)
    : ClimateData(),
      SeaLevelModel(),
      AtmosphereModel(),
      ResourceModel(),
      StormModel(),
      DroughtModel(),
      OneOffModel(),
      ClimateDataModel(kParentArchive) {}

// Linux XP2 RVA 0x2974320
GameCore::Game::Climate::ClimateData & ClimateDataHandler::EditValues() { return *this; }

// Linux XP2 RVA 0x2975330
void ClimateDataHandler::SetClimateChangeForLastSeaLevelEvent(int iLevel) {
    m_iClimateChangeForLastSeaLevelEvent = iLevel;
}

// Linux XP2 RVA 0x2975360
void ClimateDataHandler::SetSeverityForLastSeaLevelEvent(int iLevel) {
    m_iSeverityForLastSeaLevelEvent = iLevel;
}

// Linux XP2 RVA 0x2df3320
void ClimateDataHandler::ChangeTilesFlooded(int iDelta) {
    m_iTilesFlooded = m_iTilesFlooded.get() + iDelta;
}

// Linux XP2 RVA 0x2df3350
void ClimateDataHandler::ChangeTilesSubmerged(int iDelta) {
    m_iTilesSubmerged = m_iTilesSubmerged.get() + iDelta;
}

// Linux XP2 RVA 0x296a9a0
GameCore::Game::Climate::Storm * ClimateDataHandler::EditStormByIndex(int iStormIndex) {
    if (iStormIndex < 0 || iStormIndex >= static_cast<int>(m_aStorms.get().size())) return nullptr;
    return &m_aStorms.edit()[iStormIndex];
}

// Linux XP2 RVA 0x296aa00
GameCore::Game::Climate::Storm * ClimateDataHandler::EditActiveStormByIndex(int iStormIndex) {
    if (static_cast<uint>(iStormIndex) >= m_aActiveStorms.size()) return nullptr;
    return EditStormByID(m_aActiveStorms[iStormIndex]);
}

// The ID variants evaluate GetID for both bounds, like the index variants.
// Its unsigned return type lets Clang drop the lower comparison but retain the call.
// Linux XP2 RVA 0x296aa60
GameCore::Game::Climate::Storm * ClimateDataHandler::EditStormByID(const GameCore::StormID kID) {
    if (kID.GetID() < 0 || kID.GetID() >= m_aStorms.get().size()) return nullptr;
    return &m_aStorms.edit()[kID.GetID()];
}

// Linux XP2 RVA 0x296aad0
void ClimateDataHandler::SetStormInactive(const GameCore::StormID kID) {
    if (GameCore::Game::Climate::Storm * pStorm = EditStormByID(kID))
        pStorm->m_bActive = false;

    for (auto it = m_aActiveStorms.begin(); it != m_aActiveStorms.end(); ++it) {
        if (*it == kID) {
            m_aActiveStorms.erase(it);
            break;
        }
    }
}

// Linux XP2 RVA 0x296ab80
GameCore::Game::Climate::Drought * ClimateDataHandler::EditDroughtByIndex(int iDroughtIndex) {
    if (iDroughtIndex < 0 || iDroughtIndex >= static_cast<int>(m_aDroughts.get().size())) return nullptr;
    return &m_aDroughts.edit()[iDroughtIndex];
}

// Linux XP2 RVA 0x296abe0
GameCore::Game::Climate::Drought * ClimateDataHandler::EditActiveDroughtByIndex(int iDroughtIndex) {
    if (static_cast<uint>(iDroughtIndex) >= m_aActiveDroughts.size()) return nullptr;
    return EditDroughtByID(m_aActiveDroughts[iDroughtIndex]);
}

// Linux XP2 RVA 0x296ac40
GameCore::Game::Climate::Drought * ClimateDataHandler::EditDroughtByID(const GameCore::DroughtID kID) {
    if (kID.GetID() < 0 || kID.GetID() >= m_aDroughts.get().size()) return nullptr;
    return &m_aDroughts.edit()[kID.GetID()];
}

// Linux XP2 RVA 0x296acb0
void ClimateDataHandler::SetDroughtInactive(const GameCore::DroughtID kID) {
    if (GameCore::Game::Climate::Drought * pDrought = EditDroughtByID(kID))
        pDrought->m_bActive = false;

    for (auto it = m_aActiveDroughts.begin(); it != m_aActiveDroughts.end(); ++it) {
        if (*it == kID) {
            m_aActiveDroughts.erase(it);
            break;
        }
    }
}

// Linux XP2 RVA 0x296ad60
GameCore::Game::Climate::OneOff * ClimateDataHandler::EditOneOffByID(const GameCore::OneOffID kID) {
    if (kID.GetID() < 0 || kID.GetID() >= m_aOneOffs.get().size()) return nullptr;
    return &m_aOneOffs.edit()[kID.GetID()];
}

// Linux XP2 RVA 0x296add0
void ClimateDataHandler::SetOneOffInactive(const GameCore::OneOffID kID) {
    if (EditOneOffByID(kID)) {
        for (auto it = m_aActiveOneOffs.begin(); it != m_aActiveOneOffs.end(); ++it) {
            if (*it == kID) {
                m_aActiveOneOffs.erase(it);
                break;
            }
        }
    }
}

} // namespace GameCore::Game::Climate
