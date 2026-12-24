"""Small class_types fixtures for the declaration renderer."""
import unittest

if __package__:
    from .render import enum_decl, infer_access, infer_factory_leaves, render
else:
    from render import enum_decl, infer_access, infer_factory_leaves, render


def member(kind, name, decl, access="public", **kwargs):
    return dict(kind=kind, name=name, decl=decl, access=access, **kwargs)


def record(name, *members, kind="class", **kwargs):
    return dict(name=name, short_name=name.rsplit("::", 1)[-1], kind=kind,
                members=members, **kwargs)


class RenderTest(unittest.TestCase):
    def setUp(self):
        self.problems = []

    def draw(self, root, *children):
        return render(root, {r["name"]: r for r in (root, *children)}, self.problems)

    def test_exported_special_members_keep_other_operations(self):
        evaluation = self.draw(record("GameCore::AI::PlotEvaluation", kind="struct"))
        self.assertIn("PlotEvaluation& operator=(PlotEvaluation&&);", evaluation)
        self.assertIn("PlotEvaluation& operator=(const PlotEvaluation&) = default;", evaluation)
        self.assertIn("PlotEvaluation(PlotEvaluation&&) = default;", evaluation)
        status = self.draw(record("GameCore::Emergency::Reflection::Status1", kind="struct"))
        self.assertIn("Status1& operator=(const Status1&);", status)
        self.assertIn("Status1& operator=(Status1&&) = default;", status)
        job = self.draw(record("GameCore::AI::EspionageAnalyzer",
                               member("method", "EspionageAnalyzer", "EspionageAnalyzer();")))
        self.assertIn("virtual ~EspionageAnalyzer();", job)
        self.assertNotIn("    EspionageAnalyzer() = default;", job)
        self.assertIn("EspionageAnalyzer(EspionageAnalyzer&&) = default;", job)
        self.assertNotIn("operator=", self.draw(record("Other::PlotEvaluation")))

    def test_alliance_signal_enum_converts_to_uint(self):
        decl = "enum class AllianceTypes : int32 { NO_ALLIANCE = -1, };"
        self.assertEqual(enum_decl(decl, "GameCore::AllianceTypes"),
                         "enum AllianceTypes : int32 { NO_ALLIANCE = -1, };")
        self.assertEqual(enum_decl(decl, "Other::AllianceTypes"), decl)

    def test_lua_table_can_construct_its_private_field(self):
        self.assertIn("friend class Table;", self.draw(record("Lua::Table::Field")))

    def test_static_bit_field_member_alignment(self):
        words = member("field", "m_ints", "UINT_T m_ints[1];")
        self.assertIn("alignas(16) UINT_T m_ints[1];",
                      self.draw(record("Types::StaticBitField", words)))
        self.assertNotIn("alignas", self.draw(record("Other", words)))

    def test_hash_table_can_construct_its_iterator(self):
        iterator = self.draw(record("Types::HashTableForwardIterator", template_decl="template<class VALUE_T>"))
        self.assertIn("template<class> friend struct HashTable_Base;", iterator)
        self.assertNotIn("friend struct HashTable_Base;", self.draw(record("Types::ForwardIterator")))

    def test_hash_table_storage_starts_empty(self):
        storage = self.draw(record("Types::HashTable_Base",
                                   member("field", "m_nCapacity", "uint m_nCapacity;"),
                                   member("field", "m_pHashes", "uint * m_pHashes;")))
        self.assertIn("uint m_nCapacity{};", storage)
        self.assertIn("uint * m_pHashes{};", storage)

    def test_conversion_results_construct_both_power_fields_from_integer_zero(self):
        name = "GameCore::Player::Resources::ConvertResourceResults"
        body = self.draw(record(name,
                                member("field", "iNumResourcesConverted", "int iNumResourcesConverted;"),
                                member("field", "xTotalPowerGenerated", "FixedPoint xTotalPowerGenerated;"),
                                member("field", "xPowerRemainder", "FixedPoint xPowerRemainder;")))
        self.assertIn("int iNumResourcesConverted{0};", body)
        self.assertIn("FixedPoint xTotalPowerGenerated{0};", body)
        self.assertIn("FixedPoint xPowerRemainder{0};", body)

    def test_trade_path_counters_start_at_zero(self):
        counters = ("foreignTradingPosts", "ownTradingPosts", "multipleDomainFeatures",
                    "portalUses", "bestRouteTiles", "waterTiles")
        body = self.draw(record("GameCore::Trade::PathTransportationFeatures",
                                *(member("field", name, f"int {name};") for name in counters)))
        for name in counters:
            self.assertIn("int " + name + "{};", body)

    def test_initialize_on_use_const_get_only_modifies_cached_fields(self):
        body = self.draw(record("GameCore::InitializeOnUse",
                                member("field", "m_Func", "IntitializerFunction m_Func;"),
                                member("field", "m_Value", "T m_Value;"),
                                member("field", "m_bInitialized", "bool m_bInitialized;"),
                                template_decl="template<class T>"))
        self.assertIn("mutable T m_Value;", body)
        self.assertIn("mutable bool m_bInitialized;", body)
        self.assertNotIn("mutable IntitializerFunction", body)

    def test_const_cache_setter_can_update_value_and_flag(self):
        body = self.draw(record("GameCore::CachedValue",
                                member("field", "m_Value", "T m_Value;"),
                                member("field", "m_bIsCached", "bool m_bIsCached;"),
                                template_decl="template<class T>"))
        self.assertIn("mutable T m_Value;", body)
        self.assertIn("mutable bool m_bIsCached;", body)

    def test_diplomatic_support_can_bind_transition_functions(self):
        body = self.draw(record("GameCore::AI::DiplomaticTransition"))
        self.assertIn("friend class DiplomaticSupport;", body)
        self.assertIn("0x209c983", self.problems[0]["witness"])

    def test_diplomacy_can_name_savings_account(self):
        account = member("enum", "SAVINGS_TYPE", "enum class SAVINGS_TYPE { SLUSH_FUND };", "private")
        infer_access([record("GameCore::AI::Economic", account)], self.problems)
        self.assertEqual(account["access"], "public")
        self.assertIn("0x206980d", self.problems[0]["witness"])

    def test_back_insert_iterator_needs_vector_value_type(self):
        value_type = member("typedef", "value_type", "using value_type = T;", "private")
        infer_access([record("Types::Vector", value_type)], self.problems)
        self.assertEqual(value_type["access"], "public")
        self.assertIn("0x2067ec0", self.problems[0]["witness"])

    def test_control_progress_is_named_by_stream_operators(self):
        progress = member("enum", "ContractProgress", "enum class ContractProgress { CP_INVALID };", "private")
        infer_access([record("GameCore::AI::Control::Contract", progress)], self.problems)
        self.assertEqual(progress["access"], "public")
        self.assertIn("0x2018d60", self.problems[0]["witness"])

    def test_lua_grant_uses_private_initialization_parameters(self):
        self.assertIn("friend class GameCore::Lua::IGameGreatPeople;",
                      self.draw(record("GameCore::Game::GreatPeople")))

    def test_cache_fill_reads_private_era_data(self):
        self.assertIn("friend class GameCore::Cache::Game::Eras;",
                      self.draw(record("GameCore::Game::Eras")))

    def test_deal_manager_assigns_players_and_id(self):
        self.assertIn("friend class Manager;", self.draw(record("GameCore::Diplomacy::Deal::Instance")))

    def test_context_sets_global_configuration(self):
        self.assertIn("friend class Instance;", self.draw(record("GameCore::Context::Globals")))

    def test_city_destroy_directive_access(self):
        body = self.draw(record("GameCore::City::Commands::Destroy"))
        self.assertIn("friend class GameCore::Player::TurnManager;", body)
        self.assertIn("friend class GameCore::Combat::Manager;", body)

    def test_unit_initializer_keeps_virtual_base_overload(self):
        self.assertIn("using CInstance::Initialize;",
                      self.draw(record("GameCore::Unit::Instance")))

    def test_factory_can_initialize_shared_behavior_tree_data(self):
        self.assertIn("friend class Factory;",
                      self.draw(record("GameCore::AI::BehaviorTree::SharedData",
                                       template_decl="template<class T>")))

    def test_behavior_tree_manager_can_run_private_turn_methods(self):
        self.assertIn("friend class Factory;",
                      self.draw(record("GameCore::AI::BehaviorTree::BehaviorTree")))
        self.assertIn("friend class Manager;",
                      self.draw(record("GameCore::AI::BehaviorTree::BehaviorTree")))

    def test_exploration_map_default_entry_has_zero_cells(self):
        ctor = member("method", "ExplorationInfo", "ExplorationInfo(uint cells);", rva=0x21ac7e0)
        self.assertIn("ExplorationInfo(uint cells = 0);",
                      self.draw(record("GameCore::AI::ExplorationInfo", ctor, kind="struct")))

    def test_control_handle_can_manage_contract_references(self):
        self.assertIn("friend class Handle;", self.draw(record("GameCore::AI::Control::Contract")))
        self.assertIn("friend class Manager;", self.draw(record("GameCore::AI::Control::Contract")))
        self.assertIn("friend class Manager;", self.draw(record("GameCore::AI::Control::Factory")))
        self.assertIn("friend class Factory;", self.draw(record("GameCore::AI::Control::Contract")))
        self.assertIn("friend class Factory;", self.draw(record("GameCore::AI::Control::UnitRequestContract")))
        self.assertIn("friend class MoveList;", self.draw(record("GameCore::AI::Move")))

    def test_civ_knowledge_can_read_city_and_camp_observations(self):
        self.assertIn("friend class CivKnowledge;", self.draw(record("GameCore::AI::CityKnowledge")))
        self.assertIn("friend class CivKnowledge;", self.draw(record("GameCore::AI::BarbarianKnowledge")))

    def test_action_vector_can_check_both_handler_players(self):
        self.assertIn("friend class ActionEvalVector;",
                      self.draw(record("GameCore::AI::DiplomaticActionHandler")))

    def test_diplomatic_can_trigger_private_state_transitions(self):
        self.assertIn("friend class Diplomatic;", self.draw(record("GameCore::AI::DiplomaticState")))

    def test_state_vector_can_iterate_private_diplomatic_transitions(self):
        self.assertIn("friend class StateVector;", self.draw(record("GameCore::AI::DiplomaticState")))

    def test_economic_can_manage_trade_routes(self):
        self.assertIn("friend class GameCore::AI::Economic;", self.draw(record("GameCore::AI::Trade::Player")))

    def test_military_can_use_defense_type_in_search_predicates(self):
        self.assertIn("friend class Military;", self.draw(record("GameCore::AI::MilitaryDefense")))

    def test_city_manager_can_run_private_city_build_turn_methods(self):
        self.assertIn("friend class CityManager;", self.draw(record("GameCore::AI::CityBuild")))

    def test_clans_can_create_a_camp_defender(self):
        self.assertIn("friend class ClansManager;",
                      self.draw(record("GameCore::Barbarian::Instance")))

    def test_terrain_builder_can_update_land_count(self):
        self.assertIn("friend class GameCore::Map::Terrain::Builder;",
                      self.draw(record("GameCore::Map::Instance")))

    def test_formation_movement_can_read_path_search_limits(self):
        self.assertIn("friend class Movement;",
                      self.draw(record("GameCore::Formation::MovementPathFinder")))

    def test_database_logger_base_has_out_of_line_constructor(self):
        self.assertIn("IDatabaseLogger();", self.draw(record("Database::IDatabaseLogger")))

    def test_player_units_can_assign_ownership_and_archive_id(self):
        self.assertIn("friend class GameCore::Player::Units;",
                      self.draw(record("GameCore::Unit::IInstance")))

    def test_player_units_can_mark_delayed_death(self):
        self.assertIn("friend class GameCore::Player::Units;",
                      self.draw(record("GameCore::Unit::CInstance")))

    def test_combat_updates_formation_movement_directly(self):
        self.assertIn("friend class GameCore::Combat::Manager;",
                      self.draw(record("GameCore::Formation::Instance")))

    def test_formation_movement_can_update_last_path(self):
        self.assertIn("friend class Movement;",
                      self.draw(record("GameCore::Formation::Instance")))

    def test_improvement_builder_can_edit_pillage_state(self):
        self.assertIn("friend class GameCore::Map::Improvement::Builder;",
                      self.draw(record("GameCore::Map::Plot::Instance")))

    def test_barbarians_can_evaluate_new_operations(self):
        self.assertIn("friend class GameCore::Barbarian::Manager;",
                      self.draw(record("GameCore::AI::Military")))

    def test_clans_can_initialize_a_converted_city_state(self):
        self.assertIn("friend class GameCore::Barbarian::ClansManager;",
                      self.draw(record("GameCore::Player::Instance")))

    def test_initializer_can_start_player_systems(self):
        self.assertIn("friend class GameCore::Game::Initializer;",
                      self.draw(record("GameCore::Player::Instance")))

    def test_random_events_record_per_player_damage(self):
        self.assertIn("friend class RandomEvents;",
                      self.draw(record("GameCore::Game::PlayerRandomDamageArray")))

    def test_city_build_queue_resets_project_yields(self):
        self.assertIn("friend class BuildQueue;", self.draw(record("GameCore::City::Instance")))

    def test_city_rules_precreate_canal_connections(self):
        self.assertIn("friend class GameCore::Rules::Cities::Instance;",
                      self.draw(record("GameCore::City::BuildQueue")))

    def test_city_placement_edits_tracked_location(self):
        self.assertIn("friend class Placement;", self.draw(record("GameCore::City::IInstance")))

    def test_ocean_splitter_assigns_plots_to_territories(self):
        self.assertIn("friend class OceanSplitter;", self.draw(record("GameCore::Map::Territory::Builder")))

    def test_unit_manager_sets_hidden_visibility(self):
        self.assertIn("friend class Manager;", self.draw(record("GameCore::Unit::Instance")))

    def test_route_builder_updates_trade_paths(self):
        self.assertIn("friend class GameCore::Map::Route::Builder;",
                      self.draw(record("GameCore::Trade::Manager")))

    def test_make_trade_route_edits_graph(self):
        self.assertIn("friend class GameCore::Unit::Operations::MakeTradeRoute;",
                      self.draw(record("GameCore::Trade::Manager")))
        self.assertIn("friend class GameCore::Unit::Operations::MakeTradeRoute;",
                      self.draw(record("GameCore::Trade::Graph")))

    def test_signal_accepts_empty_callback_by_default(self):
        ctor = member("method", "Signal", "Signal(const Signal::CallbackFunction & method);")
        self.assertIn("Signal(const Signal::CallbackFunction & method = {});",
                      self.draw(record("GameCore::Message::Signal", ctor)))
        self.assertNotIn("method = {}", self.draw(record("Other::Signal", ctor)))

    def test_city_operation_base_constructor_does_not_throw(self):
        ctor = member("method", "BaseHandler", "BaseHandler();", rva=0x2822940)
        self.assertIn("BaseHandler() noexcept;", self.draw(record("GameCore::City::Operations::BaseHandler", ctor)))
        self.assertNotIn("noexcept", self.draw(record("Other::BaseHandler", ctor)))

    def test_unit_operations_update_automation_and_activity(self):
        self.assertIn("friend class GameCore::Unit::Operations::Manager;",
                      self.draw(record("GameCore::Unit::CInstance")))
        self.assertIn("friend class GameCore::Unit::Operations::Manager;",
                      self.draw(record("GameCore::Unit::Instance")))
        self.assertIn("friend class Manager;",
                      self.draw(record("GameCore::Unit::Operations::BaseHandler")))

    def test_area_builder_can_assign_plot_area(self):
        body = self.draw(record("GameCore::Map::Plot::Instance"))
        self.assertIn("friend class GameCore::Map::Area::Builder;", body)
        self.assertIn("friend class GameCore::Map::Route::Builder;", body)
        self.assertNotIn("Area::Builder", self.draw(record("Other::Plot::Instance")))

    def test_player_operations_can_name_native_queue_insert_modes(self):
        for owner in ("Techs", "Culture"):
            mode = member("enum", "InsertMode", "enum InsertMode { EXCLUSIVE };", "private")
            infer_access([record("GameCore::Player::" + owner, mode)], self.problems)
            self.assertEqual(mode["access"], "public")

    def test_culture_cache_access_and_civics_command_type(self):
        self.assertIn("friend class GameCore::Cache::City::CulturalIdentity;",
                      self.draw(record("GameCore::City::CulturalIdentity")))
        self.assertIn("friend class GameCore::Cache::Player::Culture;",
                      self.draw(record("GameCore::Player::Culture")))
        command = record("GameCore::Messages::CivicsCommand",
                         member("enum", "CivicsCommandType", "enum CivicsCommandType { ENACT_POLICY };", "private"))
        infer_access([command], self.problems)
        self.assertEqual(command["members"][0]["access"], "public")

    def test_player_manager_initializes_players_and_adds_components(self):
        for owner in ("IInstance", "Instance"):
            body = self.draw(record(f"GameCore::Player::{owner}"))
            self.assertIn("friend class Manager;", body)
            self.assertNotIn("friend class Manager;", self.draw(record(f"Other::{owner}")))

    def test_manager_access_to_registration_slot(self):
        for owner in ("City::Commands", "City::Operations", "Unit::Commands"):
            body = self.draw(record(f"GameCore::{owner}::BaseHandler"))
            self.assertEqual(body.count("friend class Manager;"), 1)
        self.assertNotIn("friend class Manager;", self.draw(record("Other::BaseHandler")))

    def test_value_conversion_template_collects_all_specializations(self):
        body = self.draw(record("Field",
            member("method", "operator int<int>", "operator int() const;",
                   type="int", linkage="_ZNK3Lua5Table5FieldcvT_IiEEv", rva=0x27b3cb0),
            member("method", "operator unsigned int<unsigned int>", "operator unsigned int() const;",
                   type="unsigned int", linkage="_ZNK3Lua5Table5FieldcvT_IjEEv", rva=0x2ce88a0)))
        self.assertEqual(body.count("operator MethodT0() const;"), 1)
        self.assertIn("// XP2 declaration 0x27b3cb0", body)
        self.assertIn("// XP2 declaration 0x2ce88a0", body)
        self.assertNotIn("operator int()", body)

    def test_pointer_conversion_retains_template_parameter(self):
        body = self.draw(record("Data::TypedVariant",
            member("method", "operator const char *", "operator const char *() const;",
                   type="const char *", linkage="_ZNK4Data12TypedVariantcvPKcEv"),
            member("method", "operator const char *<const char>", "operator const char *();",
                   type="const char *", linkage="_ZN4Data12TypedVariantcvPT_IKcEEv", rva=0x2c729e0)))
        self.assertIn("operator const char *() const;", body)
        self.assertIn("// XP2 declaration 0x2c729e0\n    template<class MethodT0>\n    operator MethodT0 *();", body)
        self.assertNotIn("operator const char *();", body)

    def test_event_pool_destructor_can_be_instantiated(self):
        destructor = member("method", "~KeyedBlockContainer", "~KeyedBlockContainer();", artificial=True)
        body = self.draw(record("GameCore::Cache::KeyedBlockContainer", destructor))
        self.assertEqual(body.count("~KeyedBlockContainer();"), 1)
        self.assertIn("public:\n    ~KeyedBlockContainer();", body)
        self.assertNotIn("~KeyedBlockContainer", self.draw(record("Other::KeyedBlockContainer", destructor)))

    def test_rock_band_implicit_constructor_initializes_reflection_state(self):
        name = "GameCore::UnitRockBand::Reflection::Variants1"
        fields = [("int", "m_iRockBandLevel", "1"), ("int", "m_iAlbumSales", "0"),
                  ("bool", "m_bMaxLevel", "false"), ("bool", "m_bMaxPromotions", "false")]
        body = self.draw(record(name, member("method", "Variants1", "Variants1();", artificial=True),
                                *(member("field", n, f"{t} {n};") for t, n, _ in fields)))
        self.assertNotIn("Variants1();", body)
        for t, n, default in fields:
            self.assertIn(f"{t} {n} = {default};", body)

    def test_stateless_requirement_factories_are_value_initialized(self):
        for name in ("RequirementFactory", "RequirementSetFactory"):
            ctor = member("method", name, name + "();", rva=0x244cd90)
            header = self.draw(record("GameEffects::Factories::" + name, ctor))
            self.assertIn("// XP2 declaration 0x244cd90", header)
            self.assertIn(name + "() = default;", header)
            self.assertNotIn("= default;", self.draw(record("Other::" + name, ctor)))

    def test_weak_ai_interface_destructors_are_defaulted_in_class(self):
        for name, rvas in (("IDiplomatic", (0x206fa90, 0x206faa0)),
                           ("IReligious", (0x217a5f0, 0x217a600))):
            dtor = member("method", "~" + name, f"virtual ~{name}();", rvas=rvas)
            text = self.draw(record("GameCore::AI::" + name, dtor))
            self.assertIn(f"virtual ~{name}() = default;", text)
            for address in rvas:
                self.assertIn(f"// XP2 declaration {address:#x}", text)
        dtor = member("method", "~PlayerComponent", "virtual ~PlayerComponent();", rva=0x2824750)
        self.assertNotIn("= default;", self.draw(record("GameCore::AI::PlayerComponent", dtor)))

    def test_trivial_destructors_preserve_addressed_definitions(self):
        for owner in ("GameEffects::TextProvider", "GameEffects::MetaDataProvider",
                      "GameEffects::DatabaseUtility", "GameEffects::ModifierFlags",
                      "GameCore::Cache::AI::Diplomatic"):
            name = owner.split("::")[-1]
            destructor = member("method", "~" + name, f"~{name}();")
            self.assertIn(f"~{name}() = default;", self.draw(record(owner, destructor)))
            addressed = dict(destructor, rva=0x1234)
            self.assertIn(f"// XP2 declaration 0x1234\n    ~{name}();",
                          self.draw(record(owner, addressed)))
            self.assertNotIn("= default;", self.draw(record("Other::" + name, destructor)))

    def test_effect_dispatch_uses_create_witness_and_excludes_bases(self):
        def effect(name, *bases):
            return record("GameEffects::Effects::" + name,
                          bases=[dict(name=b["name"], decl="public " + b["name"]) for b in bases])

        def factory(product, address):
            return record("GameEffects::Factories::EffectFactory<" + product["name"] + ">",
                          member("method", "Create", "void Create();", rva=address))

        base = effect("DiplomacySimpleEffect")
        leaf = effect("DiplomacyAgendaBullMoose", base)
        inherited = effect("ExploreEntireMap")
        indirect = effect("GrantRouteInRadius")
        unknown = effect("Unknown")
        products = [base, leaf, inherited, indirect, unknown]
        raw = [factory(base, 0x24df5d0), factory(leaf, 0x24d35f0), factory(inherited, 0x24e1150),
               factory(indirect, 0x261f770), factory(unknown, 1)]
        groups = {0x24df5d0: "F24", 0x24d35f0: "F24", 0x24e1150: "F20", 0x261f770: "F25"}
        infer_factory_leaves(raw, products, groups, self.problems)
        self.assertIn("class DiplomacyAgendaBullMoose final : public", self.draw(leaf))
        self.assertIn("class ExploreEntireMap final {", self.draw(inherited))
        for product in (base, indirect, unknown):
            self.assertNotIn("final", self.draw(product))
        self.assertIn("0x24d35f0", self.problems[0]["witness"])

    def test_final_products_require_their_own_factory_group(self):
        for family, product, address, group in (
                ("CollectionFactory", "Collections::Owner", 0x243e1c0, "F07"),
                ("RequirementFactory", "Requirements::AlwaysMet", 0x2450290, "F30"),
                ("RequirementSetFactory", "RequirementSets::TestAll", 0x244d070, "F41")):
            leaf = record("GameEffects::" + product)
            factory = record(f"GameEffects::Factories::{family}<{leaf['name']}>",
                             member("method", "Create", "void Create();", rva=address))
            infer_factory_leaves([factory], [leaf], {address: "F20"}, self.problems)
            self.assertNotIn("final", self.draw(leaf))
            infer_factory_leaves([factory], [leaf], {address: group}, self.problems)
            self.assertIn(" final {", self.draw(leaf))

    def test_only_diplomacy_initializer_is_final_on_effect_bases(self):
        decl = "virtual bool Initialize(const GameEffects::EffectParameters & parameters);"
        initialize = member("method", "Initialize", decl, rva=0x2365ee0)
        base = self.draw(record("GameEffects::Effects::DiplomacyBaseEffect", initialize))
        self.assertIn("class DiplomacyBaseEffect {", base)
        self.assertIn("parameters) final;", base)
        self.assertNotIn("final", self.draw(record("GameEffects::Effects::BaseEffect", initialize)))

    def test_final_requirement_accessors_preserve_interface_dispatch(self):
        getters = [member("method", name, f"virtual const Ref & {name}() const;", rva=rva)
                   for name, rva in (("GetContext", 0x233ad90), ("GetSubject", 0x2339b70))]
        base = self.draw(record("GameEffects::Requirements::SimpleRequirement", *getters))
        self.assertEqual(base.count("() const final;"), 2)
        getters = [member("method", name, f"virtual const Ref & {name}() const;", rva=rva)
                   for name, rva in (("GetContext", 0x233a5f0), ("GetSubject", 0x233a600))]
        const = self.draw(record("GameEffects::Requirements::ConstRequirement", *getters))
        self.assertEqual(const.count("() const final;"), 2)
        self.assertNotIn("final;", self.draw(record("GameEffects::IRequirement", *getters)))

    def test_access_virtual_order_and_artificials(self):
        root = record("A::B",
                      member("field", "_vptr$B", "int (** _vptr$B)();", artificial=True),
                      member("method", "~B", "virtual ~B();", artificial=True, rva=12),
                      member("method", "F", "virtual int F() const = 0;", rvas=[15, 20], rva=15),
                      member("field", "n", "int n[3];", "private"),
                      member("field", "b", "bool b : 1;", "protected"),
                      member("method", "F", "virtual int F(int (*fn)());"),
                      bases=[{"decl": "public virtual A::I"}])
        self.assertEqual(self.draw(root), """class B : public virtual A::I {
    int n[3];
protected:
    bool b : 1;
public:
    // XP2 declaration 0xf
    // XP2 declaration 0x14
    virtual int F() const = 0;
    virtual int F(int (*fn)());
};""")
        self.assertFalse(self.problems)

    def test_build_improvement_uses_yield_contributions(self):
        yields = record("GameCore::Map::Improvement::Yields",
                        member("typedef", "YieldContributionsList", "using YieldContributionsList = List;", "private"),
                        member("typedef", "PlotIndexArray", "using PlotIndexArray = Array;", "private"))
        infer_access([yields], self.problems)
        self.assertIn("public:\n    using YieldContributionsList = List;\nprivate:", self.draw(yields))
        self.assertIn("0x2d972f0", self.problems[0]["witness"])

    def test_grid_data_alias(self):
        grid = record("Hex::DynamicHexGrid",
                      member("typedef", "DATA_T", "using DATA_T = typename G::DATA_T;", "private"),
                      member("field", "m_nAllocated", "int m_nAllocated;", "private"))
        infer_access([grid], self.problems)
        self.assertIn("public:\n    using DATA_T = typename G::DATA_T;\nprivate:", self.draw(grid))
        self.assertEqual(self.problems[0]["witness"], "Hex::InitializeHexGridData")

    def test_nested_and_anonymous(self):
        root = record("A::B",
                      member("nested", "C", "struct C;", qualified="A::B::C"),
                      member("field", "", "union /* anonymous */;"),
                      member("nested", "", "union (anonymous);", qualified="A::B::(anonymous)"),
                      template_decl="template<class T>")
        child = record("A::B::C", member("typedef", "Alias", "using Alias = T;"), kind="struct")
        anon = record("A::B::(anonymous)", member("field", "v", "C v;"), kind="union")
        result = self.draw(root, child, anon)
        self.assertIn("template<class T>\nclass B {", result)
        self.assertIn("struct C {\n        using Alias = T;\n    };", result)
        self.assertIn("union {\n        C v;\n    };", result)
        self.assertNotIn("anonymous", result)
        self.assertFalse(self.problems)

    def test_unsigned_anonymous_enum(self):
        root = record("A", member("enum", "", "enum class  : uint { INVALID = -1, };"))
        self.assertIn("enum : uint { INVALID = static_cast<uint>(-1), };", self.draw(root))

    def test_missing_child_keeps_forward(self):
        root = record("A", member("nested", "B", "class B;", qualified="A::B"))
        self.assertIn("class B;", self.draw(root))
        self.assertEqual(self.problems, [{"name": "A", "reason": "missing nested definition A::B"}])

    def test_conversions_and_less_than(self):
        root = record("A",
                      member("method", "operator Box", "operator Box() const;", type="N::Box<int>"),
                      member("method", "operator<", "bool operator<(const A &) const;"))
        result = self.draw(root)
        self.assertIn("operator N::Box<int>() const;", result)
        self.assertIn("bool operator<(const A &) const;", result)
        self.assertFalse(self.problems)

    def test_infer_from_instances(self):
        root = record("A",
                      member("method", "F<int>", "int F<int>(int x, int y);", rva=1),
                      member("method", "F<B<X, Y> >", "B<X, Y> F<B<X, Y> >(B<X, Y> x, int y);", rva=2))
        result = self.draw(root)
        self.assertIn("template<class MethodT0>\n    MethodT0 F(MethodT0 x, int y);", result)
        self.assertEqual(result.count("XP2 declaration"), 2)
        self.assertFalse(self.problems)

    def test_lua_method_argument_positions(self):
        name = "BasicLuaMethod<int, int, int>"
        root = record("GameCore::Lua::MethodWrapper",
                      member("method", name, f"static int32 {name}(lua_State * L, "
                             "int (InstanceType::* func)(int, int) const);", line=44),
                      member("method", name, f"static int32 {name}(lua_State * L, "
                             "void (InstanceType::* func)(int, int, int));", line=94))
        result = self.draw(root)
        self.assertIn("MethodT0 (InstanceType::* func)(MethodT1, MethodT2) const", result)
        self.assertIn("void (InstanceType::* func)(MethodT0, MethodT1, MethodT2)", result)

    def test_vector_forwarding_pack(self):
        root = record("Types::Vector",
                      member("method", "emplace_back<int &>",
                             "unsigned int emplace_back<int &>(int & constructionParameters);", rva=1),
                      member("method", "emplace_back<int, bool &>", "unsigned int emplace_back<int, bool &>"
                             "(int && constructionParameters, bool & constructionParameters);", rva=2))
        result = self.draw(root)
        self.assertIn("template<class... MethodArgs>", result)
        self.assertIn("unsigned int emplace_back(MethodArgs &&... constructionParameters);", result)
        self.assertEqual(result.count("XP2 declaration"), 2)

    def test_template_ctor(self):
        root = record("A", member("method", "A<int>", "void A<int>(const Box<int> & other);"))
        self.assertIn("A(const Box<MethodT0> & other);", self.draw(root))
        self.assertIn("ambiguous", self.problems[0]["reason"])

    def test_inferred_access_requires_external_witness(self):
        root = record("A", member("typedef", "Index", "using Index = int;", "private"),
                      member("enum", "E", "enum E { V };", "private"),
                      member("field", "e", "A::E e;"))
        other = record("B", member("field", "i", "A<Box<int> >::Index i;"))
        infer_access([root, other], self.problems)
        self.assertEqual(root["members"][0]["access"], "public")
        self.assertEqual(root["members"][1]["access"], "private")
        self.assertEqual(self.problems[0]["original_access"], "private")
        self.assertEqual(self.problems[0]["witness"], "B")

    def test_inline_union_and_enum_order(self):
        key = "A::(anonymous union in Header.h:12)"
        root = record("A", member("field", "e", "A::E e;"),
                      member("enum", "E", "enum class E : bool { On = -1, };"),
                      member("field", "v", "A::union v;", type_name=key),
                      member("nested", "", "union (anonymous);", qualified=key))
        child = record(key, member("field", "i", "int i;"), kind="union")
        result = self.draw(root, child)
        self.assertIn("static_cast<bool>(-1)", result)
        self.assertLess(result.index("enum class E"), result.index("A::E e;"))
        self.assertEqual(result.count("union"), 1)
        self.assertIn("} v;", result)

    def test_operator_and_alias_templates(self):
        root = record("A",
                      member("method", "operator()<E>", "std::underlying_type<E>::type operator()<E>(E e);"),
                      member("method", "operator[]<int>", "B operator[]<int>(int x);"),
                      member("method", "operator=<int>", "A & operator=<int>(int x);"),
                      member("typedef", "Items<int>", "using Items<int> = Box<int>;"))
        result = self.draw(root)
        self.assertIn("typename std::underlying_type<MethodT0>::type operator()(MethodT0 e);", result)
        self.assertIn("A & operator=(MethodT0 x);", result)
        self.assertIn("B operator[](MethodT0 x);", result)
        self.assertIn("using Items = Box<MethodT0>;", result)

    def test_nested_family_and_partial_specialization(self):
        root = record("A", member("nested", "B<int>", "struct B<int>;", qualified="A::B<int>"))
        nested = record("A::B", kind="struct", template_decl="template<class R>",
                        template_forward="template<class> struct B;", template_suffix="<R()>")
        result = self.draw(root, nested)
        self.assertEqual(result.count("template<class> struct B;"), 1)
        self.assertIn("struct B<R()> {", result)
        self.assertFalse(self.problems)

    def test_handler_specialization_merges_rvas(self):
        root = record("GameCore::AI::Lists::Handler",
                      member("method", "Initialize<int>",
                             "void Initialize<int>(const GameCore::FixedPoint && defaultVal, int x);",
                             line=150, rva=1),
                      member("method", "Initialize<bool>",
                             "void Initialize<bool>(const T && defaultVal, bool x);", line=53, rva=2),
                      template_decl="template<class T>")
        result = self.draw(root)
        self.assertEqual(result.count("void Initialize("), 1)
        self.assertEqual(result.count("XP2 declaration"), 2)

    def test_parameter_pack(self):
        root = record("TrackedValue", member("method", "AddStep<int, float>",
                      "void AddStep<int, float>(const char * szDescription, int && args, float && args);",
                      params=[{"name": "szDescription"}, {"name": "args"}, {"name": "args"}]))
        result = self.draw(root)
        self.assertIn("template<class... MethodArgs>", result)
        self.assertIn("void AddStep(const char * szDescription, MethodArgs &&... args);", result)

    def test_get_as_and_integral_spellings(self):
        root = record("A", member("method", "GetAs<const char>", "const char * GetAs<const char>() const;"),
                      member("method", "GetAs<int>", "const int * GetAs<int>() const;"),
                      member("method", "Add<long>", "void Add<long>(long int value);"),
                      member("method", "Add<int>", "void Add<int>(int value);"))
        result = self.draw(root)
        self.assertIn("const MethodT0 * GetAs() const;", result)
        self.assertIn("void Add(MethodT0 value);", result)
        self.assertFalse(self.problems)

    def test_unresolved_templates_retain_evidence(self):
        root = record("A",
                      member("method", "F<int>", "void F<int>(double);"),
                      member("method", "F<char>", "int F<char>();"))
        result = self.draw(root)
        self.assertIn("void F<int>(double);", result)
        self.assertIn("int F<char>();", result)
        self.assertIn("unresolved", self.problems[0]["reason"])


if __name__ == "__main__":
    unittest.main()
