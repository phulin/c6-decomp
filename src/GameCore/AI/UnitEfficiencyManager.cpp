#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/UnitCombatRange.inl"
#include "Types/DynamicBitField.inl"
#include "GameCore/AI/UnitEfficiencyManager.hpp"
#include "FixedPointT.inl"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/UnitAiInfoCollection.inl"
#include "GameCore/Definition/UnitReference.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/Instance.hpp"

#include "Platform/Memory.hpp"
#include "Platform/StaticHeapAllocator.inl"
#include "String/BasicT.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

// Find instantiates vector indexing before the efficiency loop calls units.At().
template const GameCore::Definition::Unit*
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(uint32_t) const;

namespace GameCore::AI {

// Linux XP2 RVA 0x21bcda0
UnitEfficiencyManager::UnitEfficiencyManager()
    : m_numUnitTypes(0),
      m_efficiencies(nullptr),
      m_aiTypes(nullptr),
      m_aiTypesMem(nullptr) {}

// Linux XP2 RVA 0x21bcdd0
// Linux XP2 RVA 0x21bce40
UnitEfficiencyManager::~UnitEfficiencyManager() {
    Uninitialize();
}

// Linux XP2 RVA 0x21bcdf0
void UnitEfficiencyManager::Uninitialize() {
    if (m_efficiencies) delete[] m_efficiencies;
    m_efficiencies = nullptr;
    if (m_aiTypes) delete[] m_aiTypes;
    m_aiTypes = nullptr;
    if (m_aiTypesMem) delete[] m_aiTypesMem;
    m_aiTypesMem = nullptr;
}

// Linux XP2 RVA 0x21bce60
void UnitEfficiencyManager::Initialize() {
    if (!Context::Globals::GetGame()) return;

    const auto& units = Definitions::GetUnitDefinitions();
    m_numUnitTypes = units.GetCount();
    if (m_efficiencies) return;
    m_efficiencies = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.cpp",
        0xa2, 0x33, 0) GameCore::FixedPoint[m_numUnitTypes * m_numUnitTypes];
    std::memset(m_efficiencies, 0,
        m_numUnitTypes * m_numUnitTypes * sizeof(GameCore::FixedPoint));

    if (m_aiTypes || m_aiTypesMem) return;

    m_aiTypes = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.cpp",
        0xa6, 0x33, 0) UnitAiTypeTracker[m_numUnitTypes];
    const uint numAiTypes = Definitions::GetUnitAiInfoDefinitions().GetCount();
    const uint memSizeNeeded = UnitAiTypeTracker::GetMemSizeNeeded(numAiTypes);
    m_aiTypesMem = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.cpp",
        0xa9, 0x33, 0) int32[m_numUnitTypes * memSizeNeeded];
    std::memset(m_aiTypesMem, 0,
        m_numUnitTypes * memSizeNeeded * sizeof(int32));
    Execute(0);
}

// Linux XP2 RVA 0x21bcfe0
void UnitEfficiencyManager::Execute(const uint32) {
    CalculateEfficiencies();
}

