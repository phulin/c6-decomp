#include "GameCore/Tag/Repository.hpp"

#include <algorithm>

namespace GameCore::Tag {

// Linux XP2 RVA 0x290dfa0
Repository::~Repository() = default;

// Linux XP2 RVA 0x2d52630
Repository Repository::Construct(std::span<const TypeRow> types,
    std::span<const std::string> vocabularies, std::span<const TagRow> tags, std::span<const Link> links) {
    Repository result;
    result.type_names.reserve(types.size());
    result.type_details.reserve(types.size());
    result.hash_types.reserve(types.size());
    for (const auto& row : types) {
        result.hash_types.emplace_back(row.hash, static_cast<Id>(result.type_names.size()));
        result.type_names.push_back(row.name);
        result.type_details.push_back({row.hash, row.kind});
    }
    std::ranges::sort(result.hash_types);
    result.vocabularies.assign(vocabularies.begin(), vocabularies.end());
    for (const auto& row : tags) {
        if (!row.name || !row.vocabulary) continue;
        const auto range = std::ranges::equal_range(vocabularies, row.vocabulary);
        if (range.empty()) continue;
        result.tag_names.emplace_back(row.name);
        result.tag_vocabularies.push_back(static_cast<Id>(range.begin() - vocabularies.begin()));
    }
    result.type_tags.reserve(links.size());
    result.tag_types.reserve(links.size());
    for (const auto& row : links) {
        if (!row.type || !row.tag) continue;
        Id type, tag;
        if (!result.GetTypeIndex(row.type, type) || !result.GetTagIndex(row.tag, tag)) continue;
        result.type_tags.emplace_back(type, tag);
        result.tag_types.emplace_back(tag, type);
    }
    std::ranges::sort(result.type_tags);
    std::ranges::sort(result.tag_types);
    return result;
}

// Linux XP2 RVA 0x2d52d40
bool Repository::GetTypeIndex(const char* name, Id& index) const {
    const auto first = std::lower_bound(type_names.begin(), type_names.end(), name,
        // Linux XP2 RVA 0x2d53960
        [](const std::string& row, const char* key) { return row < key; });
    const auto last = std::upper_bound(first, type_names.end(), name,
        // Linux XP2 RVA 0x2d53a00
        [](const char* key, const std::string& row) { return key < row; });
    if (first == last) return false;
    index = static_cast<Id>(first - type_names.begin());
    return true;
}

// Linux XP2 RVA 0x2d52da0
bool Repository::GetTagIndex(const char* name, Id& index) const {
    const auto range = std::ranges::equal_range(tag_names, name);
    if (range.empty()) return false;
    index = static_cast<Id>(range.begin() - tag_names.begin());
    return true;
}

// Linux XP2 RVA 0x2d52f70
bool Repository::GetTagLookupId(const char* name, Id& index) const {
    return GetTagIndex(name, index);
}

// Linux XP2 RVA 0x2d531d0
bool Repository::GetTypeIndex(Id hash, Id& index) const {
    const auto first = std::lower_bound(hash_types.begin(), hash_types.end(), hash,
        // Linux XP2 RVA 0x2d53a90
        [](const Pair& row, const Id& key) { return row.first < key; });
    const auto last = std::upper_bound(first, hash_types.end(), hash,
        // Linux XP2 RVA 0x2d53b20
        [](const Id& key, const Pair& row) { return key < row.first; });
    if (first == last) return false;
    index = first->second;
    return true;
}

// Linux XP2 RVA 0x2d53230
std::span<const Repository::Pair> Repository::GetTypeTagRange(Id index) const {
    const auto first = std::lower_bound(type_tags.begin(), type_tags.end(), index,
        // Linux XP2 RVA 0x2d53ba0
        [](const Pair& row, const Id& key) { return row.first < key; });
    const auto last = std::upper_bound(first, type_tags.end(), index,
        // Linux XP2 RVA 0x2d53c30
        [](const Id& key, const Pair& row) { return key < row.first; });
    return {first, last};
}

// Linux XP2 RVA 0x2d52ec0
std::span<const Repository::Pair> Repository::GetTagTypeRange(Id tag) const {
    const auto first = std::lower_bound(tag_types.begin(), tag_types.end(), tag,
        // Linux XP2 RVA 0x2d53cb0
        [](const Pair& row, const Id& key) { return row.first < key; });
    const auto last = std::upper_bound(first, tag_types.end(), tag,
        // Linux XP2 RVA 0x2d53d40
        [](const Id& key, const Pair& row) { return key < row.first; });
    return {first, last};
}

// Linux XP2 RVA 0x2d52e00
std::vector<Repository::Id> Repository::GetTaggedTypes(Id tag) const {
    const auto range = GetTagTypeRange(tag);
    std::vector<Id> hashes;
    hashes.reserve(range.size());
    for (const auto& link : range) hashes.push_back(type_details[link.second].hash);
    return hashes;
}

// Linux XP2 RVA 0x2d52f10
std::vector<Repository::Id> Repository::GetTaggedTypes(const char* tag) const {
    Id index = 0;
    if (!GetTagLookupId(tag, index)) return {};
    return GetTaggedTypes(index);
}

// Linux XP2 RVA 0x2d52f80
std::vector<Repository::Id> Repository::GetTaggedTypesByKind(Id tag, const char* kind) const {
    const auto range = GetTagTypeRange(tag);
    std::vector<Id> hashes;
    hashes.reserve(range.size());
    for (const auto& link : range) {
        const auto& type = type_details[link.second];
        if (type.kind == kind) hashes.push_back(type.hash);
    }
    return hashes;
}

// Linux XP2 RVA 0x2d530b0
std::vector<Repository::Id> Repository::GetTaggedTypesByKind(const char* tag, const char* kind) const {
    Id index = 0;
    if (!GetTagLookupId(tag, index)) return {};
    return GetTaggedTypesByKind(index, kind);
}

} // namespace GameCore::Tag

