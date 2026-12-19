#include "../../headers/exports.h"
#include "../../headers/globals.h"

namespace recovered::base_encoding {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41e68320 (orig @ 0x41e68320)
// Ghidra L20865–20903
// UNSURE: Тип обязательного параметра определяется дескриптором.
auto requireParameter(auto& s) {
    if (s.lookup(s.name, 0x422499e8u, s.output)) return;
    s.missingParameter(s.component, s.name);
    s.raise(0x421d25f0u);
}

// FUN_41e683f0 (orig @ 0x41e683f0)
// Ghidra L8732–8810
// UNSURE: Выделены проверка параметров и вычисление размеров. Выделение буфера FUN_41e51350 и исключения библиотеки не воспроизведены.
struct EncoderSettings {
    uint32_t padding, bits, charsPerGroup;
};
EncoderSettings configureBaseEncoder(bool hasLookup, uint32_t bits, bool hasPaddingByte,
                                     uint8_t paddingByte, bool hasPad, bool pad) {
    if (!hasLookup) throw "missing EncodingLookupArray";
    if (bits < 1 || bits > 7) throw "invalid Log2Base";
    // Pad is the option at 0x42199084. Missing Pad defaults to enabled.
    uint32_t padding = hasPaddingByte && (!hasPad || pad) ? paddingByte : 0xffffffffu;
    unsigned width = 8;
    while (width % bits != 0) width += 8;
    return {padding, bits, width / bits};
}

// FUN_41e687a0 (orig @ 0x41e687a0)
// Ghidra L9289–9363
// UNSURE: Выделены проверка параметров и вычисление размеров. Выделение буфера FUN_41e51350 и исключения библиотеки не воспроизведены.
struct DecoderSettings {
    uint32_t bits, bytesPerGroup;
};
DecoderSettings configureBaseDecoder(bool hasLookup, uint32_t bits) {
    if (!hasLookup) throw "missing DecodingLookupArray";
    if (bits < 1 || bits > 7) throw "invalid Log2Base";
    unsigned width = bits;
    while (width % 8 != 0) width += bits;
    return {bits, width / 8};
}

// FUN_41e68ab0 (orig @ 0x41e68ab0)
// Ghidra L12085–12253
// UNSURE: Смена размера и очистка старых байтов свернуты в replaceBuffer. Условия обязательности полей см. в листинге.
auto configureGrouping(auto& s) {
    s.lookup("GroupSize");
    s.replaceBuffer("Separator");
    s.replaceBuffer("Terminator");
    s.clearTemporaries();
}

}

// VA -> name -> status
// 0x41e68320 -> requireParameter -> partial
// 0x41e683f0 -> configureBaseEncoder -> partial
// 0x41e687a0 -> configureBaseDecoder -> partial
// 0x41e68ab0 -> configureGrouping -> partial
