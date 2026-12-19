#include "../../headers/exports.h"
#include "../../headers/globals.h"

namespace recovered::crypto_parameters {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_4158e900 (orig @ 0x4158e900)
// Ghidra L15213–15239
// UNSURE: Текст исключения сокращён. configured соответствует полю +0x14.
auto checkFeedbackSize(int requested, int configured) {
    if (requested != 0 && requested != configured)
        throw "invalid feedback size";
}

// FUN_41e50eb0 (orig @ 0x41e50eb0)
// Ghidra L17065–17094
// UNSURE: Аргументы TypeInfo названы условно.
auto checkParameterType(auto& s) {
    if (s.compareTypeInfo(s.expected+4, s.actual+4) == 0) return;
    s.FUN_4131bff0(s.parameterName);
    s.FUN_4154a810(s.temporary, s.expected, s.actual);
    s.raise(0x421d083cu);
}

// FUN_41e51160 (orig @ 0x41e51160)
// Ghidra L15614–15641
// UNSURE: Тип исключения заменён диагностикой. Сравнение беззнаковое.
auto checkWordCount(uint32_t count) {
    if (count >= 0x40000000u) throw "allocation size overflow";
}

// FUN_41e527c0 (orig @ 0x41e527c0)
// Ghidra L17348–17397
// UNSURE: Назначение двух проверок по отдельности не установлено.
auto checkAlgorithmAvailability(auto& s) {
    if (s.enabled && s.FUN_41eaceb0(s.input)) {
        if (s.FUN_41eb9b10() == 0 && !s.FUN_41eaceb0(s.input)) s.disabledError();
        if (s.FUN_41eb9b10() == 1) s.disabledError();
    }
    return s.self;
}

// FUN_41e528a0 (orig @ 0x41e528a0)
// Ghidra L8964–8997
// UNSURE: Интерпретация длины ключа косвенная. Текст исключения формируется отдельно.
auto setKeyIfValid(auto& s) {
    if (s.invoke(0x14, s.length)) s.invoke(0x38, s.key, s.length, s.options);
    else s.FUN_41e54100(s.algorithmName(), s.length);
}

// FUN_41e52a40 (orig @ 0x41e52a40)
// Ghidra L19949–19986
// UNSURE: Тип исключения и имя виртуального метода неизвестны.
auto checkNullIv(auto& s) {
    if (!s.iv && s.invoke(0x1c) == 2) throw "this object cannot use a null IV";
}

// FUN_41e52ae0 (orig @ 0x41e52ae0)
// Ghidra L9065–9153
// UNSURE: Выходы виртуальных методов +0x20, +0x24 и +0x28 представлены параметрами.
auto resolveIvLength(uint32_t requested, uint32_t standard, uint32_t minimum, uint32_t maximum) {
    if (requested & 0x80000000u) return standard;
    if (requested < minimum) throw "IV too short";
    if (requested > maximum) throw "IV too long";
    return requested;
}

// FUN_41e52cd0 (orig @ 0x41e52cd0)
// Ghidra L22285–22406
// UNSURE: Получение параметра двумя способами. Владение буфером и длина второго варианта неоднозначны.
auto readIvOption(auto& s) {
    auto result = s.lookupFirstType();
    if (!result) result = s.lookupSecondType();
    if (!result && s.invoke(0x1c) < 4) throw "this object requires an IV";
    s.validateAndStoreLength(result);
}

// FUN_41e53090 (orig @ 0x41e53090)
// Ghidra L9832–9874
// UNSURE: Смысл входного и выходного указателей предположителен.
auto transformWithOptionalSpecialBlock(auto& s) {
    if (s.requested == s.invoke(0x10)) {
        s.invoke(0x20, s.input, s.output, s.requested);
        return s.requested;
    }
    if (s.requested != 0) throw "unsupported special block size";
    return s.fallback;
}

// FUN_41e53150 (orig @ 0x41e53150)
// Ghidra L9211–9283
// UNSURE: Семантика результата сравнения и свойства времени исполнения не установлены.
auto compareTruncatedDigest(auto& s) {
    if (s.count > s.invoke(0x20)) s.lengthError();
    auto size = s.count ? s.count : 1u;
    auto temp = s.FUN_41e5bb70(size);
    s.invoke(0x3c, temp, s.count);
    auto result = s.FUN_41e696a0(temp, s.expected, s.count);
    for (unsigned i=0; i<size; ++i) temp[i] = 0;
    s.release(temp);
    return result;
}

// FUN_41e532e0 (orig @ 0x41e532e0)
// Ghidra L22571–22618
// UNSURE: Размер возвращается через vtable +0x20. Тип исключения упрощён.
auto validateDigestLength(uint32_t requested, uint32_t digestSize) {
    if (requested > digestSize) throw "digest too short for requested truncation";
}

}

// VA -> name -> status
// 0x4158e900 -> checkFeedbackSize -> partial
// 0x41e50eb0 -> checkParameterType -> partial
// 0x41e51160 -> checkWordCount -> partial
// 0x41e527c0 -> checkAlgorithmAvailability -> partial
// 0x41e528a0 -> setKeyIfValid -> partial
// 0x41e52a40 -> checkNullIv -> partial
// 0x41e52ae0 -> resolveIvLength -> partial
// 0x41e52cd0 -> readIvOption -> partial
// 0x41e53090 -> transformWithOptionalSpecialBlock -> partial
// 0x41e53150 -> compareTruncatedDigest -> partial
// 0x41e532e0 -> validateDigestLength -> partial
