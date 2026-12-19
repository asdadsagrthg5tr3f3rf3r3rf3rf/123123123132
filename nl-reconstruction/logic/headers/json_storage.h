#pragma once
#include "types.h"
#include <algorithm>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace recovered::json_document {
using Id = size_t;

// The 24-byte x86 string is represented by its active bytes and guest capacity.
// Host pointers and storage never stand in for guest addresses.
struct StoredString {
    std::string bytes;
    uint32_t limit=15;
};
[[noreturn]] void stringTooLong();
[[noreturn]] void treeTooLong();
StoredString copyStoredString(std::string_view input);
StoredString makeCString(const char* input);
StoredString allocateCString(const char* input);

struct Link {
    Id left=0, parent=0, right=0;
    bool black=false;
    StoredString key;
    Id member=0;
};
struct PendingLink {
    Link value;
    bool owned=false;
    void releasePending();
};
PendingLink makePending(std::string_view key,Id member);

// Model indices replace 32-bit links. Slot zero is the black sentinel.
// Its left/parent/right links cache the minimum, root and maximum.
struct Tree {
    std::vector<Link> links;
    size_t detached=0;
    size_t size() const { return links.empty() ? 0 : links.size()-1-detached; }
    Id successor(Id at) const {
        if (links.at(at).right) {
            at=links[at].right;
            while (links[at].left) at=links[at].left;
            return at;
        }
        Id p=links[at].parent;
        while (p && links[p].right==at) {
            at=p;
            p=links[at].parent;
        }
        return p;
    }
    Id unlinkMember(Id at);
    Id eraseMember(Id at);
    struct Search { Id parent, equal; bool left; };
    void initialize() {
        detached=0;
        links.clear();
        links.emplace_back().black=true;
    }
    Search locate(std::string_view key) const {
        Id parent=0, node=links[0].parent, bound=0;
        bool left=false;
        while (node) {
            parent=node;
            left=links[node].key.bytes.compare(key)>=0;
            if (left) { bound=node; node=links[node].left; }
            else node=links[node].right;
        }
        Id equal=bound && links[bound].key.bytes==key ? bound : 0;
        return {parent,equal,left};
    }
    Id linkAndBalance(Id parent,bool left,Link entry);
    // Iteration is a model convenience. The original routines store links.
    std::vector<Id> ordered() const {
        std::vector<Id> pending,result;
        if (links.empty()) return result;
        Id node=links[0].parent;
        while (node || !pending.empty()) {
            while (node) { pending.push_back(node); node=links[node].left; }
            node=pending.back();
            pending.pop_back();
            result.push_back(node);
            node=links[node].right;
        }
        return result;
    }
};

inline uint32_t growCapacity(uint32_t oldSize,uint32_t needed,uint32_t maximum) {
    if (needed>maximum) throw std::length_error("capacity");
    const auto half=oldSize/2;
    return oldSize>maximum-half ? maximum : std::max(needed,oldSize+half);
}
}
