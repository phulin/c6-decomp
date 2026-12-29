#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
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
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

namespace Serialization {

// Linux XP2 RVA 0x2182800
OStream& operator<<(OStream& stream, const GameCore::AI::ReligiousManager& value) {
    const int version = 2;
    stream << version;
    stream << static_cast<unsigned int>(value.m_aPlayerReligious.size());
    for (auto it = value.m_aPlayerReligious.begin(); it != value.m_aPlayerReligious.end(); ++it) {
        stream << **it;
    }
    return stream;
}

// Linux XP2 RVA 0x2182880
IStream& operator>>(IStream& stream, GameCore::AI::ReligiousManager& value) {
    int version;
    stream >> version;
    unsigned int numPlayers;
    stream >> numPlayers;
    if (version == 1) {
        stream >> numPlayers;
    }
    value.m_aPlayerReligious.clear();
    value.m_aPlayerReligious.reserve(numPlayers);
    for (unsigned int i = 0; i < numPlayers; ++i) {
        auto* pkReligious = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
            53, 0x33, 0) GameCore::AI::Religious;
        stream >> *pkReligious;
        value.m_aPlayerReligious.push_back(std::unique_ptr<GameCore::AI::Religious>(pkReligious));
    }
    return stream;
}

} // namespace Serialization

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

// Linux XP2 RVA 0x2182b00
void ReligiousManager::Initialize() {
    int numPlayers = GameCore::Player::Manager::GetInstance().GetWasEverAliveCount();
    m_aPlayerReligious.reserve(numPlayers);

    for (const auto& majorCiv : GameCore::Player::Manager::GetInstance().EditAliveMajors()) {
        m_aPlayerReligious.push_back(std::unique_ptr<Religious>(
            new (Platform::GetMemBlockType(),
                 "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
                 0x5f, 0x33, 0) Religious()));
        m_aPlayerReligious.back()->Initialize(majorCiv);
    }

    for (const auto& minorCiv : GameCore::Player::Manager::GetInstance().EditAliveMinors()) {
        m_aPlayerReligious.push_back(std::unique_ptr<Religious>(
            new (Platform::GetMemBlockType(),
                 "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
                 0x65, 0x33, 0) Religious()));
        m_aPlayerReligious.back()->Initialize(minorCiv);
    }

    for (const auto& freeCityCiv : GameCore::Player::Manager::GetInstance().EditAliveFreeCities()) {
        m_aPlayerReligious.push_back(std::unique_ptr<Religious>(
            new (Platform::GetMemBlockType(),
                 "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
                 0x6b, 0x33, 0) Religious()));
        m_aPlayerReligious.back()->Initialize(freeCityCiv);
    }

    for (const auto& barbarianCiv : GameCore::Player::Manager::GetInstance().EditAliveBarbarians()) {
        m_aPlayerReligious.push_back(std::unique_ptr<Religious>(
            new (Platform::GetMemBlockType(),
                 "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
                 0x71, 0x33, 0) Religious()));
        m_aPlayerReligious.back()->Initialize(barbarianCiv);
    }
}

ReligiousManager::ReligiousManager() = default;
}

namespace GameCore::AI {
ReligiousManager::~ReligiousManager() = default;
}

namespace GameCore::AI {

Religious& ReligiousManager::AddReligiousAi(PlayerTypes player) {
    if (GameCore::Player::Manager::GetInstance().IsValid(player)) {
        for (const auto& pkReligion : m_aPlayerReligious) {
            if (pkReligion->GetOwner() == player) return *pkReligion;
        }

        m_aPlayerReligious.push_back(std::unique_ptr<Religious>(
            new (Platform::GetMemBlockType(),
                 "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
                 0xab, 0x33, 0) Religious()));
        m_aPlayerReligious.back()->Initialize(
            &GameCore::Player::Manager::GetInstance().GetPlayer(player));
        return *m_aPlayerReligious.back();
    }
    return *m_aPlayerReligious[0];
}

// Linux XP2 RVA 0x2182fa0
void ReligiousManager::OnPlayerIntroduced(GameCore::PlayerTypes ePlayer) {
    if (ePlayer != static_cast<PlayerTypes>(-1)) AddReligiousAi(ePlayer);
}

// Linux XP2 RVA 0x2183120
void ReligiousManager::RemoveReligiousAi(PlayerTypes player) {
    if (!GameCore::Player::Manager::GetInstance().IsValid(player)) return;

    auto itr = m_aPlayerReligious.begin();
    while (itr != m_aPlayerReligious.end()) {
        if ((*itr)->GetOwner() == player) {
            (*itr)->Uninitialize();
            m_aPlayerReligious.erase(itr);
            return;
        }
        ++itr;
    }
}

// Linux XP2 RVA 0x2183190
FAutoArchive* ReligiousManager::CreateMajorCivReligious(
    FAutoArchiveHeader& archiveHeader, Serialization::IStream& archiveData) {
    GameCore::Player::ComponentID diplomacyId(archiveHeader.GetID());
    GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(diplomacyId.GetPlayer());
    GameCore::AI::ReligiousManager& ReligiousManager =
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetReligiousManager();
    GameCore::AI::Religious& religionAi = ReligiousManager.AddReligiousAi(kPlayer.GetID());
    religionAi.GetAutoArchive().load(archiveData);
    religionAi.PostAutoArchiveCreate(&kPlayer);
    return &religionAi.GetAutoArchive();
}

// Linux XP2 RVA 0x2183220
bool ReligiousManager::DestroyMajorCivReligious(FAutoArchiveHeader& destroyArchive) {
    GameCore::Player::ComponentID diplomacyId(destroyArchive.GetID());
    GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(diplomacyId.GetPlayer());
    GameCore::AI::ReligiousManager& ReligiousManager =
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetReligiousManager();
    ReligiousManager.RemoveReligiousAi(kPlayer.GetID());
    return true;
}

} // namespace GameCore::AI

namespace GameCore::AI {

const Religious& ReligiousManager::GetReligiousAi(PlayerTypes player) const {
    for (const auto& pkReligion : m_aPlayerReligious) {
        if (pkReligion->GetOwner() == player) return *pkReligion;
    }
    return *m_aPlayerReligious[0];
}

} // namespace GameCore::AI