// Linux XP2 RVA 0x21bcff0
void UnitEfficiencyManager::CalculateEfficiencies() {
    const bool bPrevEventState = Reporting::Event::Enable(false);
    Context::Globals::GetLogging()->SetLogFileName(
        AI_UNIT_EFFICIENCIES, L"AI_UnitEfficiency.csv", 0, nullptr);
    Context::Globals::GetLogging()->SetTypeEnabled(
        AI_UNIT_EFFICIENCIES,
        Context::Globals::GetLogging()->IsEnabled(0x10b39140u));

    const auto& units = Definitions::GetUnitDefinitions();
    m_numUnitTypes = units.GetCount();
    const uint numAiTypes = Definitions::GetUnitAiInfoDefinitions().GetCount();
    const uint memSizeNeeded = UnitAiTypeTracker::GetMemSizeNeeded(numAiTypes);
    GameCore::Player::Instance* neutralPlayer =
        GameCore::Player::Manager::GetInstance().GetScratchPlayer(true);

    if (neutralPlayer) {
        for (const auto& unit : units) {
            m_aiTypes[unit->GetCollectionIndex()].Init(
                m_aiTypesMem + unit->GetCollectionIndex() * memSizeNeeded, numAiTypes);
            GameCore::Unit::InitializationParameters unitParams;
            unitParams.m_eUnitTypeHash = GameCore::Utilities::MakeHash(unit->GetUnitType());
            neutralPlayer->EditUnits().Create(unitParams);
        }

        for (uint i = 0; i < m_numUnitTypes; ++i) {
            const GameCore::Definition::UnitReference homeUnit = units.At(i);
            for (const auto* aiTypeRef : homeUnit->GetAiInfoCollection()) {
                m_aiTypes[i].SetBit(
                    aiTypeRef->GetUnitAiTypeReference()->GetCollectionIndex());
            }

            m_efficiencies[i * m_numUnitTypes + i] = 1.0f;

            const int homeAttack =
                homeUnit->GetCombat() >
                    (homeUnit->GetRangedCombat() > homeUnit->GetBombard()
                        ? homeUnit->GetRangedCombat()
                        : homeUnit->GetBombard())
                    ? homeUnit->GetCombat()
                    : (homeUnit->GetRangedCombat() > homeUnit->GetBombard()
                        ? homeUnit->GetRangedCombat()
                        : homeUnit->GetBombard());
            [[maybe_unused]] const int homeDefense = homeUnit->GetCombat();
            const int homeRange = homeUnit->GetRange();
            const int homeSpeed = homeUnit->GetBaseMoves();
            const bool homeIsAntiAir = homeUnit->GetAntiAirCombat() > 0;
            const bool homeIsCivilian = homeAttack == 0 && !homeIsAntiAir;
            const bool homeIsAir = GameCore::Definition::Utility::NameToDomainType(
                homeUnit->GetDomainHash()) == GameCore::DomainTypes::DOMAIN_AIR;

            GameCore::Combat::Results homeUnitOnAttack;
            homeUnitOnAttack.SetUnit(GameCore::Combat::MEMBER_ATTACKER,
                neutralPlayer->GetUnits().Find(static_cast<GameCore::UnitTypes>(i)));
            GameCore::Combat::Results homeUnitOnDefense;
            homeUnitOnDefense.SetUnit(GameCore::Combat::MEMBER_DEFENDER,
                neutralPlayer->GetUnits().Find(static_cast<GameCore::UnitTypes>(i)));

            for (uint j = i + 1; j < m_numUnitTypes; ++j) {
                const GameCore::Definition::UnitReference awayUnit = units.At(j);
                const int awayAttack =
                    awayUnit->GetCombat() >
                        (awayUnit->GetRangedCombat() > awayUnit->GetBombard()
                            ? awayUnit->GetRangedCombat()
                            : awayUnit->GetBombard())
                        ? awayUnit->GetCombat()
                        : (awayUnit->GetRangedCombat() > awayUnit->GetBombard()
                            ? awayUnit->GetRangedCombat()
                            : awayUnit->GetBombard());
                [[maybe_unused]] const int awayDefense = awayUnit->GetCombat();
                const int awayRange = awayUnit->GetRange();
                const int awaySpeed = awayUnit->GetBaseMoves();
                const bool awayIsAntiAir = awayUnit->GetAntiAirCombat() > 0;
                const bool awayIsCivilian = awayAttack == 0 && !awayIsAntiAir;
                const bool awayIsAir = GameCore::Definition::Utility::NameToDomainType(
                    awayUnit->GetDomainHash()) == GameCore::DomainTypes::DOMAIN_AIR;

                if (homeIsCivilian) {
                    if (awayIsCivilian) {
                        m_efficiencies[i * m_numUnitTypes + j] = 1.0f;
                        m_efficiencies[j * m_numUnitTypes + i] = 1.0f;
                    } else {
                        m_efficiencies[i * m_numUnitTypes + j] = 0.01f;
                        m_efficiencies[j * m_numUnitTypes + i] = 100.0f;
                    }
                    continue;
                } else if (awayIsCivilian) {
                    m_efficiencies[i * m_numUnitTypes + j] = 100.0f;
                    m_efficiencies[j * m_numUnitTypes + i] = 1.0f;
                    continue;
                }

                homeUnitOnAttack.SetUnit(GameCore::Combat::MEMBER_DEFENDER,
                    neutralPlayer->GetUnits().Find(static_cast<GameCore::UnitTypes>(j)));
                homeUnitOnDefense.SetUnit(GameCore::Combat::MEMBER_ATTACKER,
                    neutralPlayer->GetUnits().Find(static_cast<GameCore::UnitTypes>(j)));
                GameCore::Combat::Manager::SetCombatTypeFromMembers(&homeUnitOnAttack);
                GameCore::Combat::Manager::GenerateCombatResults(&homeUnitOnAttack, true, true);
                GameCore::Combat::Manager::SetCombatTypeFromMembers(&homeUnitOnDefense);
                GameCore::Combat::Manager::GenerateCombatResults(&homeUnitOnDefense, true, true);

                const GameCore::FixedPoint damageToHomeUnit(
                    homeUnitOnDefense.GetDamageTo(GameCore::Combat::MEMBER_DEFENDER));
                const GameCore::FixedPoint damageToHomeUnitWhenAttacking(
                    homeUnitOnAttack.GetDamageTo(GameCore::Combat::MEMBER_ATTACKER));
                const GameCore::FixedPoint damageToAwayUnit(
                    homeUnitOnAttack.GetDamageTo(GameCore::Combat::MEMBER_DEFENDER));
                const GameCore::FixedPoint damageToAwayUnitWhenAttacking(
                    homeUnitOnDefense.GetDamageTo(GameCore::Combat::MEMBER_ATTACKER));

                const bool isAntiAirCombat =
                    (homeIsAntiAir != awayIsAntiAir) && (homeIsAir != awayIsAir);
                const int freeTurnsForHomeUnit = homeRange > awayRange && !isAntiAirCombat && homeRange >= awaySpeed
                    ? static_cast<int>(std::ceil(
                        (static_cast<float>(homeRange) - 1.0f) /
                        static_cast<float>(awaySpeed))) : 0;
                const int freeTurnsForAwayUnit = !isAntiAirCombat && !freeTurnsForHomeUnit && awayRange >= homeSpeed
                    ? static_cast<int>(std::ceil(
                        (static_cast<float>(awayRange) - 1.0f) /
                        static_cast<float>(homeSpeed))) : 0;

                GameCore::FixedPoint maxdamageToAwayUnit =
                    damageToAwayUnit + damageToAwayUnitWhenAttacking;
                if (maxdamageToAwayUnit < 1) maxdamageToAwayUnit = 1;
                GameCore::FixedPoint maxdamageToHomeUnit =
                    damageToHomeUnit + damageToHomeUnitWhenAttacking;
                if (maxdamageToHomeUnit < 1) maxdamageToHomeUnit = 1;
                GameCore::FixedPoint turnsForHomeToKillAway =
                    GameCore::FixedPoint(freeTurnsForAwayUnit) +
                    GameCore::FixedPoint(100) / maxdamageToAwayUnit;
                GameCore::FixedPoint turnsToAwayToKillHome =
                    GameCore::FixedPoint(freeTurnsForHomeUnit) +
                    GameCore::FixedPoint(100) / maxdamageToHomeUnit;
                if (turnsToAwayToKillHome <= 0) turnsToAwayToKillHome.SetRaw(1);
                if (turnsForHomeToKillAway <= 0) turnsForHomeToKillAway.SetRaw(1);
                GameCore::FixedPoint awayEfficiency =
                    turnsForHomeToKillAway / turnsToAwayToKillHome;
                GameCore::FixedPoint homeEfficiency =
                    turnsToAwayToKillHome / turnsForHomeToKillAway;

                if (awayIsAir && homeIsAntiAir) {
                    awayEfficiency -= std::min(
                        awayEfficiency,
                        GameCore::FixedPoint(0.05f) *
                            GameCore::FixedPoint(homeUnit->GetAntiAirCombat()));
                    homeEfficiency += std::max(
                        homeEfficiency,
                        GameCore::FixedPoint(0.05f) *
                            GameCore::FixedPoint(homeUnit->GetAntiAirCombat()));
                } else if (homeIsAir && awayIsAntiAir) {
                    homeEfficiency -= std::min(
                        homeEfficiency,
                        GameCore::FixedPoint(0.05f) *
                            GameCore::FixedPoint(awayUnit->GetAntiAirCombat()));
                    awayEfficiency += std::max(
                        awayEfficiency,
                        GameCore::FixedPoint(0.05f) *
                            GameCore::FixedPoint(awayUnit->GetAntiAirCombat()));
                }

                m_efficiencies[i * m_numUnitTypes + j] = homeEfficiency;
                m_efficiencies[j * m_numUnitTypes + i] = awayEfficiency;
            }
        }

        if (GameCore::Interfaces::ILogFile1* log =
                Context::Globals::GetLogging()->GetLogFile(AI_UNIT_EFFICIENCIES)) {
            if (log->IsEnabled()) {
                String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> header("");
                for (auto it = units.begin(); it != units.end(); ++it) {
                    header += ",";
                    header += (*it)->GetUnitType();
                }
                log->Message(header.c_str());
                for (uint i = 0; i < units.GetCount(); ++i) {
                    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> line(
                        units.At(i)->GetUnitType());
                    String::BasicT<Platform::StaticHeapAllocator<5, 0>, String::ASCII> text;
                    for (uint j = 0; j < m_numUnitTypes; ++j) {
                        text.Format(", %3.2f",
                            m_efficiencies[i * m_numUnitTypes + j].AsFloat());
                        line += text;
                    }
                    log->Message(line.c_str());
                }
            }
        }

        GameCore::Player::Units& kNeutralPlayerUnits = neutralPlayer->EditUnits();
        for (auto unit = kNeutralPlayerUnits.Begin(); unit != kNeutralPlayerUnits.End(); ++unit) {
            neutralPlayer->EditUnits().Destroy(&*unit);
        }
        GameCore::Player::Manager::GetInstance().ReleaseScratchPlayer();
        // XP2 only restores reporting after releasing a scratch player.
        Reporting::Event::Enable(bPrevEventState);
    }
}

// Linux XP2 RVA 0x21bde50
GameCore::FixedPoint UnitEfficiencyManager::GetEfficiency(
    GameCore::UnitTypes aggressor, GameCore::UnitTypes defender) const {
    return m_efficiencies[unsigned(aggressor) * m_numUnitTypes + unsigned(defender)];
}

// Linux XP2 RVA 0x21bde70
bool UnitEfficiencyManager::HasAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) const {
    return m_aiTypes[static_cast<int>(unit)].GetBit(unsigned(aiType)) != 0;
}

} // namespace GameCore::AI
