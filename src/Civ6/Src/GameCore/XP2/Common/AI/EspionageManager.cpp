#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

namespace Serialization {

// Linux XP2 RVA 0x20b9200
OStream& operator<<(OStream& stream, const GameCore::AI::EspionageManager& value) {
    const int version = 1;
    stream << version;
    stream << static_cast<unsigned int>(value.m_aPlayerEspionage.size());
    for (auto it = value.m_aPlayerEspionage.begin(); it != value.m_aPlayerEspionage.end(); ++it) {
        stream << **it;
    }
    return stream;
}

// Linux XP2 RVA 0x20b9280
IStream& operator>>(IStream& stream, GameCore::AI::EspionageManager& value) {
    int version;
    stream >> version;
    unsigned int numPlayers;
    stream >> numPlayers;
    value.m_aPlayerEspionage.clear();
    value.m_aPlayerEspionage.reserve(numPlayers);
    for (unsigned int i = 0; i < numPlayers; ++i) {
        auto* pkEspionage = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            48, 0x33, 0) GameCore::AI::Espionage;
        stream >> *pkEspionage;
        value.m_aPlayerEspionage.push_back(std::unique_ptr<GameCore::AI::Espionage>(pkEspionage));
    }
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x20b98c0
void EspionageManager::Destroy() {
    for (const auto& ai : m_aPlayerEspionage) ai->Uninitialize();
    m_aPlayerEspionage.clear();
}

// Linux XP2 RVA 0x20b9900
Espionage& EspionageManager::GetEspionageAi(GameCore::PlayerTypes player) {
    for (const auto& pkReligion : m_aPlayerEspionage) {
        if (pkReligion->GetOwner() == player) return *pkReligion;
    }
    return *m_aPlayerEspionage[0];
}

// Linux XP2 RVA 0x20b9500
void EspionageManager::Initialize() {
    const int numPlayers = GameCore::Player::Manager::GetInstance().GetWasEverAliveCount();
    m_aPlayerEspionage.reserve(numPlayers);

    for (GameCore::Player::Instance* const& majorCiv :
         GameCore::Player::Manager::GetInstance().EditAliveMajors()) {
        m_aPlayerEspionage.push_back(EspionagePtr(new (
            Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            0x5a, 0x33, 0) Espionage()));
        m_aPlayerEspionage.back()->Initialize(majorCiv);
    }

    for (GameCore::Player::Instance* const& minorCiv :
         GameCore::Player::Manager::GetInstance().EditAliveMinors()) {
        m_aPlayerEspionage.push_back(EspionagePtr(new (
            Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            0x60, 0x33, 0) Espionage()));
        m_aPlayerEspionage.back()->Initialize(minorCiv);
    }

    for (GameCore::Player::Instance* const& freeCityCiv :
         GameCore::Player::Manager::GetInstance().EditAliveFreeCities()) {
        m_aPlayerEspionage.push_back(EspionagePtr(new (
            Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            0x66, 0x33, 0) Espionage()));
        m_aPlayerEspionage.back()->Initialize(freeCityCiv);
    }

    for (GameCore::Player::Instance* const& barbarianCiv :
         GameCore::Player::Manager::GetInstance().EditAliveBarbarians()) {
        m_aPlayerEspionage.push_back(EspionagePtr(new (
            Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            0x6c, 0x33, 0) Espionage()));
        m_aPlayerEspionage.back()->Initialize(barbarianCiv);
    }
}

EspionageManager::EspionageManager() = default;
}

namespace GameCore::AI {
EspionageManager::~EspionageManager() = default;
}

namespace GameCore::AI {

Espionage& EspionageManager::AddEspionageAi(GameCore::PlayerTypes player) {
    if (GameCore::Player::Manager::GetInstance().IsValid(player)) {
        for (const auto& pkReligion : m_aPlayerEspionage) {
            if (pkReligion->GetOwner() == player) return *pkReligion;
        }

        m_aPlayerEspionage.push_back(EspionagePtr(new (
            Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            0x9d, 0x33, 0) Espionage()));
        m_aPlayerEspionage.back()->Initialize(
            &GameCore::Player::Manager::GetInstance().GetPlayer(player));
        return *m_aPlayerEspionage.back();
    }

    return *m_aPlayerEspionage[0];
}

// Linux XP2 RVA 0x20b9b60
void EspionageManager::RemoveEspionageAi(GameCore::PlayerTypes player) {
    if (!GameCore::Player::Manager::GetInstance().IsValid(player)) return;

    for (auto itr = m_aPlayerEspionage.begin(); itr != m_aPlayerEspionage.end(); ++itr) {
        if ((*itr)->GetOwner() == player) {
            (*itr)->Uninitialize();
            m_aPlayerEspionage.erase(itr);
            return;
        }
    }
}

// Linux XP2 RVA 0x20b9bd0
void EspionageManager::OnPlayerIntroduced(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != static_cast<PlayerTypes>(-1)) AddEspionageAi(ePlayer);
}

// Linux XP2 RVA 0x20b9be0
FAutoArchive* EspionageManager::CreateMajorCivEspionage(
    FAutoArchiveHeader& archiveHeader, Serialization::IStream& archiveData) {
    GameCore::Player::ComponentID diplomacyId(archiveHeader.GetID());
    GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(diplomacyId.GetPlayer());
    EspionageManager& espionageManager =
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEspionageManager();
    Espionage& espionageAi = espionageManager.AddEspionageAi(kPlayer.GetID());
    espionageAi.GetAutoArchive().load(archiveData);
    return &espionageAi.GetAutoArchive();
}

// Linux XP2 RVA 0x20b9c70
bool EspionageManager::DestroyMajorCivEspionage(FAutoArchiveHeader& destroyArchive) {
    GameCore::Player::ComponentID diplomacyId(destroyArchive.GetID());
    GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(diplomacyId.GetPlayer());
    EspionageManager& espionageManager =
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEspionageManager();
    espionageManager.RemoveEspionageAi(kPlayer.GetID());
    return true;
}

} // namespace GameCore::AI

namespace GameCore::AI {

const Espionage& EspionageManager::GetEspionageAi(GameCore::PlayerTypes player) const {
    for (const auto& pkReligion : m_aPlayerEspionage) {
        if (pkReligion->GetOwner() == player) return *pkReligion;
    }
    return *m_aPlayerEspionage[0];
}

} // namespace GameCore::AI
