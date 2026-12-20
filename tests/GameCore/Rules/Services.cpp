#include "GameCore/Rules/Version.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Rules/Techs/Functions.hpp"
#include "GameCore/Rules/Civics/Functions.hpp"
#include "GameCore/Rules/Buildings/Instance.hpp"
#include "GameCore/Rules/Civics/Instance.hpp"
#include "GameCore/Rules/Civilizations/Functions.hpp"
#include "GameCore/Rules/Civilizations/Instance.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Governments/Functions.hpp"
#include "GameCore/Rules/Governments/Instance.hpp"
#include "GameCore/Rules/Religions/Functions.hpp"
#include "GameCore/Rules/Religions/Instance.hpp"
#include "GameCore/Rules/Techs/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"

#include <sstream>
#include <stdexcept>

namespace {
template<class Rule>
void registered_version(const char* name, unsigned int expected) {
    GameCore::Rules::Manager manager;
    manager.Register(name, {});
    manager.CreateRules();
    auto& entry = manager.entries.front();
    auto& core = dynamic_cast<GameCore::Rules::IInstance&>(*entry.GetInstance());
    if (core.GetID() != expected || !core.IsKindOf(expected) || !core.IsFinalKindOf(expected) ||
        !core.IsKindOf(0) || core.IsFinalKindOf(0) || core.IsKindOf(expected + 1) || core.IsFinalKindOf(expected + 1))
        throw std::runtime_error("registered rule identity");
    auto& rule = dynamic_cast<Rule&>(core);
    if constexpr (std::is_same_v<Rule, GameCore::Rules::Combat::Instance>)
        Simulation::Test::CheckRuleVersion(rule, rule.state);
    else
        Simulation::Test::CheckRuleVersion(rule, rule.last_read_version);
    core.Uninitialize();
    if (entry.GetInstance()) throw std::runtime_error("registered rule release");
}

template<class Instance>
void lifecycle(std::uint32_t expected) {
    auto slot = std::make_shared<Simulation::Components::RuleSlot>();
    auto* owner = static_cast<Instance*>(Simulation::Components::Rule::Install(slot, std::make_unique<Instance>()));
    if (owner->last_read_version || owner->GetID() != expected || !owner->IsKindOf(0) ||
        owner->IsFinalKindOf(0) || !owner->IsKindOf(expected) || !owner->IsFinalKindOf(expected) ||
        owner->IsKindOf(expected + 1) || owner->IsFinalKindOf(expected + 1))
        throw std::runtime_error("rule identity");
    std::istringstream input("abcd!");
    std::ostringstream output;
    owner->Read(input);
    owner->InitializePostLoad();
    owner->Write(output);
    if (owner->last_read_version != 0x64636261 || input.peek() != '!' || !output.str().empty())
        throw std::runtime_error("rule stream");
    owner->Initialize();
    if (owner->last_read_version) throw std::runtime_error("rule initialization");
    owner->Uninitialize();
    if (slot->instance) throw std::runtime_error("rule release");
    Instance unbound;
    unbound.Uninitialize();
}

void active_research_rules() {
    using namespace GameCore::Rules;
    using GameCore::Context::Globals;
    Simulation::Components::Context context;
    Simulation::Components::Game first(context, {}), second(context, {});
    GameCore::Game::Instance game;
    struct Restore {
        GameCore::Game::Instance* previous;
        ~Restore() { Globals::ms_pkCurrentGame = previous; }
    } restore{std::exchange(Globals::ms_pkCurrentGame, &game)};
    for (auto* owner : {&first, &second}) {
        game.components = owner;
        auto& rules = Manager::Get(*owner);
        for (auto name : {"TECHS", "CIVICS", "CIVILIZATIONS", "GOVERNMENTS", "RELIGIONS"})
            rules.Register(name, {});
        rules.Initialize();
        if (&Techs::Get() != rules.entries[0].GetInstance() || &Civics::Get() != rules.entries[1].GetInstance() ||
            &Civilizations::Get() != rules.entries[2].GetInstance() ||
            &Governments::Get() != rules.entries[3].GetInstance() || &Religions::Get() != rules.entries[4].GetInstance())
            throw std::runtime_error("active singleton identity");
        Techs::Get().last_read_version = owner == &first ? 3 : 7;
        Civics::Get().last_read_version = owner == &first ? 8 : 4;
    }
    game.components = &first;
    if (Techs::Get().last_read_version != 3 || Civics::Get().last_read_version != 8)
        throw std::runtime_error("live per-game research rules");
    auto* techs = &Techs::Get();
    first.rules->CreateRules();
    if (&Techs::Get() != techs || Techs::Get().last_read_version != 3)
        throw std::runtime_error("active service replaced on repeated creation");
    Civics::Get().Uninitialize();
    try {
        (void)Civics::Get();
        throw std::runtime_error("individually released civic rule still visible");
    } catch (const std::logic_error&) {}
    first.rules->CreateRules();
    if (Civics::Get().last_read_version || Techs::Get().last_read_version != 3)
        throw std::runtime_error("active service reconstruction");
    first.rules->Uninitialize();
    try {
        (void)Techs::Get();
        throw std::runtime_error("released technology rule still visible");
    } catch (const std::logic_error&) {}
    try {
        (void)Civics::Get();
        throw std::runtime_error("released civic rule still visible");
    } catch (const std::logic_error&) {}
    second.rules->Uninitialize();
}

template<class Row>
void prereqs() {
    using namespace GameCore::Definition;
    DefinitionCollectionWithTypeIndex<Row> rows;
    DefinitionCollectionWithTypeIndex<Era> eras;
    rows.m_Definitions.emplace_back(std::make_unique<Row>());
    auto& row = *rows.m_Definitions.front();
    const auto query = [&](std::uint32_t i) {
        return GameCore::Rules::Era::Shared::Instance::GetEraOfPrereqs(rows, eras, i);
    };
    if (query(0) != -1 || query(UINT32_MAX) != -1) throw std::runtime_error("missing prerequisite");
    Technology tech{};
    Civic civic{};
    row.m_PrereqTechReference = &tech;
    row.m_PrereqCivicReference = &civic;
    tech.SetEraReference(0);
    civic.SetEraReference(1);
    for (auto index : {5u, 3u}) {
        auto& era = eras.m_Definitions.emplace_back(std::make_unique<Era>());
        era->m_CollectionIndex = index;
        era->m_ChronologyIndex = INT32_MIN;
    }
    if (query(0) != -1) throw std::runtime_error("minimum chronology");
    eras.m_Definitions[0]->m_ChronologyIndex = -3;
    eras.m_Definitions[1]->m_ChronologyIndex = -3;
    if (query(0) != 5) throw std::runtime_error("technology wins tie");
    eras.m_Definitions[1]->m_ChronologyIndex = 4;
    if (query(0) != 3) throw std::runtime_error("later civic");
    civic.SetEraReference(-1);
    if (query(0) != 5) throw std::runtime_error("invalid civic era");
}
}

