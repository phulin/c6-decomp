#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/modifiers.hpp"

#include <map>
#include <span>

namespace c6::movement { struct UnitDefinition; }
namespace c6::modifiers {

struct LexicalConversion {
    enum Type : Id { Null, Integer, Decimal, Text };
    static Type GetLexicalType(const std::string&);
    static bool Convert(const std::string&, float&);
    static Id ToQ8(float);
};

struct ArgumentFunction {
    static std::vector<ArgumentFunction*>& GetFunctions();
    static void Add(ArgumentFunction*);
    static void Remove(ArgumentFunction*);
    std::string name;
    bool dependent;
    std::function<bool(Id value_q8, const std::string& extra, const std::string& second_extra,
                       Id& result_q8, const Object&)> evaluate;

public:
    // XP2 declaration 0x2325c10
    static void Construct();
    // XP2 declaration 0x2325cd0
    // XP2 declaration 0x233df80
    void Destruct();
};

class ArgumentProcessor {
public:
    ArgumentProcessor(const ModifierArguments&, const Object&);
    ArgumentProcessor(const Definition&, const Object&);
    ArgumentProcessor(const requirements::Parameters&,
                      const std::function<Object(const requirements::Object&)>& resolve);
    std::span<const ArgumentFunction> functions{};

    // Definition names in native collection index order.
    Id GetFeatureIndex(std::string_view, std::span<const std::string>, Id fallback) const;
    Id GetCivicIndex(std::string_view, std::span<const std::string>, Id fallback) const;
    Id GetYieldIndex(std::string_view, std::span<const std::string>, Id fallback) const;
    Id GetImprovementIndex(std::string_view, std::span<const std::string>, Id fallback) const;
    const ArgumentDefinition* FindArgument(std::string_view) const;
    bool GetArgumentDependencies(std::string_view, bool&) const;
    static bool Parse(const std::string&, bool&);
    static bool Parse(const std::string&, Id&);
    Id ProcessNumeric(const std::string& type, Id value_q8, const std::string& extra,
                      const std::string& second_extra) const;
    bool TryGetValue(std::string_view, bool&) const;
    bool TryGetValue(std::string_view, Id&) const;
    bool TryGetValue(std::string_view, std::string&) const;
    Id GetDefinitionIndex(std::string_view, const std::map<Id, movement::UnitDefinition>&, Id fallback) const;
    bool GetBooleanValue(std::string_view, bool fallback) const;
    Id GetNumericValue(std::string_view, Id fallback_q8) const;
    std::string GetStringValue(std::string_view, const std::string& fallback) const;
    std::string GetStringValue(std::string_view, const char* fallback) const;
    static void Trim(std::string&);
    static void Tokenize(const std::string&, std::vector<std::string>&);
    bool* GetBooleanValues(std::string_view, std::array<bool, 32>&) const;
    Id* GetNumericValues(std::string_view, std::array<Id, 32>&) const;
    std::string* GetStringValues(std::string_view, std::array<std::string, 32>&) const;

private:
    template<class Predicate>
    const ArgumentFunction* FindFunction(Predicate matches) const {
        for (const auto& fn : functions) if (matches(fn)) return &fn;
        for (const auto* fn : ArgumentFunction::GetFunctions()) if (fn && matches(*fn)) return fn;
        return nullptr;
    }
    const ModifierArguments& arguments_;
    Object owner_;

public:
    // XP2 declaration 0x20dd310
    // XP2 declaration 0x20e0c60
    void Destruct();
    // XP2 declaration 0x20dd760
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>">) const;
    // XP2 declaration 0x20dda00
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>">) const;
    // XP2 declaration 0x20de040
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>">) const;
    // XP2 declaration 0x20de200
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>">) const;
    // XP2 declaration 0x20de4a0
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>">) const;
    // XP2 declaration 0x20de760
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>">) const;
    // XP2 declaration 0x20deff0
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>">) const;
    // XP2 declaration 0x20df220
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>">) const;
    // XP2 declaration 0x20df410
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>">) const;
    // XP2 declaration 0x20df860
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>">) const;
    // XP2 declaration 0x20dfa60
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>">) const;
    // XP2 declaration 0x20e09b0
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>">) const;
    // XP2 declaration 0x241f7b0
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>">) const;
    // XP2 declaration 0x241fb30
    // DWARF: std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> & definitions, GameEffects::ArgumentProcessor::ArgumentIndexList & values) const;
    ::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>">) const;
    // XP2 declaration 0x241fca0
    // DWARF: std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> & definitions, GameEffects::ArgumentProcessor::ArgumentIndexList & values) const;
    ::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>">) const;
    // XP2 declaration 0x2420120
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>">) const;
    // XP2 declaration 0x24205b0
    // DWARF: std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> & definitions, GameEffects::ArgumentProcessor::ArgumentIndexList & values) const;
    ::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>">) const;
    // XP2 declaration 0x2420990
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>">) const;
    // XP2 declaration 0x2420ac0
    // DWARF: std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & definitions, GameEffects::ArgumentProcessor::ArgumentIndexList & values) const;
    ::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>">) const;
    // XP2 declaration 0x2421c80
    // DWARF: std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> & definitions, GameEffects::ArgumentProcessor::ArgumentIndexList & values) const;
    ::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>">) const;
    // XP2 declaration 0x2422df0
    // DWARF: std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> & definitions, GameEffects::ArgumentProcessor::ArgumentIndexList & values) const;
    ::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>">) const;
    // XP2 declaration 0x2423fd0
    // DWARF: std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & definitions, GameEffects::ArgumentProcessor::ArgumentIndexList & values) const;
    ::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>">) const;
    // XP2 declaration 0x2425220
    // DWARF: uint64_t GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> & definitions, uint64_t default_value) const;
    uint64_t GetDefinitionHash(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>"> & definitions, uint64_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>">) const;
    // XP2 declaration 0x24255e0
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>">) const;
    // XP2 declaration 0x2425740
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>">) const;
    // XP2 declaration 0x2426380
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>">) const;
    // XP2 declaration 0x2426630
    // DWARF: uint64_t GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & definitions, uint64_t default_value) const;
    uint64_t GetDefinitionHash(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>"> & definitions, uint64_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>">) const;
    // XP2 declaration 0x2426740
    // DWARF: uint64_t GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader> & definitions, uint64_t default_value) const;
    uint64_t GetDefinitionHash(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>"> & definitions, uint64_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>">) const;
    // XP2 declaration 0x2426f40
    // DWARF: std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> & definitions, GameEffects::ArgumentProcessor::ArgumentIndexList & values) const;
    ::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>">) const;
    // XP2 declaration 0x2427160
    // DWARF: uint64_t GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass> & definitions, uint64_t default_value) const;
    uint64_t GetDefinitionHash(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>"> & definitions, uint64_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>">) const;
    // XP2 declaration 0x2427970
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>">) const;
    // XP2 declaration 0x2428190
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>">) const;
    // XP2 declaration 0x24299d0
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>">) const;
    // XP2 declaration 0x242a170
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>">) const;
    // XP2 declaration 0x242aee0
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>">) const;
    // XP2 declaration 0x242b0e0
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>">) const;
    // XP2 declaration 0x242b740
    // DWARF: uint64_t GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> & definitions, uint64_t default_value) const;
    uint64_t GetDefinitionHash(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>"> & definitions, uint64_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>">) const;
    // XP2 declaration 0x242b8e0
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>">) const;
    // XP2 declaration 0x242b9d0
    // DWARF: std::__1::array<unsigned int, 32>::iterator GetDefinitionIndices<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot> & definitions, GameEffects::ArgumentProcessor::ArgumentIndexList & values) const;
    ::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>">) const;
    // XP2 declaration 0x242bc10
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>">) const;
    // XP2 declaration 0x242c090
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>">) const;
    // XP2 declaration 0x242c370
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>">) const;
    // XP2 declaration 0x242c5c0
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>">) const;
    // XP2 declaration 0x242c740
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>">) const;
    // XP2 declaration 0x242d0d0
    // DWARF: uint64_t GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & definitions, uint64_t default_value) const;
    uint64_t GetDefinitionHash(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>"> & definitions, uint64_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>">) const;
    // XP2 declaration 0x242d4d0
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>">) const;
    // XP2 declaration 0x242d740
    // DWARF: uint64_t GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance> & definitions, uint64_t default_value) const;
    uint64_t GetDefinitionHash(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>"> & definitions, uint64_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>">) const;
};

} // namespace c6::modifiers
