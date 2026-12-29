#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/AI/Control/TechResearchContract.cpp.h"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200c310
TechResearchContract::TechResearchContract()
    : m_goalTech("m_goalTech", m_syncArchive, static_cast<TechTypes>(-1), false),
      m_nextTech("m_nextTech", m_syncArchive, static_cast<TechTypes>(-1), false),
      m_bestController("m_bestController", m_syncArchive, GameCore::INVALID_ID, false) {}

// Linux XP2 RVA 0x200c460
GameCore::AI::Control::Handle TechResearchContract::Initialize(GameCore::TechTypes goalTech, int priority, int presentValue, GameCore::PlayerTypes owner) {
    m_goalTech = goalTech;
    SetPresentValue(FixedPoint{presentValue});
    return InitializeBase(owner, UINT32_MAX, priority);
}

// Linux XP2 RVA 0x200c4e0
bool TechResearchContract::Execute(Research& controller) {
    const TechTypes goalTech = m_goalTech.get();
    controller.IncreasePriority(goalTech, GetPresentValue());
    return true;
}

// Linux XP2 RVA 0x200c520
bool TechResearchContract::Update(const Research& controller) {
    const auto& player = Context::Globals::GetPlayer(GetPlayer());
    const auto& playerTechs = player.GetTechs();
    const auto& gameTechs = Game::Techs::Get();
    (void)Definitions::GetTechnologyDefinitions();

    if (m_goalTech == static_cast<TechTypes>(-1)) {
        CancelContract();
        return false;
    }

    if (GetProgress() == ContractProgress::CP_IN_PROGRESS &&
        controller.GetCurrentResearch() != m_nextTech.get()) {
        CancelContract();
        return false;
    }

    if (playerTechs.HasTech(m_goalTech.get())) {
        SetStatus(ContractProgress::CP_COMPLETED);
    } else if (playerTechs.GetResearchingTech() == m_goalTech.get()) {
        m_nextTech = m_goalTech.get();
        SetStatus(ContractProgress::CP_IN_PROGRESS);
    } else if (playerTechs.CanResearch(m_goalTech.get())) {
        m_nextTech = m_goalTech.get();
    } else if (m_nextTech == static_cast<TechTypes>(-1) || !playerTechs.CanResearch(m_nextTech.get())) {
        ::Types::Vector<TechTypes, ::Types::LinearAlloc::Default<1, 0>> neededTechs;
        neededTechs.push_back(m_goalTech.get());

        while (neededTechs.size() != 0) {
            TechTypes tech = neededTechs.back();
            neededTechs.pop_back();

            const auto& prerequisites = gameTechs.GetTechPrerequisites(tech);
            bool canResearchTech = true;
            for (const auto prereq : prerequisites) {
                if (!playerTechs.HasTech(prereq)) {
                    neededTechs.push_back(prereq);
                    canResearchTech = false;
                }
            }

            if (canResearchTech) {
                m_nextTech = tech;
                break;
            }
        }
    } else {
        return true;
    }

    return true;
}

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200c740
bool TechResearchContract::Validate(const Research& controller) const {
    return m_goalTech != static_cast<TechTypes>(-1) && !controller.HasTech(m_goalTech.get()) &&
           GetProgress() != decltype(GetProgress())::CP_COMPLETED;
}

// Linux XP2 RVA 0x200c860
void TechResearchContract::Read(Serialization::IStream& stream) {
    Contract::Read(stream);
    unsigned version;
    stream >> version;
    m_goalTech = TechTypes(Serialization::ReadHashToIndexVersioned(
        stream, Definitions::GetTechnologyDefinitions(), version, 2, -1));
    m_nextTech = TechTypes(Serialization::ReadHashToIndexVersioned(
        stream, Definitions::GetTechnologyDefinitions(), version, 2, -1));
    if (version == 1) {
        stream >> m_goalTech;
        stream >> m_nextTech;
    }
    stream >> m_bestController;
}

// Linux XP2 RVA 0x200c950
void TechResearchContract::Write(Serialization::OStream& stream) const {
    Contract::Write(stream);
    stream << 2u;
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_goalTech.get()), Definitions::GetTechnologyDefinitions());
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_nextTech.get()), Definitions::GetTechnologyDefinitions());
    stream << m_bestController;
}

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200c7a0
void TechResearchContract::LogContract(Interfaces::ILogFile1* log, const Research& controller) const {
    if (log)
        log->Message("%d, %d, Tech Contract %d, %s, %3.1f", Game::GetInstance().GetCurrentGameTurn(),
                     controller.GetOwner(), GetId(),
                     Definitions::GetTechnologyDefinitions().At(uint(m_goalTech.get()))->GetTechnologyType(),
                     GetPresentValue().AsFloat());
}

} // namespace GameCore::AI::Control

#include "Reconstruction/inc/AutoVariableBodies.hpp"
