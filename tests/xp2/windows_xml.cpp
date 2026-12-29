// Small Windows executable for the XML tree. Compile the implementation
// here to exercise the private RapidXML types without linking the game.
#include "Host/Windows/XML/Document.cpp"
#include <cstdio>

#include "Host/Windows/XML/Traverser.cpp"
#include "CivTech/Libs/Platform/Common/Platform_MemoryBuffer.parts/MemoryBuffer.cpp"
#include "Reconstruction/src/Platform/String.cpp"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/Allocator.cpp"
#include "Reconstruction/src/String/Details/BasicStringHeader.cpp"

namespace String {
template BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::~BasicT();
} // namespace String

int main() {
    XML::Document doc;
    XML::Element e;
    XML::Attribute a;
    XML::Traverser t;
    if (doc.GetRootElement(e) || e.GetFirstAttribute(a) || t.GetFirstChild(e)) return 1;
    rapidxml::xml_document<char> tree;
    rapidxml::xml_node<char> first(rapidxml::node_element), second(rapidxml::node_element);
    tree.first = &first;
    first.parent = second.parent = &tree;
    first.next = &second;
    second.next = nullptr;
    first.name = tree.allocate_string("foo", 0);
    first.name_size = 3;
    second.name = tree.allocate_string("food", 0);
    second.name_size = 4;
    if (CountNodes(&tree, 1) != 2 || CountNodes(&tree, 0)) return 2;
    if (rapidxml::find_named(tree.first, "food", 0) != &second) return 3;
    if (rapidxml::find_named(tree.first, "food", 3) != &first) return 4;
    if (rapidxml::find_named(tree.first, "FOO", 0)) return 5;
    tree.allocate_string(nullptr, 65536);
    tree.clear();
    if (first.parent || second.parent || tree.first) return 6;
    auto p = tree.allocate_string(nullptr, 131072);
    std::memset(p, 'Z', 131072);
    tree.clear();
    if (std::strcmp(tree.allocate_string("again",0), "again")) return 7;
    std::puts("XML lifetime, traversal, exact and prefix lookup, clearing and pool reuse passed");

    if (doc.Parse(nullptr)) return 8;
    char bad[] = "missing opening bracket";
    if (doc.Parse(bad)) return 9;
    char input[] = "\xef\xbb\xbf<?xml version='1.0'?><!DOCTYPE root [<!ELEMENT root ANY>]>"
                   "<root a='42' b=\"true\"><item>  a &amp; b &#x3c; &#62;  </item>"
                   "<!--note--><other/><![CDATA[raw]]></root>";
    for (int options = 0; options != 4; ++options) {
        char text[sizeof(input)];
        std::memcpy(text, input, sizeof(text));
        if (!doc.Parse(text, options) || !doc.GetRootElement(e)) return 10;
        if (e.GetChildCount(1) != 2 + (options & 1) + ((options & 2) != 0)) return 11;
        int number = 0;
        bool flag = false;
        if (e.GetAttributeCount() != 2 || !e.GetFirstAttribute(a, "a", 0)) return 12;
        if (!a.GetVal(number) || number != 42 || !a.GetNextAttribute(a)) return 13;
        if (!a.GetVal(flag) || !flag) return 14;
        if (!e.GetFirstChild(t, "item", 0)) return 15;
        const char* val;
        size_t len;
        if (!t.GetValA(val,len) || len != 9 || std::memcmp(val,"a & b < >",len)) return 16;
        if (!t.GetNextSibling(t,"other",0)) return 17;
    }
    char plain[] = "<root><child name='A&amp;B'>&#x1f331;</child></root>";
    if (!doc.Parse(plain) || !doc.GetRootElement(e) || !e.GetFirstChild(t)) return 18;
    const char* value;
    size_t length;
    if (t.GetValA(value,length) || !t.GetFirstAttribute(a) || !a.GetValA(value,length)) return 19;
    if (length != 3 || std::memcmp(value,"A&B",3)) return 20;
    std::puts("XML flags, attributes, entities, comments, CDATA and UTF-8 passed");
}