namespace Simulation {

namespace {
std::vector<GameCore::Tag::Repository::Id> TagIds(std::span<const GameCore::Tag::Repository::Pair> links) {
    std::vector<GameCore::Tag::Repository::Id> tags;
    tags.reserve(links.size());
    for (const auto& link : links) tags.push_back(link.second);
    return tags;
}
} // namespace

}

namespace GameCore::Tag {

// Linux XP2 RVA 0x2d53110
std::vector<Repository::Id> Repository::GetTypeTags(Id hash) const {
    Id index;
    if (!GetTypeIndex(hash, index)) return {};
    return Simulation::TagIds(GetTypeTagRange(index));
}

// Linux XP2 RVA 0x2d53280
std::vector<Repository::Id> Repository::GetTypeTags(const char* type) const {
    Id index = 0;
    if (!GetTypeIndex(type, index)) return {};
    return Simulation::TagIds(GetTypeTagRange(index));
}

// Linux XP2 RVA 0x2d53350
const char* Repository::GetTagName(Id tag) const {
    return tag < tag_names.size() ? tag_names[tag].c_str() : nullptr;
}

// Linux XP2 RVA 0x2d53560
std::vector<Repository::Id> Repository::GetVocabularyTags(const char* vocabulary) const {
    const auto range = std::ranges::equal_range(vocabularies, vocabulary);
    if (range.empty()) return {};
    const auto index = static_cast<Id>(range.begin() - vocabularies.begin());
    if (index == UINT32_MAX) return {};
    std::vector<Id> tags;
    tags.reserve(std::ranges::count(tag_vocabularies, index));
    for (std::size_t tag = 0; tag < tag_vocabularies.size(); ++tag) {
        if (tag_vocabularies[tag] == index) tags.push_back(static_cast<Id>(tag));
    }
    return tags;
}

// Linux XP2 RVA 0x2d53670
const char* Repository::GetTagVocabulary(Id tag) const {
    if (tag >= tag_names.size() || tag >= tag_vocabularies.size()) return nullptr;
    const Id index = tag_vocabularies[tag];
    return index == UINT32_MAX ? nullptr : vocabularies[index].c_str();
}

// Linux XP2 RVA 0x2d536f0
const char* Repository::GetTagVocabulary(const char* tag) const {
    Id index = 0;
    if (!GetTagLookupId(tag, index)) return nullptr;
    return GetTagVocabulary(index);
}

// Linux XP2 RVA 0x2d53390
bool Repository::HasTag(Id hash, Id tag) const {
    Id type;
    if (!GetTypeIndex(hash, type)) return false;
    const auto range = GetTypeTagRange(type);
    return std::ranges::find(range, tag, &Pair::second) != range.end();
}

// Linux XP2 RVA 0x2d533e0
bool Repository::HasTag(Id hash, const char* tag) const {
    Id index = 0;
    return GetTagLookupId(tag, index) && HasTag(hash, index);
}

// Linux XP2 RVA 0x2d53420
bool Repository::HasTag(Id hash, const std::string& tag) const {
    Id index = 0;
    return GetTagLookupId(tag.c_str(), index) && HasTag(hash, index);
}

// Linux XP2 RVA 0x2d53470
bool Repository::HasTag(const char* type, Id tag) const {
    Id index;
    if (!GetTypeIndex(type, index)) return false;
    const auto range = GetTypeTagRange(index);
    return std::ranges::find(range, tag, &Pair::second) != range.end();
}

// Linux XP2 RVA 0x2d534c0
bool Repository::HasTag(const char* type, const char* tag) const {
    Id index = 0;
    return GetTagLookupId(tag, index) && HasTag(type, index);
}

// Linux XP2 RVA 0x2d53510
bool Repository::HasTag(const char* type, const std::string& tag) const {
    Id index = 0;
    return GetTagLookupId(tag.c_str(), index) && HasTag(type, index);
}

} // namespace GameCore::Tag
