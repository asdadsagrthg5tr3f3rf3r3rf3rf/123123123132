// Standalone check of the JSON models. No image, symbols or network needed.
#include "json_callbacks.h"
#include <iostream>

int main() {
    using namespace recovered::json_document;
    const auto input=R"({"include":[1,2],"omit":"private"})";
    auto keep=[](uint32_t depth,Event e,const Node& value,const Document&) {
        if (depth==1 && e==Event::Key && value.bytes=="omit") return false;
        return e!=Event::Value || value.kind!=Kind::Unsigned || value.positive!=2;
    };
    auto plain=readDocument(input);
    auto result=readFiltered(input,keep);
    if (!plain.ok() || !result.ok()) return 1;
    if (plain.document.nodes[0].members.size()!=2) return 2;
    const auto& nodes=result.document.nodes;
    const auto& root=nodes.at(0);
    if (root.kind!=Kind::Object || root.members.size()!=1) return 3;
    const auto& member=root.members.links.at(root.members.links[0].left);
    if (member.key.bytes!="include") return 4;
    const auto& array=nodes.at(member.member);
    if (array.kind!=Kind::Array || array.elements.size()!=1) return 5;
    const auto& number=nodes.at(array.elements.front());
    if (number.kind!=Kind::Unsigned || number.positive!=1) return 6;
    auto error=readFiltered("[1,]",keep);
    if (error.errorCode!=101 || error.document.nodes[0].kind!=Kind::Discarded) return 7;
    std::cout << "JSON reader and filter passed\n";
}
