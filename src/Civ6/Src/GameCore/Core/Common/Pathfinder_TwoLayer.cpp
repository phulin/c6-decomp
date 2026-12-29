#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.parts/NodeVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Reconstruction/src/String/Buffer.inl"
#include "au/GameCore/Pathfinder/TwoLayer.cpp.h"

namespace GameCore::Pathfinder {

// Linux XP2 RVA 0x2a53e50
TwoLayer::TwoLayer() : m_ppaaPartialMoveNodes(nullptr) {}

// Linux XP2 RVA 0x2a53e80
// Linux XP2 RVA 0x2a53ec0
TwoLayer::~TwoLayer() {
    Uninitialize();
}

// Linux XP2 RVA 0x2a53ee0
void TwoLayer::Initialize(const InitializationParameters& kParams) {
    int iI, iJ;
    Uninitialize();
    Instance::Initialize(kParams);
    m_ppaaPartialMoveNodes = new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Pathfinder_TwoLayer.cpp"),
        0x30, 0x33, 0) WorkingNode*[m_iColumns];
    for (iI = 0; iI < m_iColumns; ++iI) {
        m_ppaaPartialMoveNodes[iI] = new (Platform::GetMemBlockType(),
            C6_SRC_CORE_COMMON("Pathfinder_TwoLayer.cpp"),
            0x33, 0x33, 0) WorkingNode[m_iRows];
        for (iJ = 0; iJ < m_iRows; ++iJ) {
            m_ppaaPartialMoveNodes[iI][iJ].m_iX = static_cast<short>(iI);
            m_ppaaPartialMoveNodes[iI][iJ].m_iY = static_cast<short>(iJ);
        }
    }
}

// Linux XP2 RVA 0x2a540c0
void TwoLayer::Uninitialize() {
    Instance::Uninitialize();
    if (m_ppaaPartialMoveNodes) {
        for (int x = 0; x < m_iColumns; ++x) {
            delete[] m_ppaaPartialMoveNodes[x];
            m_ppaaPartialMoveNodes[x] = nullptr;
        }
        delete[] m_ppaaPartialMoveNodes;
        m_ppaaPartialMoveNodes = nullptr;
    }
}

// Linux XP2 RVA 0x2a54180
WorkingNode* TwoLayer::GetPartialMoveNode(int iCol, int iRow) {
    return m_ppaaPartialMoveNodes[iCol] + iRow;
}

// Linux XP2 RVA 0x2a543d0
static void LogPathGeneration(const GameCore::Formation::Instance* formation, const char* path) {
    if (!GameCore::Context::Globals::GetLogging()->IsEnabled()) return;
    if (!GameCore::Context::Globals::GetLogging()->IsEnabled(0xfb86ecbfu) || !formation) return;

    const auto* configuration = GameCore::Context::Globals::GetConfiguration();
    const auto& player = configuration->GetPlayerConfiguration(static_cast<uint>(formation->GetOwner()));
    const char* civilization = player.GetCivilizationShortDescription();
    auto* logFile = GameCore::Context::Globals::GetLogging()->GetLogFile(
        GameCore::Context::Globals::GetEngineUtility()->IsGameCoreThread()
            || GameCore::Messages::Manager::IsExecutingMessage()
            ? L"AStar_GC.log" : L"AStar_APP.log",
        0, "Game Turn, Player, Unit, From X, From Y, To X, To Y, Info, Checksum");
    if (!logFile || !logFile->IsEnabled()) return;
    if (formation->GetUnitCount() != 0
        && GameCore::Player::Manager::GetInstance().IsValid(formation->GetOwner())) {
        if (const auto* unit = GameCore::Unit::CManager::GetUnit(
                GameCore::Player::UnitID(formation->GetOwner(), formation->GetUnitID(0)))) {
            logFile->Message("%03d, %s, %s (%d), %s",
                GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), civilization,
                GameCore::Types::GetName(unit->GetType()), unit->GetID(), path);
            return;
        }
    }
    logFile->Message("%03d, %s, FormationID: %d, %s",
        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), civilization,
        formation->GetID(), path);
}

// Linux XP2 RVA 0x2a54220
bool TwoLayer::GeneratePath(const GameCore::Formation::Instance* pkFormation,
                            int iXstart, int iYstart, int iXdest, int iYdest,
                            int iInfo, bool bReuse) {
    if (pkFormation) {
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        if (engineUtility->IsAppThread() && engineUtility->IsGameCoreExecuting()) return false;
        Instance::SetData(pkFormation);
        const bool result = Instance::GeneratePath(iXstart, iYstart, iXdest, iYdest, iInfo, bReuse);
        if (GameCore::Context::Globals::GetLogging()->IsEnabled()
            && GameCore::Context::Globals::GetLogging()->IsEnabled(0xfb86ecbfu)) {
            uint checksum = GameCore::Utilities::GetChecksumSeed();
            for (const auto* node = GetLastNode(); node; node = node->m_pParent) {
                checksum = GameCore::Utilities::MakeChecksum(&node->m_iX, 2, checksum);
                checksum = GameCore::Utilities::MakeChecksum(&node->m_iY, 2, checksum);
            }
            String::Buffer<256, String::ASCII> buffer;
            buffer.Format("%d, %d, %d, %d, %d, %8x", iXstart, iYstart, iXdest, iYdest,
                          iInfo, checksum);
            LogPathGeneration(pkFormation, buffer.c_str());
        }
        return result;
    }
    return false;
}

} // namespace GameCore::Pathfinder