int main() {
    active_research_rules();
    using namespace GameCore::Rules;
    registered_version<Combat::Instance>("COMBAT", 0x8256dbe1);
    registered_version<Diplomacy::Instance>("DIPLOMACY", 0xfc731e25);
    registered_version<Districts::Instance>("DISTRICTS", 0xd3def9cc);
    registered_version<Economic::Instance>("ECONOMIC", 0xe2d56ff4);
    registered_version<Espionage::Instance>("ESPIONAGE", 0x34668093);
    registered_version<Improvements::Instance>("IMPROVEMENT", 0xd23c514a);
    registered_version<Movement::Instance>("MOVEMENT", 0xcd11f644);
    registered_version<Players::Instance>("PLAYERS", 0xe6f44243);
    registered_version<Units::Instance>("UNITS", 0xe11b4906);
    registered_version<Yields::Instance>("YIELDS", 0x83626bbf);
    GameCore::Rules::Manager manager;
    for (auto name : {"BUILDINGS", "CIVICS", "CIVILIZATIONS", "ERA", "GOVERNMENTS", "RELIGIONS", "TECHS"})
        manager.Register(name, {});
    manager.Initialize();
    manager.InitializePostLoad();
    for (const auto& entry : manager.entries)
        if (!entry.GetInstance()) throw std::runtime_error("missing built-in rule");
    manager.Uninitialize();
    if (!manager.entries.empty()) throw std::runtime_error("registered rule release");
    prereqs<GameCore::Definition::District>();
    prereqs<GameCore::Definition::Policy>();
    lifecycle<Buildings::Instance>(0x216c57b7);
    {
        auto owner = std::make_unique<Buildings::Instance>();
        if (Buildings::Get(owner) != owner.get()) throw std::runtime_error("bound buildings");
        owner.reset();
        if (Buildings::Get(owner)) throw std::runtime_error("unbound buildings");
    }
    lifecycle<Civics::Instance>(0x2a09e61f);
    lifecycle<Civilizations::Instance>(0x2ea66215);
    lifecycle<Era::Instance>(0xffb92716);
    {
        auto owner = std::make_unique<Era::Instance>();
        if (Era::Get(owner) != owner.get()) throw std::runtime_error("bound era");
        owner.reset();
        if (Era::Get(owner)) throw std::runtime_error("unbound era");
    }
    lifecycle<Governments::Instance>(0xbf8f7586);
    lifecycle<Religions::Instance>(0x64423157);
    lifecycle<Techs::Instance>(0xe09a3f3c);
}
