#pragma once

#include <cstdint>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace GameCore::Tag {

// Loaded repository views. Name and hash lookups both return a type table index.
// Each table is ordered by its first key, independently of unit collection order.
struct Repository {
    using Id = std::uint32_t;
    using Pair = std::pair<Id, Id>;
    struct TypeDetails { Id hash; std::string kind; };
    std::vector<std::string> type_names{}, tag_names{};
    std::vector<Pair> hash_types{}, type_tags{};
    std::vector<TypeDetails> type_details{};
    std::vector<std::string> vocabularies{};
    std::vector<Id> tag_vocabularies{};
    std::vector<Pair> tag_types{};

    // Ordered results of the Types join, Vocabularies, Tags and TypeTags queries.
    struct TypeRow { std::string name; Id hash; std::string kind; };
    struct TagRow { const char* name; const char* vocabulary; };
    struct Link { const char* type; const char* tag; };
    [[nodiscard]] static Repository Construct(std::span<const TypeRow>,
        std::span<const std::string>, std::span<const TagRow>, std::span<const Link>);

    bool GetTypeIndex(const char* name, Id& index) const;
    bool GetTypeIndex(Id hash, Id& index) const;
    bool GetTagIndex(const char* name, Id& index) const;
    bool GetTagLookupId(const char* name, Id& index) const;
    [[nodiscard]] std::span<const Pair> GetTypeTagRange(Id index) const;
    [[nodiscard]] std::span<const Pair> GetTagTypeRange(Id tag) const;
    [[nodiscard]] std::vector<Id> GetTaggedTypes(Id tag) const;
    [[nodiscard]] std::vector<Id> GetTaggedTypes(const char* tag) const;
    [[nodiscard]] std::vector<Id> GetTaggedTypesByKind(Id tag, const char* kind) const;
    [[nodiscard]] std::vector<Id> GetTaggedTypesByKind(const char* tag, const char* kind) const;
    [[nodiscard]] std::vector<Id> GetTypeTags(Id hash) const;
    [[nodiscard]] std::vector<Id> GetTypeTags(const char* type) const;
    [[nodiscard]] const char* GetTagName(Id tag) const;
    [[nodiscard]] std::vector<Id> GetVocabularyTags(const char* vocabulary) const;
    [[nodiscard]] const char* GetTagVocabulary(Id tag) const;
    [[nodiscard]] const char* GetTagVocabulary(const char* tag) const;
    [[nodiscard]] bool HasTag(Id hash, Id tag) const;
    [[nodiscard]] bool HasTag(Id hash, const char* tag) const;
    [[nodiscard]] bool HasTag(Id hash, const std::string& tag) const;
    [[nodiscard]] bool HasTag(const char* type, Id tag) const;
    [[nodiscard]] bool HasTag(const char* type, const char* tag) const;
    [[nodiscard]] bool HasTag(const char* type, const std::string& tag) const;

public:
    // XP2 declaration 0x290dfa0
    void Destruct();
};

} // namespace GameCore::Tag
