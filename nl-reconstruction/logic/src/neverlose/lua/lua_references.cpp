#include "../../../headers/exports.h"
#include "../../../headers/globals.h"

namespace recovered::lua_references {
// UNSURE: analytical names, not original symbols. s represents pseudocode operations.

// FUN_41a3e750 (orig @ 0x41a3e750)
// Ghidra L14979–15164
// UNSURE: Начальная проверка типа 6. Связь со стеком Lua вероятна. Жизненный цикл аргументов не восстановлен.
auto checkCallbackAndResolve(auto& s) {
    if (s.FUN_414655b0(s.arg7) != 6)
        s.FUN_41b62510(s.diagnostic);
    if (!s.enabled) return s.missingReference();
    auto value = s.FUN_41b57450(s.ref);
    s.inspectValue(value);
}

// FUN_41a5d960 (orig @ 0x41a5d960)
// Ghidra L9900–10055
// UNSURE: Начальная проверка типа 6. Связь со стеком Lua вероятна. Жизненный цикл аргументов не восстановлен.
auto checkCallbackAndCopy(auto& s) {
    if (s.FUN_414655b0(s.arg7) != 6)
        s.FUN_41b62510(s.diagnostic);
    if (!s.enabled) return s.missingReference();
    auto value = s.FUN_41b57450(s.ref);
    s.inspectValue(value);
}

// FUN_41a81bd0 (orig @ 0x41a81bd0)
// Ghidra L10876–10914
// UNSURE: Вызов со значением -10000 похож на освобождение ссылки в реестре Lua. Сигнатура не установлена.
auto invokeWithStackTail(auto& s) {
    if (!s.enabled) return s.missingReference();
    auto value = s.FUN_41b57450(s.ref);
    s.FUN_41a94840(s.out, value, s.arg7, s.arg8, s.stackTail);
    if (s.enabled && s.state && s.ref != -2)
        s.FUN_41dbd620(s.state, -10000, s.ref);
    return s.out;
}

// FUN_41a82d00 (orig @ 0x41a82d00)
// Ghidra L16993–17032
// UNSURE: Вызов со значением -10000 похож на освобождение ссылки в реестре Lua. Сигнатура не установлена.
auto invokeWithLocalDescriptor(auto& s) {
    if (!s.enabled) return s.missingReference();
    auto value = s.FUN_41b57450(s.ref);
    s.descriptor = 0x200;
    s.FUN_41aab960(s.out, value, s.arg7, s.arg8, s.arg9, s.descriptor);
    if (s.enabled && s.state && s.ref != -2)
        s.FUN_41dbd620(s.state, -10000, s.ref);
    return s.out;
}

// FUN_41a88b80 (orig @ 0x41a88b80)
// Ghidra L21042–21295
// UNSURE: Только проверка диапазона и выбор хранения аргумента.
auto checkReferenceRange(auto& s) {
    if (s.arg10 <= s.arg9) s.FUN_41b62510(s.diagnostic);
    if (s.textLength < 0) s.FUN_412cbf50();
    if (s.textLength < 16) s.FUN_4200c9a0(s.inlineData,s.source,s.textLength);
    else s.copyLongText();
}

// FUN_41aa60c0 (orig @ 0x41aa60c0)
// Ghidra L18494–18583
// UNSURE: Аргументы финального вызова частично известны.
auto invokeWithStackCheck(auto& s) {
    if (!s.enabled) return s.missingReference();
    auto value = s.FUN_41b57450(s.ref);
    s.FUN_41a83e40(s.out, value, s.arg7, s.arg8, s.local, s.tail);
    s.FUN_417bc1c0(s.state);
}

// FUN_41ab9330 (orig @ 0x41ab9330)
// Ghidra L12620–13948
// UNSURE: Фрагмент одной ветви. Полный порядок обхода JSON и переходы между ветвями не установлены.
auto visitJsonReference(auto& s) {
    if (!s.arg3) return;
    auto value = s.FUN_41ba2920();
    if (!s.node) s.FUN_412bc730(s.temporary, value);
    if (s.byteAtContext(0x98) == 1) s.FUN_41301510(s.temporary);
}

// FUN_41abf6b0 (orig @ 0x41abf6b0)
// Ghidra L16319–16357
// UNSURE: Вызов со значением -10000 похож на освобождение ссылки в реестре Lua. Сигнатура не установлена.
auto invokeAlternateTail(auto& s) {
    if (!s.enabled) return s.missingReference();
    auto value = s.FUN_41b57450(s.ref);
    s.FUN_41a9ddb0(s.out, value, s.arg7, s.arg8, s.stackTail);
    if (s.enabled && s.state && s.ref != -2)
        s.FUN_41dbd620(s.state, -10000, s.ref);
    return s.out;
}

// FUN_41ac9110 (orig @ 0x41ac9110)
// Ghidra L8816–8958
// UNSURE: Фрагмент ветвления. Назначение результирующего объекта не доказано.
auto copyOrResolveReference(auto& s) {
    if (s.firstWord == 0) s.copyFirstEightBytes();
    else {
        if (!s.enabled) return s.missingReference();
        s.FUN_41b57450(s.ref);
        s.FUN_41bc0e20(s.temporary, s.arg8, s.arg9);
    }
    return s.out;
}

// FUN_41ae8b60 (orig @ 0x41ae8b60)
// Ghidra L8626–8726
// UNSURE: Смысл 21 как запаса стека предположителен.
auto prepareStackReference(auto& s) {
    if (!s.enabled) return s.missingReference();
    s.FUN_41b57450(s.ref);
    s.FUN_41302ba0(s.temporary);
    if (s.arg9 != -2 && !s.FUN_41db91f0(s.arg10, 21)) s.stackError();
}

// FUN_41af0d50 (orig @ 0x41af0d50)
// Ghidra L13981–14281
// UNSURE: Начальная проверка типа 6. Связь со стеком Lua вероятна. Жизненный цикл аргументов не восстановлен.
auto checkCallbackAndPush(auto& s) {
    if (s.FUN_414655b0() != 6)
        s.FUN_41b62510(s.diagnostic);
    s.FUN_4135f5f0(s.arg8);
    s.FUN_41807b80(s.arg8, -1);
    s.FUN_41db9050(s.localState, -2);
}

// FUN_41b57450 (orig @ 0x41b57450)
// Ghidra L24068–24241
// UNSURE: Показаны начальный доступ и конечное индексирование. Промежуточное преобразование не воспроизведено.
auto resolveRegistryReference(auto& s) {
    if (s.ref != -2) {
        if (!s.FUN_41db91f0(s.state, 21)) s.stackError();
        s.FUN_41db9b80(s.state, -10000, s.ref);
    }
    return s.slots[(s.capacity - 1u) & s.index];
}

// FUN_41b62510 (orig @ 0x41b62510)
// Ghidra L9623–9702
// UNSURE: Роль функции установлена по форматированию и вызывающим ветвям. Выход не восстановлен.
auto formatStackDiagnostic(auto& s) {
    auto options = s.FUN_412e95b0();
    s.FUN_420102c4(options[0], options[1], s.text, 1024, -1, s.format, 0, s.args);
    auto last = s.stackTop - 8;
    s.inspectTag(last);
}

}

// VA -> name -> status
// 0x41a3e750 -> checkCallbackAndResolve -> partial
// 0x41a5d960 -> checkCallbackAndCopy -> partial
// 0x41a81bd0 -> invokeWithStackTail -> partial
// 0x41a82d00 -> invokeWithLocalDescriptor -> partial
// 0x41a88b80 -> checkReferenceRange -> partial
// 0x41aa60c0 -> invokeWithStackCheck -> partial
// 0x41ab9330 -> visitJsonReference -> partial
// 0x41abf6b0 -> invokeAlternateTail -> partial
// 0x41ac9110 -> copyOrResolveReference -> partial
// 0x41ae8b60 -> prepareStackReference -> partial
// 0x41af0d50 -> checkCallbackAndPush -> partial
// 0x41b57450 -> resolveRegistryReference -> partial
// 0x41b62510 -> formatStackDiagnostic -> partial
