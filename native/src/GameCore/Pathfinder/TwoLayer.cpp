#include "GameCore/Pathfinder/NodeVector.inl"
#include "GameCore/Pathfinder/TwoLayer.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Pathfinder/InitializationParameters.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/Memory.hpp"
#include "RecycledIDContainer.hpp"
#include "String/Buffer.inl"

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
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.cpp",
        0x30, 0x33, 0) WorkingNode*[m_iColumns];
    for (iI = 0; iI < m_iColumns; ++iI) {
        m_ppaaPartialMoveNodes[iI] = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.cpp",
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

// Linux XP2 RVA 0x2a541a0
const GameCore::Map::Plot::Instance* TwoLayer::GetPathEndTurnPlot() const {
    const WorkingNode* node = m_pBest;
    if (!node) return nullptr;
    if (node->m_pParent && node->m_iData2 != 1) {
        for (;;) {
            const WorkingNode* parent = node->m_pParent;
            if (!parent) return nullptr;
            if (parent->m_iData2 == 1) {
                return GameCore::Context::Globals::GetMap()->GetPlotUnchecked(
                    node->m_pParent->m_iX, node->m_pParent->m_iY);
            }
            node = parent;
        }
    }
    return GameCore::Context::Globals::GetMap()->GetPlotUnchecked(node->m_iX, node->m_iY);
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
        const GameCore::Player::UnitID unitId(formation->GetOwner(), formation->GetUnitID(0));
        if (const auto* unit = GameCore::Unit::CManager::GetUnit(unitId)) {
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
    if (!pkFormation) return false;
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

// Linux XP2 RVA 0x294a150
bool TwoLayer::GeneratePathTo(const GameCore::Formation::Instance* pkFormation,
                              int iXdest, int iYdest, int iInfo, bool bReuse) {
    const int iXstart = pkFormation->GetLocation().x;
    const int iYstart = pkFormation->GetLocation().y;
    return GeneratePath(pkFormation, iXstart, iYstart, iXdest, iYdest, iInfo, bReuse);
}

} // namespace GameCore::Pathfinder
