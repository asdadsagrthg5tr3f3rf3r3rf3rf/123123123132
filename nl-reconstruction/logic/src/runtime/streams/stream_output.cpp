#include "../../../headers/exports.h"
#include "../../../headers/globals.h"

namespace recovered::stream_output {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_412cdf20 (orig @ 0x412cdf20)
// Ghidra L22659–22767
// UNSURE: Показана ветвь записи байта. Состояние потока, синхронизация и исключения сокращены.
auto putByte(auto& s) {
    if (!s.ready()) return;
    if (s.writePosition < s.writeEnd) s.writeByte(s.value);
    else if (s.bufferCall(0x0c, s.value) == -1) s.setFailure();
}

// FUN_412da840 (orig @ 0x412da840)
// Ghidra L15471–15571
// UNSURE: Два слова длины объединены. Обработка исключений сокращена.
auto writeSpan(auto& s) {
    if (s.ready() && s.count > 0) {
        auto written = s.bufferCall(0x24, s.data, s.count);
        if (written != s.count) s.setState(4);
    }
}

// FUN_412f6a60 (orig @ 0x412f6a60)
// Ghidra L7764–7852
// UNSURE: Смысл связанных потоков выведен по рекурсивному вызову.
auto flushBuffer(auto& s) {
    if (!s.buffer) return;
    if (s.tied && s.tied != s.self) s.flushTied();
    if (s.ready() && s.bufferCall(0x34) == -1) s.setFailure();
}

// FUN_412f8740 (orig @ 0x412f8740)
// Ghidra L18856–18906
// UNSURE: Не моделируются маска исключений и очистка локального состояния.
auto syncWhenGood(auto& s) {
    if (s.state == 0 && s.buffer && s.bufferCall(0x34) == -1)
        s.setFailure();
}

// FUN_412ff910 (orig @ 0x412ff910)
// Ghidra L23187–23382
// UNSURE: Успешная ветвь. Ошибки заполнения и состояния потока см. в листинге.
auto writePaddedCString(auto& s) {
    const auto length = s.length(s.text);
    auto padding = s.width > length ? s.width - length : 0;
    if (!s.leftAligned) s.fill(padding);
    s.write(s.text, length);
    if (s.leftAligned) s.fill(padding);
    s.width = 0;
}

// FUN_4133b4a0 (orig @ 0x4133b4a0)
// Ghidra L23830–24009
// UNSURE: Успешная ветвь. Ошибки заполнения и состояния потока см. в листинге.
auto writePaddedRange(auto& s) {
    const auto length = s.count;
    auto padding = s.width > length ? s.width - length : 0;
    if (!s.leftAligned) s.fill(padding);
    s.write(s.text, length);
    if (s.leftAligned) s.fill(padding);
    s.width = 0;
}

// FUN_413ab410 (orig @ 0x413ab410)
// Ghidra L22114–22227
// UNSURE: Смещение виртуального метода известно. Тип фасета и полный список аргументов предположительны.
auto insertFloat(auto& s) {
    if (!s.ready()) return;
    auto facet = s.FUN_413b60c0();
    s.invokeFacet(facet, 0x14, s.fillByte, static_cast<double>(s.value));
    if (s.failed()) s.setFailure();
}

// FUN_413ea9d0 (orig @ 0x413ea9d0)
// Ghidra L17403–17516
// UNSURE: Смещение виртуального метода известно. Тип фасета и полный список аргументов предположительны.
auto insertByteFacet(auto& s) {
    if (!s.ready()) return;
    auto facet = s.FUN_413b60c0();
    s.invokeFacet(facet, 0x28, s.fillByte, s.value);
    if (s.failed()) s.setFailure();
}

// FUN_41417e70 (orig @ 0x41417e70)
// Ghidra L20909–21022
// UNSURE: Смещение виртуального метода известно. Тип фасета и полный список аргументов предположительны.
auto insertWordFacet(auto& s) {
    if (!s.ready()) return;
    auto facet = s.FUN_413b60c0();
    s.invokeFacet(facet, 0x24, s.fillByte, s.value);
    if (s.failed()) s.setFailure();
}

// FUN_415e8b60 (orig @ 0x415e8b60)
// Ghidra L9504–9617
// UNSURE: Смещение виртуального метода известно. Тип фасета и полный список аргументов предположительны.
auto insertNumericFacet(auto& s) {
    if (!s.ready()) return;
    auto facet = s.FUN_413b60c0();
    s.invokeFacet(facet, 0x20, s.fillByte, s.value);
    if (s.failed()) s.setFailure();
}

// FUN_415e90d0 (orig @ 0x415e90d0)
// Ghidra L14566–14679
// UNSURE: Смещение виртуального метода известно. Тип фасета и полный список аргументов предположительны.
auto insertScalarFacet(auto& s) {
    if (!s.ready()) return;
    auto facet = s.FUN_413b60c0();
    s.invokeFacet(facet, 0x0c, s.fillByte, s.value);
    if (s.failed()) s.setFailure();
}

}

// VA -> name -> status
// 0x412cdf20 -> putByte -> partial
// 0x412da840 -> writeSpan -> partial
// 0x412f6a60 -> flushBuffer -> partial
// 0x412f8740 -> syncWhenGood -> partial
// 0x412ff910 -> writePaddedCString -> partial
// 0x4133b4a0 -> writePaddedRange -> partial
// 0x413ab410 -> insertFloat -> partial
// 0x413ea9d0 -> insertByteFacet -> partial
// 0x41417e70 -> insertWordFacet -> partial
// 0x415e8b60 -> insertNumericFacet -> partial
// 0x415e90d0 -> insertScalarFacet -> partial
